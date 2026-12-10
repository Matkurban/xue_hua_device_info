package com.xuehua.xue_hua_device_info.collectors

import android.content.Context
import android.net.ConnectivityManager
import android.net.LinkProperties
import android.net.NetworkCapabilities
import com.xuehua.xue_hua_device_info.WireNetworkConnectionType
import com.xuehua.xue_hua_device_info.WireNetworkInfo
import com.xuehua.xue_hua_device_info.helpers.NetworkAddressHelper
import java.net.Inet4Address
import java.net.InetAddress
import java.net.NetworkInterface

/** Collects Android active network transport and consistent IPv4/interface details. */
internal class NetworkInfoCollector(private val context: Context) {
    fun collect(): WireNetworkInfo {
        val connectivity =
            context.getSystemService(Context.CONNECTIVITY_SERVICE) as? ConnectivityManager
                ?: return WireNetworkInfo(
                    ipAddress = null,
                    connectionType = WireNetworkConnectionType.UNKNOWN,
                    networkType = "unknown",
                    macAddress = null,
                    interfaceName = null,
                )

        val network = connectivity.activeNetwork
        val caps = network?.let { connectivity.getNetworkCapabilities(it) }
        val connectionType =
            when {
                caps == null -> WireNetworkConnectionType.NONE
                caps.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) ->
                    WireNetworkConnectionType.WIFI
                caps.hasTransport(NetworkCapabilities.TRANSPORT_ETHERNET) ->
                    WireNetworkConnectionType.ETHERNET
                caps.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR) ->
                    WireNetworkConnectionType.CELLULAR
                caps.hasTransport(NetworkCapabilities.TRANSPORT_VPN) ->
                    WireNetworkConnectionType.VPN
                else -> WireNetworkConnectionType.UNKNOWN
            }
        val networkType = NetworkAddressHelper.mapNetworkType(connectionType)
        if (connectionType == WireNetworkConnectionType.NONE) {
            return WireNetworkInfo(
                ipAddress = null,
                connectionType = connectionType,
                networkType = networkType,
                macAddress = null,
                interfaceName = null,
            )
        }

        val link = network?.let { connectivity.getLinkProperties(it) }
        val linkIp = ipv4FromLinkProperties(link)
        val fallbackPair = if (linkIp == null) ipv4FromNetworkInterfaces() else null
        val (ip, ifaceName) =
            NetworkAddressHelper.resolveConsistentEndpoint(
                connectionType = connectionType,
                linkIp = linkIp,
                linkInterfaceName = link?.interfaceName,
                fallbackPair = fallbackPair,
            )
        return WireNetworkInfo(
            ipAddress = ip,
            connectionType = connectionType,
            networkType = networkType,
            macAddress = null,
            interfaceName = ifaceName,
        )
    }

    private fun ipv4FromLinkProperties(link: LinkProperties?): String? {
        if (link == null) return null
        val addresses = link.linkAddresses.map { it.address }
        return NetworkAddressHelper.pickPreferredIpv4(addresses)
    }

    private fun ipv4FromNetworkInterfaces(): Pair<String, String>? {
        val interfaces =
            try {
                NetworkInterface.getNetworkInterfaces()
            } catch (_: Exception) {
                null
            } ?: return null
        val candidates = mutableListOf<Pair<InetAddress, String>>()
        for (intf in interfaces) {
            if (!intf.isUp || intf.isLoopback) continue
            for (addr in intf.inetAddresses) {
                if (addr is Inet4Address && NetworkAddressHelper.isUsableIpv4(addr)) {
                    candidates.add(addr to intf.name)
                }
            }
        }
        if (candidates.isEmpty()) return null
        val preferred = candidates.firstOrNull { it.first.isSiteLocalAddress } ?: candidates.first()
        val host = preferred.first.hostAddress ?: return null
        return host to preferred.second
    }
}
