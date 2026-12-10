package com.xuehua.xue_hua_device_info.helpers

import com.xuehua.xue_hua_device_info.WireNetworkConnectionType
import java.net.Inet4Address
import java.net.InetAddress

/** Pure network address filtering and type mapping helpers for unit testing. */
internal object NetworkAddressHelper {
    /** Maps [WireNetworkConnectionType] to its canonical wire string code. */
    fun mapNetworkType(connectionType: WireNetworkConnectionType): String =
        when (connectionType) {
            WireNetworkConnectionType.WIFI -> "wifi"
            WireNetworkConnectionType.ETHERNET -> "ethernet"
            WireNetworkConnectionType.CELLULAR -> "cellular"
            WireNetworkConnectionType.VPN -> "vpn"
            WireNetworkConnectionType.LOOPBACK -> "loopback"
            WireNetworkConnectionType.NONE -> "none"
            WireNetworkConnectionType.UNKNOWN -> "unknown"
        }

    /**
     * True for a unicast IPv4 that is usable as a local interface address:
     * not loopback, not link-local (`169.254/16`), not Clash-style fake-IP
     * (`198.18.0.0/15`).
     */
    fun isUsableIpv4(address: InetAddress?): Boolean {
        if (address == null || address !is Inet4Address) return false
        if (address.isLoopbackAddress || address.isAnyLocalAddress) return false
        if (address.isLinkLocalAddress) return false
        val bytes = address.address ?: return false
        if (bytes.size != 4) return false
        // RFC 2544 benchmarking range used by Clash Meta / similar local proxies.
        val b0 = bytes[0].toInt() and 0xff
        val b1 = bytes[1].toInt() and 0xff
        if (b0 == 198 && (b1 and 0xfe) == 18) return false // 198.18.0.0/15
        return true
    }

    /** Prefer site-local (RFC 1918) among usable candidates; keep first otherwise. */
    fun pickPreferredIpv4(candidates: List<InetAddress>): String? {
        val usable = candidates.filter { isUsableIpv4(it) }
        if (usable.isEmpty()) return null
        val siteLocal = usable.firstOrNull { it.isSiteLocalAddress }
        return (siteLocal ?: usable.first()).hostAddress
    }

    /**
     * Resolves a consistent (ipAddress, interfaceName) pair without mixing
     * IP and interface name from different network interfaces.
     */
    fun resolveConsistentEndpoint(
        connectionType: WireNetworkConnectionType,
        linkIp: String?,
        linkInterfaceName: String?,
        fallbackPair: Pair<String, String>?,
    ): Pair<String?, String?> {
        if (connectionType == WireNetworkConnectionType.NONE) {
            return null to null
        }
        if (linkIp != null) {
            return linkIp to linkInterfaceName
        }
        if (fallbackPair != null) {
            return fallbackPair.first to fallbackPair.second
        }
        return null to linkInterfaceName
    }
}
