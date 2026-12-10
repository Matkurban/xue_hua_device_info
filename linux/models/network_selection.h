#ifndef XUE_HUA_DEVICE_INFO_MODELS_NETWORK_SELECTION_H_
#define XUE_HUA_DEVICE_INFO_MODELS_NETWORK_SELECTION_H_

#include <string>

namespace xue_hua_device_info {

struct NetworkSelection {
  bool found = false;
  std::string name;
  std::string ipv4;
  std::string mac;
  std::string type;  // "wifi" | "ethernet" | "unknown"
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_NETWORK_SELECTION_H_
