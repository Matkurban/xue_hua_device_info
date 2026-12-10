#include "helpers/storage_helper.h"

namespace xue_hua_device_info {

std::string StorageTypeFromSeekPenalty(bool query_ok,
                                       bool incurs_seek_penalty) {
  if (!query_ok) {
    return {};
  }
  return incurs_seek_penalty ? "hdd" : "ssd";
}

}  // namespace xue_hua_device_info
