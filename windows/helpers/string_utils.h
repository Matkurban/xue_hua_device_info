#ifndef XUE_HUA_DEVICE_INFO_HELPERS_STRING_UTILS_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_STRING_UTILS_H_

#include <string>

namespace xue_hua_device_info {

// Trim trailing/leading ASCII whitespace and CR/LF.
std::string Trim(const std::string& value);

// Drop known BIOS/OEM placeholders (case-insensitive). Empty after trim -> "".
std::string SanitizeHardwareString(std::string value);

// Convert UTF-16 std::wstring to UTF-8 std::string.
std::string WideToUtf8(const std::wstring& wide);

// Format Windows OS version string, correcting "Windows 10" -> "Windows 11"
// when CurrentBuildNumber >= 22000.
std::string FormatWindowsOsVersion(std::string product_name,
                                   const std::string& build_number);

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_STRING_UTILS_H_
