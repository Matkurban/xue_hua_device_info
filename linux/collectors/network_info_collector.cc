#include "collectors/network_info_collector.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>

#include <string>
#include <vector>

#include "helpers/network_selector.h"
#include "helpers/sysfs_reader.h"
#include "models/network_candidate.h"
#include "models/network_selection.h"

namespace xue_hua_device_info {

namespace {

const gchar* NullOrCString(const std::string& value) {
  return value.empty() ? nullptr : value.c_str();
}

std::vector<NetworkCandidate> EnumerateIpv4() {
  std::vector<NetworkCandidate> result;
  struct ifaddrs* ifaddr = nullptr;
  if (getifaddrs(&ifaddr) != 0) {
    return result;
  }
  for (struct ifaddrs* ifa = ifaddr; ifa != nullptr; ifa = ifa->ifa_next) {
    if (ifa->ifa_name == nullptr || ifa->ifa_addr == nullptr ||
        ifa->ifa_addr->sa_family != AF_INET) {
      continue;
    }
    char host[INET_ADDRSTRLEN] = {};
    auto* addr = reinterpret_cast<sockaddr_in*>(ifa->ifa_addr);
    if (inet_ntop(AF_INET, &addr->sin_addr, host, INET_ADDRSTRLEN) == nullptr) {
      continue;
    }
    NetworkCandidate candidate;
    candidate.name = ifa->ifa_name;
    candidate.ipv4 = host;
    candidate.is_up = (ifa->ifa_flags & IFF_UP) != 0;
    candidate.is_loopback = (ifa->ifa_flags & IFF_LOOPBACK) != 0;
    result.push_back(candidate);
  }
  freeifaddrs(ifaddr);
  return result;
}

}  // namespace

XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetNetworkInfoResponse*
NetworkInfoCollector::Collect() {
  const NetworkSelection net = SelectNetwork(
      EnumerateIpv4(),
      ParseDefaultRouteInterface(ReadWholeFile("/proc/net/route")));
  const std::string net_type = net.found ? net.type : "none";
  XueHuaDeviceInfoWireNetworkConnectionType conn_type =
      XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_UNKNOWN;
  if (net_type == "none") {
    conn_type = XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_NONE;
  } else if (net_type == "wifi") {
    conn_type = XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_WIFI;
  } else if (net_type == "ethernet") {
    conn_type = XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_ETHERNET;
  } else if (net_type == "cellular") {
    conn_type = XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_CELLULAR;
  } else if (net_type == "vpn") {
    conn_type = XUE_HUA_DEVICE_INFO_WIRE_NETWORK_CONNECTION_TYPE_VPN;
  }

  g_autoptr(XueHuaDeviceInfoWireNetworkInfo) info =
      xue_hua_device_info_wire_network_info_new(
          NullOrCString(net.ipv4), conn_type, net_type.c_str(),
          NullOrCString(net.mac), NullOrCString(net.name));
  return xue_hua_device_info_xue_hua_device_info_host_api_get_network_info_response_new(
      info);
}

}  // namespace xue_hua_device_info
