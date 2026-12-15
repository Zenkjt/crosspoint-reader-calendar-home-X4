#pragma once

#include "CalendarData.h"

#include <cstddef>
#include <string>

class CalendarService {
 public:
  static constexpr size_t MAX_JSON_BYTES = 1024;
  static constexpr const char* CACHE_PATH = "/.crosspoint/calendar.json";
  static constexpr const char* SOURCE_URL =
      "https://raw.githubusercontent.com/Zenkjt/x4-calendar-tool/main/today.json";

  CalendarService();
  static CalendarService& instance();

  // Loads the last valid SD snapshot. On failure, data() remains at safe defaults.
  bool load();

  // Fetches today.json when Wi-Fi and the TLS heap budget are available.
  // A failed fetch or invalid response leaves the current data/cache untouched.
  bool refresh();

  // Validates a complete today.json payload and makes it current. A valid payload
  // remains usable in RAM even if the best-effort cache write fails.
  bool acceptJson(const std::string& json);

  const CalendarData& data() const { return currentData; }

 private:
  static bool parseJson(const std::string& json, CalendarData& out);
  static bool saveCache(const std::string& json);

  CalendarData currentData;
};
