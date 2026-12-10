#ifndef XUE_HUA_DEVICE_INFO_MODELS_BATTERY_READING_H_
#define XUE_HUA_DEVICE_INFO_MODELS_BATTERY_READING_H_

#include <string>

namespace xue_hua_device_info {

struct BatteryReading {
  bool found = false;        // A usable battery with a valid capacity exists.
  double level = 0.0;        // 0..100
  bool is_charging = false;  // status is Charging or Full
  std::string status;        // Raw `status` file content
  std::string health;        // `health` file content, "" when unavailable
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_BATTERY_READING_H_
