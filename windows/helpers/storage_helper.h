#ifndef XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_HELPER_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_HELPER_H_

#include <string>

namespace xue_hua_device_info {

// Map DEVICE_SEEK_PENALTY_DESCRIPTOR.IncursSeekPenalty to storageType.
// true -> "hdd", false -> "ssd". When query_ok is false, returns "".
std::string StorageTypeFromSeekPenalty(bool query_ok, bool incurs_seek_penalty);

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_HELPER_H_
