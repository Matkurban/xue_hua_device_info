#ifndef XUE_HUA_DEVICE_INFO_HELPERS_BATTERY_READER_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_BATTERY_READER_H_

#include <string>

#include "models/battery_reading.h"

namespace xue_hua_device_info {

// Scans <root>/sys/class/power_supply/* for type == Battery (skipping
// scope == Device, e.g. wireless mice) and reads the first one with a valid
// capacity (entries are visited in sorted order).
BatteryReading ReadBattery(const std::string& root = "");

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_BATTERY_READER_H_
