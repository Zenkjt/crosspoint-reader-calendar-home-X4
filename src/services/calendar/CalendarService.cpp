#include "CalendarService.h"

#include <ArduinoJson.h>
#include <HalMemory.h>
#include <HalStorage.h>
#include <Logging.h>
#include <WiFi.h>

#include <cmath>
#include <cstring>
#include <utility>

#include "network/HttpDownloader.h"
#include "WifiCredentialStore.h"

namespace {
constexpr char MODULE[] = "CAL";
constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS = 6000;
constexpr uint32_t WIFI_POLL_INTERVAL_MS = 100;
constexpr char CACHE_TEMP_PATH[] = "/.crosspoint/calendar.json.tmp";
constexpr size_t MAX_DATE_LENGTH = 10;
constexpr size_t MAX_WEEKDAY_TEXT_LENGTH = 20;
constexpr size_t MAX_OWNER_NAME_LENGTH = 48;
constexpr size_t MAX_OWNER_PHONE_LENGTH = 24;
constexpr size_t MAX_OWNER_EMAIL_LENGTH = 64;

bool isLeapYear(const int year) { return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0); }

bool parseDate(const char* value, int& year, int& month, int& day) {
  if (!value || std::strlen(value) != MAX_DATE_LENGTH || value[4] != '-' || value[7] != '-') return false;
  for (size_t i = 0; i < MAX_DATE_LENGTH; ++i) {
    if (i != 4 && i != 7 && (value[i] < '0' || value[i] > '9')) return false;
  }

  year = (value[0] - '0') * 1000 + (value[1] - '0') * 100 + (value[2] - '0') * 10 + value[3] - '0';
  month = (value[5] - '0') * 10 + value[6] - '0';
  day = (value[8] - '0') * 10 + value[9] - '0';
  if (year < 2000 || month < 1 || month > 12) return false;

  static constexpr uint8_t DAYS_PER_MONTH[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  const int maxDay = month == 2 && isLeapYear(year) ? 29 : DAYS_PER_MONTH[month - 1];
  return day >= 1 && day <= maxDay;
}

// Returns ISO weekday numbering: Monday=1 ... Sunday=7.
int weekdayFromDate(const int year, const int month, const int day) {
  static constexpr int MONTH_OFFSETS[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  const int adjustedYear = month < 3 ? year - 1 : year;
  const int sundayZero = (adjustedYear + adjustedYear / 4 - adjustedYear / 100 + adjustedYear / 400 +
                         MONTH_OFFSETS[month - 1] + day) %
                        7;
  return sundayZero == 0 ? 7 : sundayZero;
}

bool copyBoundedString(JsonVariantConst value, size_t maxLength, std::string& out) {
  if (!value.is<const char*>()) return false;
  const char* text = value.as<const char*>();
  if (!text) return false;
  const size_t length = std::strlen(text);
  if (length > maxLength) return false;
  out.assign(text, length);
  return true;
}
}  // namespace

CalendarService::CalendarService() = default;

CalendarService& CalendarService::instance() {
  static CalendarService service;
  return service;
}

bool CalendarService::refresh() {
  // Home can refresh before WifiSelectionActivity has loaded the credential
  // store, so reload persistent credentials before opening a session.
  if (WIFI_STORE.loadFromFile()) {
    LOG_DBG(MODULE, "Loaded saved WiFi credentials for calendar refresh");
  } else {
    LOG_DBG(MODULE, "No saved WiFi credential file for calendar refresh");
  }

  // Reuse an existing Wi-Fi connection. Otherwise, temporarily connect using
  // the last successful saved network first, then try the remaining entries.
  bool ownsWifiSession = false;
  std::string connectedCredentialSsid;

  if (WiFi.status() != WL_CONNECTED) {
    const std::string lastSsid = WIFI_STORE.getLastConnectedSsid();
    const size_t credentialCount = WIFI_STORE.getCredentialCount();

    if (!lastSsid.empty()) {
      const auto lastCredential = WIFI_STORE.findCredential(lastSsid);
      if (lastCredential) {
        const auto& credential = *lastCredential;
        ownsWifiSession = true;
        WiFi.persistent(false);
        const bool wifiWasInitialized = WiFi.getMode() != WIFI_MODE_NULL;
        WiFi.mode(WIFI_STA);
        // Do not call esp_wifi_disconnect() before the Wi-Fi driver has been
        // initialized. The first calendar refresh after boot can start here.
        if (wifiWasInitialized) WiFi.disconnect(false);
        WiFi.begin(credential.ssid.c_str(), credential.password.c_str());
        LOG_DBG(MODULE, "Trying saved WiFi: %s", credential.ssid.c_str());

        const unsigned long started = millis();
        while (WiFi.status() != WL_CONNECTED &&
               millis() - started < WIFI_CONNECT_TIMEOUT_MS) {
          delay(WIFI_POLL_INTERVAL_MS);
        }

        if (WiFi.status() == WL_CONNECTED) {
          connectedCredentialSsid = credential.ssid;
        }
      }
    }

    // If the last-connected entry is missing or stale, try the other saved
    // credentials in their stored order.
    if (WiFi.status() != WL_CONNECTED) {
      for (size_t i = 0; i < credentialCount; ++i) {
        const auto credential = WIFI_STORE.getCredentialAt(i);
        if (!credential || credential->ssid == lastSsid) continue;

        ownsWifiSession = true;
        WiFi.persistent(false);
        const bool wifiWasInitialized = WiFi.getMode() != WIFI_MODE_NULL;
        WiFi.mode(WIFI_STA);
        // Do not call esp_wifi_disconnect() before the Wi-Fi driver has been
        // initialized. The first calendar refresh after boot can start here.
        if (wifiWasInitialized) WiFi.disconnect(false);
        WiFi.begin(credential->ssid.c_str(), credential->password.c_str());
        LOG_DBG(MODULE, "Trying saved WiFi: %s", credential->ssid.c_str());

        const unsigned long started = millis();
        while (WiFi.status() != WL_CONNECTED &&
               millis() - started < WIFI_CONNECT_TIMEOUT_MS) {
          delay(WIFI_POLL_INTERVAL_MS);
        }

        if (WiFi.status() == WL_CONNECTED) {
          connectedCredentialSsid = credential->ssid;
          break;
        }
      }
    }

    if (credentialCount == 0) {
      LOG_DBG(MODULE, "No saved WiFi credentials for calendar refresh");
    }
  }

  // Do not disconnect Wi-Fi if it was already connected before this refresh.
  const auto cleanupOwnedWifi = [&ownsWifiSession]() {
    if (ownsWifiSession) {
      WiFi.disconnect(true);
      WiFi.mode(WIFI_OFF);
      LOG_DBG(MODULE, "WiFi disabled after calendar refresh session");
    }
  };

  if (WiFi.status() != WL_CONNECTED) {
    LOG_ERR(MODULE, "Calendar refresh failed: no saved WiFi network connected");
    cleanupOwnedWifi();
    return false;
  }

  const HalMemory::HeapStats heap = HalMemory::getInternalHeap();
  if (heap.freeBytes < HttpDownloader::MIN_TLS_FREE_HEAP ||
      heap.largestBlockBytes < HttpDownloader::MIN_TLS_MAX_ALLOC) {
    LOG_ERR(MODULE, "Calendar refresh skipped: TLS heap too low (free=%u, max=%u)",
            static_cast<unsigned>(heap.freeBytes), static_cast<unsigned>(heap.largestBlockBytes));
    cleanupOwnedWifi();
    return false;
  }

  std::string json;
  json.reserve(MAX_JSON_BYTES);
  bool payloadTooLarge = false;
  const bool fetched = HttpDownloader::fetchUrl(SOURCE_URL, [&json, &payloadTooLarge](const uint8_t* data, size_t len) {
    if (len > MAX_JSON_BYTES - json.size()) {
      payloadTooLarge = true;
      return false;
    }
    json.append(reinterpret_cast<const char*>(data), len);
    return true;
  });

  if (!fetched) {
    if (payloadTooLarge) {
      LOG_ERR(MODULE, "Calendar response exceeds %u bytes", static_cast<unsigned>(MAX_JSON_BYTES));
    } else {
      LOG_ERR(MODULE, "Calendar fetch failed (HTTP status %d)", HttpDownloader::lastStatus());
    }
    cleanupOwnedWifi();
    return false;
  }

  if (!acceptJson(json)) {
    LOG_ERR(MODULE, "Calendar server returned an invalid payload");
    cleanupOwnedWifi();
    return false;
  }

  if (!connectedCredentialSsid.empty() &&
      connectedCredentialSsid != WIFI_STORE.getLastConnectedSsid()) {
    WIFI_STORE.setLastConnectedSsid(connectedCredentialSsid);
  }

  LOG_INF(MODULE, "Calendar refreshed for %s", currentData.date.c_str());
  cleanupOwnedWifi();
  return true;
}

bool CalendarService::load() {
  std::string json;
  if (!Storage.readFileToString(MODULE, CACHE_PATH, MAX_JSON_BYTES, json)) {
    LOG_DBG(MODULE, "No calendar cache available; using defaults");
    currentData = CalendarData{};
    return false;
  }

  CalendarData cached;
  if (!parseJson(json, cached)) {
    LOG_ERR(MODULE, "Calendar cache is invalid; using defaults");
    currentData = CalendarData{};
    return false;
  }

  currentData = std::move(cached);
  LOG_INF(MODULE, "Loaded calendar cache for %s", currentData.date.c_str());
  return true;
}

bool CalendarService::acceptJson(const std::string& json) {
  CalendarData parsed;
  if (json.empty() || json.size() > MAX_JSON_BYTES || !parseJson(json, parsed)) {
    LOG_ERR(MODULE, "Rejected invalid calendar payload (%u bytes)", static_cast<unsigned>(json.size()));
    return false;
  }

  currentData = std::move(parsed);
  if (!saveCache(json)) {
    LOG_ERR(MODULE, "Calendar updated in RAM but cache write failed");
  }
  return true;
}

bool CalendarService::parseJson(const std::string& json, CalendarData& out) {
  if (json.empty() || json.size() > MAX_JSON_BYTES) return false;

  JsonDocument doc;
  const DeserializationError error = deserializeJson(doc, json, DeserializationOption::NestingLimit(4));
  if (error != DeserializationError::Ok) {
    LOG_ERR(MODULE, "Calendar JSON parse failed: %s", error.c_str());
    return false;
  }

  const char* date = doc["date"] | static_cast<const char*>(nullptr);
  int year = 0;
  int month = 0;
  int day = 0;
  if (!parseDate(date, year, month, day)) return false;

  const JsonObjectConst calendar = doc["calendar"].as<JsonObjectConst>();
  const JsonObjectConst owner = doc["owner"].as<JsonObjectConst>();
  if (calendar.isNull() || owner.isNull()) return false;

  const int solarDay = calendar["day"] | 0;
  const int solarMonth = calendar["month"] | 0;
  const int weekday = calendar["weekday"] | 0;
  const int lunarDay = calendar["lunar_day"] | 0;
  const int lunarMonth = calendar["lunar_month"] | 0;
  if (solarDay != day || solarMonth != month || weekday < 1 || weekday > 7 ||
      weekday != weekdayFromDate(year, month, day) || lunarDay < 1 || lunarDay > 30 || lunarMonth < 1 ||
      lunarMonth > 12) {
    return false;
  }

  CalendarData parsed;
  parsed.date = date;
  parsed.day = static_cast<uint8_t>(solarDay);
  parsed.month = static_cast<uint8_t>(solarMonth);
  parsed.weekday = static_cast<uint8_t>(weekday);
  static constexpr const char* WEEKDAY_NAMES[] = {"", "THỨ HAI", "THỨ BA", "THỨ TƯ", "THỨ NĂM",
                                                   "THỨ SÁU", "THỨ BẢY", "CHỦ NHẬT"};
  if (calendar["weekday_text"].is<const char*>()) {
    if (!copyBoundedString(calendar["weekday_text"], MAX_WEEKDAY_TEXT_LENGTH, parsed.weekdayText)) return false;
  } else {
    parsed.weekdayText = WEEKDAY_NAMES[weekday];
  }
  parsed.lunarDay = static_cast<uint8_t>(lunarDay);
  parsed.lunarMonth = static_cast<uint8_t>(lunarMonth);

  const JsonObjectConst weather = doc["weather"].as<JsonObjectConst>();
  if (!weather.isNull() && (weather["valid"] | false)) {
    if (!copyBoundedString(weather["city"], 48, parsed.city)) return false;
    if (!weather["temperature_c"].is<float>() || !weather["feels_like_c"].is<float>() ||
        !weather["minimum_c"].is<float>() || !weather["maximum_c"].is<float>() ||
        !weather["humidity_percent"].is<float>()) return false;
    parsed.temperatureC = static_cast<int>(std::lround(weather["temperature_c"].as<float>()));
    parsed.feelsLikeC = static_cast<int>(std::lround(weather["feels_like_c"].as<float>()));
    parsed.minimumC = static_cast<int>(std::lround(weather["minimum_c"].as<float>()));
    parsed.maximumC = static_cast<int>(std::lround(weather["maximum_c"].as<float>()));
    parsed.humidityPercent = static_cast<int>(std::lround(weather["humidity_percent"].as<float>()));
    if (weather["weather_code"].is<int>()) {
      parsed.weatherCode = weather["weather_code"].as<int>();
      if (parsed.weatherCode < 0 || parsed.weatherCode > 99) return false;
    }
    if (parsed.temperatureC < -80 || parsed.temperatureC > 80 || parsed.feelsLikeC < -80 ||
        parsed.feelsLikeC > 80 || parsed.minimumC < -80 || parsed.minimumC > 80 ||
        parsed.maximumC < -80 || parsed.maximumC > 80 || parsed.humidityPercent < 0 ||
        parsed.humidityPercent > 100) return false;
    parsed.weatherValid = true;
  }

  const JsonObjectConst countdown = doc["countdown"].as<JsonObjectConst>();
  if (!countdown.isNull() && (countdown["valid"] | false)) {
    if (!countdown["days"].is<int>() || !copyBoundedString(countdown["label"], 48, parsed.countdownLabel))
      return false;
    parsed.countdownDays = countdown["days"].as<int>();
    if (parsed.countdownDays < 0 || parsed.countdownDays > 36500) return false;
    parsed.countdownValid = true;
  }

  if (!copyBoundedString(owner["name"], MAX_OWNER_NAME_LENGTH, parsed.ownerName) ||
      !copyBoundedString(owner["phone"], MAX_OWNER_PHONE_LENGTH, parsed.ownerPhone) ||
      !copyBoundedString(owner["email"], MAX_OWNER_EMAIL_LENGTH, parsed.ownerEmail)) {
    return false;
  }
  parsed.valid = true;
  out = std::move(parsed);
  return true;
}

bool CalendarService::saveCache(const std::string& json) {
  if (!Storage.ensureDirectoryExists("/.crosspoint")) return false;

  HalFile file = Storage.open(CACHE_TEMP_PATH, O_WRONLY | O_CREAT | O_TRUNC);
  if (!file) return false;
  const size_t written = file.write(reinterpret_cast<const uint8_t*>(json.data()), json.size());
  const bool closed = file.close();
  if (written != json.size() || !closed) {
    Storage.remove(CACHE_TEMP_PATH);
    return false;
  }
  if (!Storage.replaceFile(CACHE_TEMP_PATH, CACHE_PATH)) {
    Storage.remove(CACHE_TEMP_PATH);
    return false;
  }
  return true;
}
