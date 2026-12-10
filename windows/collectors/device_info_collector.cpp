#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "collectors/device_info_collector.h"

#include <string>

#include "helpers/string_utils.h"

namespace xue_hua_device_info {

namespace {

std::wstring ReadRegistryString(HKEY root, const wchar_t* sub_key,
                                const wchar_t* value_name) {
  HKEY key = nullptr;
  if (RegOpenKeyExW(root, sub_key, 0, KEY_READ, &key) != ERROR_SUCCESS) {
    return {};
  }
  DWORD type = 0;
  DWORD size = 0;
  if (RegQueryValueExW(key, value_name, nullptr, &type, nullptr, &size) !=
          ERROR_SUCCESS ||
      type != REG_SZ || size == 0) {
    RegCloseKey(key);
    return {};
  }
  std::wstring value(size / sizeof(wchar_t), L'\0');
  if (RegQueryValueExW(key, value_name, nullptr, &type,
                       reinterpret_cast<LPBYTE>(value.data()),
                       &size) != ERROR_SUCCESS) {
    RegCloseKey(key);
    return {};
  }
  RegCloseKey(key);
  while (!value.empty() && value.back() == L'\0') {
    value.pop_back();
  }
  return value;
}

std::string ResolveWindowsArchitecture() {
  SYSTEM_INFO sys_info = {};
  GetNativeSystemInfo(&sys_info);
  switch (sys_info.wProcessorArchitecture) {
    case PROCESSOR_ARCHITECTURE_AMD64:
      return "x86_64";
    case PROCESSOR_ARCHITECTURE_ARM64:
      return "arm64";
    case PROCESSOR_ARCHITECTURE_INTEL:
      return "x86";
    case PROCESSOR_ARCHITECTURE_ARM:
      return "arm";
    default:
      return "unknown";
  }
}

std::string ResolveWindowsOsVersion() {
  const auto product_name = WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE,
      L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
      L"ProductName"));
  const auto build_number = WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE,
      L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion",
      L"CurrentBuildNumber"));
  return FormatWindowsOsVersion(product_name, build_number);
}

}  // namespace

ErrorOr<WireDeviceInfo> DeviceInfoCollector::Collect() const {
  const auto manufacturer = SanitizeHardwareString(WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS",
      L"SystemManufacturer")));
  const auto model = SanitizeHardwareString(WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS",
      L"SystemProductName")));
  const auto serial = SanitizeHardwareString(WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS",
      L"SystemSerialNumber")));
  const auto uuid = WideToUtf8(ReadRegistryString(
      HKEY_LOCAL_MACHINE, L"SOFTWARE\\Microsoft\\Cryptography", L"MachineGuid"));

  wchar_t computer_name[MAX_COMPUTERNAME_LENGTH + 1] = {};
  DWORD name_size = MAX_COMPUTERNAME_LENGTH + 1;
  std::string name;
  if (GetComputerNameW(computer_name, &name_size)) {
    name = WideToUtf8(computer_name);
  }

  const std::string os_ver = ResolveWindowsOsVersion();
  const std::string arch = ResolveWindowsArchitecture();

  WireDeviceInfo info;
  if (!uuid.empty()) info.set_device_id(uuid);
  if (!manufacturer.empty()) info.set_manufacturer(manufacturer);
  if (!model.empty()) info.set_model(model);
  if (!serial.empty()) info.set_serial(serial);
  if (!name.empty()) info.set_name(name);
  info.set_operating_system("windows");
  if (!os_ver.empty()) info.set_os_version(os_ver);
  if (!arch.empty()) info.set_architecture(arch);
  return info;
}

}  // namespace xue_hua_device_info
