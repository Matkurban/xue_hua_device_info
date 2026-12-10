#ifndef XUE_HUA_DEVICE_INFO_MODELS_SCORED_NETWORK_CANDIDATE_H_
#define XUE_HUA_DEVICE_INFO_MODELS_SCORED_NETWORK_CANDIDATE_H_

#include "models/network_candidate.h"

namespace xue_hua_device_info {

struct ScoredNetworkCandidate {
  const NetworkCandidate* candidate = nullptr;
  int tier = 100;
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_SCORED_NETWORK_CANDIDATE_H_
