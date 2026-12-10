#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "helpers/string_utils.h"

#include <cctype>
#include <cstdlib>

namespace xue_hua_device_info {

namespace {

std::string ToLowerCopy(std::string value) {
  for (auto& ch : value) {
    ch = static_cast<char>(::tolower(static_cast<unsigned char>(ch)));
  }
  return value;
}

}  // namespace

std::string Trim(const std::string& value) {
  size_t start = 0;
  while (start < value.size() &&
         (value[start] == ' ' || value[start] == '\t' || value[start] == '\n' ||
          value[start] == '\r')) {
    ++start;
  }
  size_t end = value.size();
  while (end > start && (value[end - 1] == ' ' || value[end - 1] == '\t' ||
                         value[end - 1] == '\n' || value[end - 1] == '\r')) {
    --end;
  }
  return value.substr(start, end - start);
}

std::string SanitizeHardwareString(std::string value) {
  value = Trim(value);
  if (value.empty()) {
    return {};
  }
  const std::string lower = ToLowerCopy(value);
  if (lower == "none" || lower == "default string" ||
      lower == "to be filled by o.e.m." || lower == "system serial number" ||
      lower == "o.e.m." || lower == "oem" || lower == "system product name" ||
      lower == "system manufacturer") {
    return {};
  }
  return value;
}

std::string WideToUtf8(const std::wstring& wide) {
  if (wide.empty()) {
    return {};
  }
  const int size = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, nullptr, 0,
                                       nullptr, nullptr);
  if (size <= 1) {
    return {};
  }
  std::string result(static_cast<size_t>(size - 1), '\0');
  WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), -1, result.data(), size,
                      nullptr, nullptr);
  return result;
}

std::string FormatWindowsOsVersion(std::string product_name,
                                   const std::string& build_number) {
  product_name = Trim(product_name);
  const std::string clean_build = Trim(build_number);
  if (!clean_build.empty()) {
    char* end = nullptr;
    const long build = std::strtol(clean_build.c_str(), &end, 10);
    if (end != clean_build.c_str() && *end == '\0' && build >= 22000 &&
        product_name.rfind("Windows 10", 0) == 0) {
      product_name.replace(0, 10, "Windows 11");
    }
  }
  if (!product_name.empty() && !clean_build.empty()) {
    return product_name + " (Build " + clean_build + ")";
  }
  return !product_name.empty() ? product_name : clean_build;
}

}  // namespace xue_hua_device_info
