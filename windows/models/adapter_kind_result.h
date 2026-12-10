#ifndef XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_RESULT_H_
#define XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_RESULT_H_

#include <string>

#include "models/adapter_kind.h"

namespace xue_hua_device_info {

struct AdapterKindResult {
  AdapterKind kind = AdapterKind::kOther;
  std::string type_string;  // "wifi" | "ethernet" | "unknown"
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_RESULT_H_
