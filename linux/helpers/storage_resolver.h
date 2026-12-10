#ifndef XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_RESOLVER_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_RESOLVER_H_

#include <string>

namespace xue_hua_device_info {

// Resolves storage kind for a block device major:minor via sysfs.
// Returns "ssd" (0), "hdd" (1), or "" when unknown.
std::string ResolveStorageTypeFromDev(unsigned major, unsigned minor,
                                      const std::string& root = "");

// Resolves storage kind for the filesystem containing `path` (typically "/").
std::string ResolveStorageType(const std::string& path = "/",
                               const std::string& root = "");

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_STORAGE_RESOLVER_H_
