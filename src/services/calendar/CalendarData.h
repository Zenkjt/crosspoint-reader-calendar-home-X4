#pragma once

#include <cstdint>
#include <string>

struct CalendarData {
  std::string date;
  uint8_t day = 0;
  uint8_t month = 0;
  uint8_t weekday = 0;
  std::string weekdayText;
  uint8_t lunarDay = 0;
  uint8_t lunarMonth = 0;
  std::string ownerName;
  std::string ownerPhone;
  std::string ownerEmail;
  bool valid = false;
};
