#ifndef XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_
#define XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_

#include <string>

namespace xue_hua_device_info {

struct NetworkCandidate {
  std::string name;
  std::string ipv4;
  bool is_up = false;
  bool is_loopback = false;
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_NETWORK_CANDIDATE_H_
