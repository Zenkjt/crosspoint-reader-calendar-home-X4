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
  std::string city;
  int temperatureC = 0;
  int feelsLikeC = 0;
  int minimumC = 0;
  int maximumC = 0;
  int humidityPercent = 0;
  int weatherCode = -1;
  bool weatherValid = false;
  int countdownDays = 0;
  std::string countdownLabel;
  bool countdownValid = false;
  std::string ownerName;
  std::string ownerPhone;
  std::string ownerEmail;
  bool valid = false;
};
