#ifndef XUE_HUA_DEVICE_INFO_COLLECTORS_DISPLAY_INFO_COLLECTOR_H_
#define XUE_HUA_DEVICE_INFO_COLLECTORS_DISPLAY_INFO_COLLECTOR_H_

#include "messages.g.h"

namespace xue_hua_device_info {

class DisplayInfoCollector {
 public:
  static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetDisplayInfoResponse*
  Collect();
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_COLLECTORS_DISPLAY_INFO_COLLECTOR_H_
