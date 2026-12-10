#include "helpers/battery_reader.h"

#include <cstdlib>

#include "helpers/sysfs_reader.h"

namespace xue_hua_device_info {

BatteryReading ReadBattery(const std::string& root) {
  const std::string base = root + "/sys/class/power_supply/";
  for (const std::string& name : ListDir(base)) {
    const std::string dir = base + name + "/";
    if (ReadTrimmedFile(dir + "type") != "Battery") {
      continue;
    }
    if (ReadTrimmedFile(dir + "scope") == "Device") {
      continue;
    }
    // `present` is optional; when absent the battery is considered present.
    if (ReadTrimmedFile(dir + "present") == "0") {
      continue;
    }
    const std::string capacity = ReadTrimmedFile(dir + "capacity");
    if (capacity.empty()) {
      continue;
    }
    char* end = nullptr;
    const double parsed = std::strtod(capacity.c_str(), &end);
    if (end == capacity.c_str() || parsed < 0.0 || parsed > 100.0) {
      continue;
    }
    BatteryReading reading;
    reading.found = true;
    reading.level = parsed;
    reading.status = ReadTrimmedFile(dir + "status");
    reading.is_charging =
        reading.status == "Charging" || reading.status == "Full";
    reading.health = ReadTrimmedFile(dir + "health");
    if (reading.health == "Unknown") {
      reading.health.clear();
    }
    return reading;
  }
  return {};
}

}  // namespace xue_hua_device_info
