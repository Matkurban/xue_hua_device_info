import 'dart:io' show Platform;

import 'package:material_ui/material_ui.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:integration_test/integration_test.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';
import 'package:xue_hua_device_info_example/main.dart' as app;

void main() {
  IntegrationTestWidgetsFlutterBinding.ensureInitialized();

  testWidgets('all public Pigeon APIs return coherent domain models', (
    tester,
  ) async {
    final device = await XueHuaDeviceInfo.getDeviceInfo();
    final battery = await XueHuaDeviceInfo.getBatteryInfo();
    final network = await XueHuaDeviceInfo.getNetworkInfo();
    final storage = await XueHuaDeviceInfo.getStorageInfo();
    final display = await XueHuaDeviceInfo.getDisplayInfo();

    // Device
    expect(device, isA<DeviceInfo>());
    expect(device.name, isNotNull);
    expect(device.name, isNotEmpty);
    expect(device.deviceId, isNotNull);
    expect(device.deviceId, isNotEmpty);
    expect(device.operatingSystem, isNotNull);

    // Battery
    expect(battery, isA<BatteryInfo>());
    if (battery.hasBattery && battery.level != null) {
      expect(battery.level!, inInclusiveRange(0, 100));
    }
    if (!battery.hasBattery) {
      expect(battery.level, isNull);
      expect(battery.isCharging, isNull);
      expect(battery.chargingState, BatteryChargingState.unknown);
    }

    // Network
    expect(network, isA<NetworkInfo>());
    expect(
      network.networkType,
      anyOf('wifi', 'ethernet', 'cellular', 'vpn', 'loopback', 'none', 'unknown'),
    );
    if (network.networkType != 'none') {
      expect(network.ipAddress, isNotNull);
      expect(network.ipAddress, isNot(startsWith('127.')));
      expect(network.ipAddress, isNot(startsWith('169.254.')));
      expect(network.ipAddress, isNot(startsWith('198.18.')));
      expect(network.ipAddress, isNot(startsWith('198.19.')));
    }

    // Storage
    expect(storage.totalBytes, greaterThan(0));
    expect(storage.freeBytes, greaterThanOrEqualTo(0));
    expect(storage.freeBytes, lessThanOrEqualTo(storage.totalBytes));
    expect(storage.usedBytes, equals(storage.totalBytes - storage.freeBytes));
    if (Platform.isLinux || Platform.isWindows || Platform.isMacOS) {
      expect(storage.storageType, anyOf(isNull, 'ssd', 'hdd'));
    }
    if (Platform.isAndroid || Platform.isIOS) {
      expect(storage.storageType, 'internal');
      expect(storage.mediumType, StorageMediumType.internal);
    }
    if (Platform.isMacOS) {
      expect(display.width, greaterThanOrEqualTo(800));
      expect(display.height, greaterThanOrEqualTo(600));
    }

    // Display
    expect(display.width, greaterThan(0));
    expect(display.height, greaterThan(0));
    expect(display.scaleFactor, greaterThan(0));
    if (display.refreshRate != null) {
      expect(display.refreshRate!, greaterThan(0));
    }
  });

  testWidgets('example app loads all 5 module pages and supports switching and refresh', (
    tester,
  ) async {
    app.main();
    await tester.pumpAndSettle(const Duration(seconds: 5));

    // Initial page: Device
    expect(find.byKey(const Key('device_page_title')), findsOneWidget);
    expect(find.byKey(const Key('device_page_content')), findsOneWidget);
    await tester.tap(find.byKey(const Key('device_page_refresh_button')));
    await tester.pumpAndSettle(const Duration(seconds: 2));
    expect(find.byKey(const Key('device_page_content')), findsOneWidget);

    // Switch through remaining 4 tabs
    final tabs = <(String label, String keyPrefix)>[
      ('电池', 'battery_page'),
      ('网络', 'network_page'),
      ('存储', 'storage_page'),
      ('屏幕', 'display_page'),
    ];

    for (final (label, keyPrefix) in tabs) {
      await tester.tap(find.text(label).first);
      await tester.pumpAndSettle(const Duration(seconds: 3));
      expect(find.byKey(Key('${keyPrefix}_title')), findsOneWidget);
      expect(find.byKey(Key('${keyPrefix}_content')), findsOneWidget);

      await tester.tap(find.byKey(Key('${keyPrefix}_refresh_button')));
      await tester.pumpAndSettle(const Duration(seconds: 2));
      expect(find.byKey(Key('${keyPrefix}_content')), findsOneWidget);
    }
  });
}
