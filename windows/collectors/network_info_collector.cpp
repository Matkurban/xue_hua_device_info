#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
// Winsock2 must be included before windows.h.
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iphlpapi.h>

#include "collectors/network_info_collector.h"

#include <string>
#include <vector>

#include "helpers/network_selector.h"
#include "helpers/string_utils.h"
#include "models/network_candidate.h"

namespace xue_hua_device_info {

namespace {

unsigned long BestIpv4InterfaceIndex() {
  sockaddr_in dest = {};
  dest.sin_family = AF_INET;
  inet_pton(AF_INET, "1.1.1.1", &dest.sin_addr);
  DWORD index = 0;
  if (GetBestInterfaceEx(reinterpret_cast<sockaddr*>(&dest), &index) ==
      NO_ERROR) {
    return index;
  }
  return 0;
}

std::vector<NetworkCandidate> CollectNetworkCandidates() {
  std::vector<NetworkCandidate> out;
  constexpr ULONG kFlags = GAA_FLAG_INCLUDE_PREFIX | GAA_FLAG_INCLUDE_GATEWAYS;
  constexpr int kMaxAttempts = 3;

  ULONG size = 15000;
  std::vector<unsigned char> buffer;
  ULONG status = ERROR_BUFFER_OVERFLOW;

  for (int attempt = 0; attempt < kMaxAttempts && status == ERROR_BUFFER_OVERFLOW;
       ++attempt) {
    buffer.resize(size);
    auto* addresses = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
    status = GetAdaptersAddresses(AF_INET, kFlags, nullptr, addresses, &size);
  }
  if (status != NO_ERROR || buffer.empty()) {
    return out;
  }

  auto* addresses = reinterpret_cast<IP_ADAPTER_ADDRESSES*>(buffer.data());
  for (auto* adapter = addresses; adapter != nullptr; adapter = adapter->Next) {
    NetworkCandidate candidate;
    candidate.if_index = adapter->IfIndex;
    candidate.if_type = adapter->IfType;
    candidate.is_up = adapter->OperStatus == IfOperStatusUp;
    candidate.is_loopback = adapter->IfType == IF_TYPE_SOFTWARE_LOOPBACK;
    candidate.ipv4_metric = adapter->Ipv4Metric;
    if (adapter->Description != nullptr) {
      candidate.description = WideToUtf8(adapter->Description);
    }
    if (adapter->PhysicalAddressLength == 6) {
      candidate.mac =
          FormatMac(adapter->PhysicalAddress, adapter->PhysicalAddressLength);
    }
    std::string fallback_ip;
    for (auto* unicast = adapter->FirstUnicastAddress; unicast != nullptr;
         unicast = unicast->Next) {
      if (unicast->Address.lpSockaddr == nullptr ||
          unicast->Address.lpSockaddr->sa_family != AF_INET) {
        continue;
      }
      auto* addr =
          reinterpret_cast<sockaddr_in*>(unicast->Address.lpSockaddr);
      char ip[INET_ADDRSTRLEN] = {};
      if (inet_ntop(AF_INET, &(addr->sin_addr), ip, INET_ADDRSTRLEN) ==
          nullptr) {
        continue;
      }
      std::string candidate_ip(ip);
      if (IsUsableIpv4(candidate_ip)) {
        candidate.ipv4 = candidate_ip;
        break;
      }
      if (fallback_ip.empty() && !candidate_ip.empty() &&
          !IsLoopbackIpv4(candidate_ip)) {
        fallback_ip = candidate_ip;
      }
    }
    if (candidate.ipv4.empty()) {
      candidate.ipv4 = fallback_ip;
    }
    out.push_back(std::move(candidate));
  }
  return out;
}

}  // namespace

ErrorOr<WireNetworkInfo> NetworkInfoCollector::Collect() const {
  const auto selection =
      SelectNetwork(CollectNetworkCandidates(), BestIpv4InterfaceIndex());
  if (!selection.found) {
    const auto conn_type = selection.type == "none"
                               ? WireNetworkConnectionType::kNone
                               : WireNetworkConnectionType::kUnknown;
    return WireNetworkInfo(conn_type, selection.type);
  }

  WireNetworkConnectionType conn_type = WireNetworkConnectionType::kUnknown;
  if (selection.type == "wifi") {
    conn_type = WireNetworkConnectionType::kWifi;
  } else if (selection.type == "ethernet") {
    conn_type = WireNetworkConnectionType::kEthernet;
  } else if (selection.type == "cellular") {
    conn_type = WireNetworkConnectionType::kCellular;
  } else if (selection.type == "vpn") {
    conn_type = WireNetworkConnectionType::kVpn;
  }

  WireNetworkInfo info(conn_type, selection.type);
  if (!selection.ipv4.empty()) info.set_ip_address(selection.ipv4);
  if (!selection.mac.empty()) info.set_mac_address(selection.mac);
  if (!selection.interface_name.empty()) {
    info.set_interface_name(selection.interface_name);
  }
  return info;
}

}  // namespace xue_hua_device_info
