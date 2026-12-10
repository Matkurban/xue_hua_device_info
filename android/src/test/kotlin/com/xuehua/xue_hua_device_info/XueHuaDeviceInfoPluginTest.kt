package com.xuehua.xue_hua_device_info

import com.xuehua.xue_hua_device_info.helpers.BatteryValueMapper
import com.xuehua.xue_hua_device_info.helpers.NetworkAddressHelper
import java.net.InetAddress
import kotlin.test.Test
import kotlin.test.assertEquals
import kotlin.test.assertFalse
import kotlin.test.assertNull
import kotlin.test.assertTrue

internal class XueHuaDeviceInfoPluginTest {
    @Test
    fun sanitizeBatteryLevel_validRange() {
        assertEquals(0.0, BatteryValueMapper.sanitizeBatteryLevel(0))
        assertEquals(85.0, BatteryValueMapper.sanitizeBatteryLevel(85))
        assertEquals(100.0, BatteryValueMapper.sanitizeBatteryLevel(100))
    }

    @Test
    fun sanitizeBatteryLevel_intMinAndOutOfRange_areNull() {
        assertNull(BatteryValueMapper.sanitizeBatteryLevel(Int.MIN_VALUE))
        assertNull(BatteryValueMapper.sanitizeBatteryLevel(-1))
        assertNull(BatteryValueMapper.sanitizeBatteryLevel(101))
    }

    @Test
    fun resolveBatteryLevel_fallsBackToIntentWhenManagerUnavailable() {
        assertEquals(75.0, BatteryValueMapper.resolveBatteryLevel(Int.MIN_VALUE, 75, 100))
        assertEquals(50.0, BatteryValueMapper.resolveBatteryLevel(-1, 25, 50))
        assertEquals(100.0, BatteryValueMapper.resolveBatteryLevel(Int.MIN_VALUE, 120, 100))
        assertEquals(82.0, BatteryValueMapper.resolveBatteryLevel(82, 50, 100))
        assertNull(BatteryValueMapper.resolveBatteryLevel(Int.MIN_VALUE, -1, 100))
        assertNull(BatteryValueMapper.resolveBatteryLevel(Int.MIN_VALUE, 50, 0))
    }

    @Test
    fun mapBatteryHealth_knownCodes() {
        assertEquals("good", BatteryValueMapper.mapBatteryHealth(2))
        assertEquals("overheat", BatteryValueMapper.mapBatteryHealth(3))
        assertEquals("dead", BatteryValueMapper.mapBatteryHealth(4))
        assertEquals("over_voltage", BatteryValueMapper.mapBatteryHealth(5))
        assertEquals("unspecified_failure", BatteryValueMapper.mapBatteryHealth(6))
        assertEquals("cold", BatteryValueMapper.mapBatteryHealth(7))
        assertEquals("unknown", BatteryValueMapper.mapBatteryHealth(1))
        assertEquals("unknown", BatteryValueMapper.mapBatteryHealth(-1))
        assertEquals("unknown", BatteryValueMapper.mapBatteryHealth(99))
    }

    @Test
    fun mapBatteryHealthStatus_and_mapChargingState() {
        assertEquals(WireBatteryHealthStatus.GOOD, BatteryValueMapper.mapBatteryHealthStatus(2))
        assertEquals(WireBatteryHealthStatus.OVERHEAT, BatteryValueMapper.mapBatteryHealthStatus(3))
        assertEquals(WireBatteryHealthStatus.UNKNOWN, BatteryValueMapper.mapBatteryHealthStatus(-1))

        assertEquals(WireBatteryChargingState.CHARGING, BatteryValueMapper.mapChargingState(2))
        assertEquals(WireBatteryChargingState.DISCHARGING, BatteryValueMapper.mapChargingState(3))
        assertEquals(WireBatteryChargingState.NOT_CHARGING, BatteryValueMapper.mapChargingState(4))
        assertEquals(WireBatteryChargingState.FULL, BatteryValueMapper.mapChargingState(5))
        assertEquals(WireBatteryChargingState.UNKNOWN, BatteryValueMapper.mapChargingState(-1))
    }

    @Test
    fun mapNetworkType_mapsAllConnectionTypesIncludingVpn() {
        assertEquals("wifi", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.WIFI))
        assertEquals("ethernet", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.ETHERNET))
        assertEquals("cellular", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.CELLULAR))
        assertEquals("vpn", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.VPN))
        assertEquals("loopback", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.LOOPBACK))
        assertEquals("none", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.NONE))
        assertEquals("unknown", NetworkAddressHelper.mapNetworkType(WireNetworkConnectionType.UNKNOWN))
    }

    @Test
    fun isUsableIpv4_filtersLoopbackLinkLocalAndFakeIp() {
        assertFalse(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("127.0.0.1")))
        assertFalse(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("169.254.1.2")))
        assertFalse(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("198.18.0.1")))
        assertFalse(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("198.19.255.1")))
        assertTrue(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("192.168.1.10")))
        assertTrue(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("10.0.0.5")))
        assertTrue(NetworkAddressHelper.isUsableIpv4(InetAddress.getByName("8.8.8.8")))
    }

    @Test
    fun pickPreferredIpv4_prefersSiteLocal() {
        val picked =
            NetworkAddressHelper.pickPreferredIpv4(
                listOf(
                    InetAddress.getByName("8.8.8.8"),
                    InetAddress.getByName("192.168.0.20"),
                    InetAddress.getByName("169.254.1.1"),
                ),
            )
        assertEquals("192.168.0.20", picked)
    }

    @Test
    fun pickPreferredIpv4_skipsAllUnusable() {
        assertNull(
            NetworkAddressHelper.pickPreferredIpv4(
                listOf(
                    InetAddress.getByName("127.0.0.1"),
                    InetAddress.getByName("169.254.1.1"),
                    InetAddress.getByName("198.18.0.1"),
                ),
            ),
        )
    }

    @Test
    fun resolveConsistentEndpoint_preventsOfflineLeakAndCrossInterfaceMix() {
        // Offline returns null/null even if fallback interface exists.
        assertEquals(
            null to null,
            NetworkAddressHelper.resolveConsistentEndpoint(
                connectionType = WireNetworkConnectionType.NONE,
                linkIp = "192.168.1.10",
                linkInterfaceName = "wlan0",
                fallbackPair = "10.0.0.2" to "eth0",
            ),
        )

        // When link has IPv4, use link IP and link interface name.
        assertEquals(
            "192.168.1.10" to "wlan0",
            NetworkAddressHelper.resolveConsistentEndpoint(
                connectionType = WireNetworkConnectionType.WIFI,
                linkIp = "192.168.1.10",
                linkInterfaceName = "wlan0",
                fallbackPair = "10.0.0.2" to "eth0",
            ),
        )

        // When active link is IPv6-only, fallback returns matched (ip, iface) pair instead of mixing.
        assertEquals(
            "10.0.0.2" to "wlan0",
            NetworkAddressHelper.resolveConsistentEndpoint(
                connectionType = WireNetworkConnectionType.CELLULAR,
                linkIp = null,
                linkInterfaceName = "rmnet_data0",
                fallbackPair = "10.0.0.2" to "wlan0",
            ),
        )

        // When neither link nor fallback has IPv4, keep link interface name with null IP.
        assertEquals(
            null to "rmnet_data0",
            NetworkAddressHelper.resolveConsistentEndpoint(
                connectionType = WireNetworkConnectionType.CELLULAR,
                linkIp = null,
                linkInterfaceName = "rmnet_data0",
                fallbackPair = null,
            ),
        )
    }

    @Test
    fun pigeonDataClasses_roundTripToList() {
        val device =
            WireDeviceInfo(
                deviceId = "id-1",
                manufacturer = "Google",
                model = "Pixel",
                serial = null,
                name = "Pixel 9",
                operatingSystem = "android",
                osVersion = "16",
                architecture = "arm64-v8a",
            )
        assertEquals(device, WireDeviceInfo.fromList(device.toList()))
    }
}
