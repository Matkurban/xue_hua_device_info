#ifndef XUE_HUA_DEVICE_INFO_COLLECTORS_STORAGE_INFO_COLLECTOR_H_
#define XUE_HUA_DEVICE_INFO_COLLECTORS_STORAGE_INFO_COLLECTOR_H_

#include "messages.g.h"

namespace xue_hua_device_info {

class StorageInfoCollector {
 public:
  ErrorOr<WireStorageInfo> Collect() const;
};

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_COLLECTORS_STORAGE_INFO_COLLECTOR_H_
