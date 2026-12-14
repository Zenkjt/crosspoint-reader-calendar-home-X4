#pragma once

#include "CalendarData.h"

#include <cstddef>
#include <string>

class CalendarService {
 public:
  static constexpr size_t MAX_JSON_BYTES = 1024;
  static constexpr const char* CACHE_PATH = "/.crosspoint/calendar.json";

  CalendarService();

  // Loads the last valid SD snapshot. On failure, data() remains at safe defaults.
  bool load();

  // Validates a complete today.json payload and makes it current. A valid payload
  // remains usable in RAM even if the best-effort cache write fails.
  bool acceptJson(const std::string& json);

  const CalendarData& data() const { return currentData; }

 private:
  static bool parseJson(const std::string& json, CalendarData& out);
  static bool saveCache(const std::string& json);

  CalendarData currentData;
};
