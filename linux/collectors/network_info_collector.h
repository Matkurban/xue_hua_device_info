#ifndef XUE_HUA_DEVICE_INFO_COLLECTORS_NETWORK_INFO_COLLECTOR_H_
#define XUE_HUA_DEVICE_INFO_COLLECTORS_NETWORK_INFO_COLLECTOR_H_

#include "messages.g.h"

namespace xue_hua_device_info {

class NetworkInfoCollector {
 public:
  static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetNetworkInfoResponse*
  Collect();
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_COLLECTORS_NETWORK_INFO_COLLECTOR_H_
