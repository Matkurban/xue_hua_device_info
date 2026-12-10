#ifndef XUE_HUA_DEVICE_INFO_HELPERS_SYSFS_READER_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_SYSFS_READER_H_

#include <string>
#include <vector>

namespace xue_hua_device_info {

// Strips trailing/leading whitespace and newlines.
std::string Trim(const std::string& value);

// Reads an entire text file as-is.
std::string ReadWholeFile(const std::string& path);

// Reads a small text file, trimmed. Returns "" when missing/unreadable or when
// the content is a known placeholder ("None", "To be filled by O.E.M.", ...).
std::string ReadTrimmedFile(const std::string& path);

// True if `path` exists according to stat(2).
bool PathExists(const std::string& path);

// Lists non-dot directory entries sorted alphabetically.
std::vector<std::string> ListDir(const std::string& path);

// False for empty, "uninitialized" (machine-id first boot) and all-zero /
// all-F placeholder ids.
bool IsUsableId(const std::string& id);

// Device id: DMI product_uuid when readable (usually root only), otherwise
// /etc/machine-id, otherwise /var/lib/dbus/machine-id. "" if none available.
std::string ResolveDeviceId(const std::string& root = "");

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_SYSFS_READER_H_
