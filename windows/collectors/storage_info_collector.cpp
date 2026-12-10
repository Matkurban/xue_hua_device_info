#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <winioctl.h>

#include "collectors/storage_info_collector.h"

#include <string>

#include "helpers/storage_helper.h"

namespace xue_hua_device_info {

namespace {

std::wstring WindowsVolumeRoot() {
  wchar_t windows_dir[MAX_PATH] = {};
  if (GetWindowsDirectoryW(windows_dir, MAX_PATH) > 0 &&
      windows_dir[0] != L'\0') {
    return std::wstring(1, windows_dir[0]) + L":\\";
  }
  return L"C:\\";
}

std::string ResolveStorageTypeForVolume(const std::wstring& root) {
  if (root.size() < 2 || root[1] != L':') {
    return {};
  }
  const std::wstring volume_path =
      std::wstring(L"\\\\.\\") + root.substr(0, 2);
  HANDLE handle =
      CreateFileW(volume_path.c_str(), 0,
                  FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0,
                  nullptr);
  if (handle == INVALID_HANDLE_VALUE) {
    return {};
  }

  STORAGE_PROPERTY_QUERY query = {};
  query.PropertyId = StorageDeviceSeekPenaltyProperty;
  query.QueryType = PropertyStandardQuery;
  DEVICE_SEEK_PENALTY_DESCRIPTOR result = {};
  DWORD bytes = 0;
  const BOOL ok =
      DeviceIoControl(handle, IOCTL_STORAGE_QUERY_PROPERTY, &query,
                      sizeof(query), &result, sizeof(result), &bytes, nullptr);
  CloseHandle(handle);
  return StorageTypeFromSeekPenalty(ok == TRUE, result.IncursSeekPenalty != 0);
}

}  // namespace

ErrorOr<WireStorageInfo> StorageInfoCollector::Collect() const {
  const std::wstring root = WindowsVolumeRoot();

  ULARGE_INTEGER free_bytes = {};
  ULARGE_INTEGER total_bytes = {};
  if (!GetDiskFreeSpaceExW(root.c_str(), &free_bytes, &total_bytes, nullptr)) {
    return WireStorageInfo(0, 0, WireStorageMediumType::kUnknown);
  }
  const std::string storage_type = ResolveStorageTypeForVolume(root);
  WireStorageMediumType medium_type = WireStorageMediumType::kUnknown;
  if (storage_type == "ssd") {
    medium_type = WireStorageMediumType::kSsd;
  } else if (storage_type == "hdd") {
    medium_type = WireStorageMediumType::kHdd;
  }

  WireStorageInfo info(static_cast<int64_t>(total_bytes.QuadPart),
                       static_cast<int64_t>(free_bytes.QuadPart), medium_type);
  if (!storage_type.empty()) {
    info.set_storage_type(storage_type);
  }
  return info;
}

}  // namespace xue_hua_device_info
