#ifndef XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_
#define XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_

#include <string>

namespace xue_hua_device_info {

struct NetworkCandidate {
  unsigned long if_index = 0;
  std::string ipv4;
  std::string mac;  // already formatted "aa:bb:..." or ""
  unsigned long if_type = 0;
  std::string description;
  bool is_up = false;
  bool is_loopback = false;
  // Ipv4InterfaceMetric from IP_ADAPTER_ADDRESSES (lower is preferred).
  unsigned long ipv4_metric = 0xffffffffu;
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_
