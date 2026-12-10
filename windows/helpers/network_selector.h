#ifndef XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_

#include <cstddef>
#include <string>
#include <vector>

#include "models/adapter_kind_result.h"
#include "models/network_candidate.h"
#include "models/network_selection.h"

namespace xue_hua_device_info {

// RFC 3927 link-local 169.254.0.0/16 (and empty / 127.* are not "usable").
bool IsLinkLocalIpv4(const std::string& ipv4);
bool IsLoopbackIpv4(const std::string& ipv4);

// RFC 2544 benchmarking range 198.18.0.0/15, commonly used by local
// proxy/VPN fake-IP stacks (Clash Meta, Surge, etc.).
bool IsProxyFakeIpv4(const std::string& ipv4);
bool IsUsableIpv4(const std::string& ipv4);

// Map IANA IfType (+ optional description hints) to wifi/ethernet/unknown.
AdapterKindResult ClassifyAdapter(unsigned long if_type,
                                  const std::string& description_utf8 = "");

// Format 6-byte MAC as lowercase colon-separated hex. "" if length != 6 or
// all zeros.
std::string FormatMac(const unsigned char* bytes, size_t length);

// Pick ONE up, non-loopback adapter with a usable IPv4.
NetworkSelection SelectNetwork(const std::vector<NetworkCandidate>& candidates,
                               unsigned long best_if_index = 0);

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_
