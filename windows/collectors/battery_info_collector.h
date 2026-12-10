#ifndef XUE_HUA_DEVICE_INFO_COLLECTORS_BATTERY_INFO_COLLECTOR_H_
#define XUE_HUA_DEVICE_INFO_COLLECTORS_BATTERY_INFO_COLLECTOR_H_

#include "messages.g.h"

namespace xue_hua_device_info {

class BatteryInfoCollector {
 public:
  ErrorOr<WireBatteryInfo> Collect() const;
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_COLLECTORS_BATTERY_INFO_COLLECTOR_H_
