import 'package:flutter_test/flutter_test.dart';
import 'package:material_ui/material_ui.dart';
import 'package:xue_hua_device_info/src/messages.g.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';
import 'package:xue_hua_device_info_example/main.dart';

class _TestHostApi extends XueHuaDeviceInfoHostApi {
  int deviceCalls = 0;
  int batteryCalls = 0;
  int networkCalls = 0;
  int storageCalls = 0;
  int displayCalls = 0;
  bool failNextBatteryCall = false;

  void resetCounts() {
    deviceCalls = 0;
    batteryCalls = 0;
    networkCalls = 0;
    storageCalls = 0;
    displayCalls = 0;
  }

  @override
  Future<WireDeviceInfo> getDeviceInfo() async {
    deviceCalls++;
    return WireDeviceInfo(
      deviceId: 'test-id',
      manufacturer: 'Apple',
      model: 'MacBookPro',
      name: 'DevMac',
      operatingSystem: 'macos',
      osVersion: '15.0',
      architecture: 'arm64',
    );
  }

  @override
  Future<WireBatteryInfo> getBatteryInfo() async {
    batteryCalls++;
    if (failNextBatteryCall) {
      failNextBatteryCall = false;
      throw StateError('simulated battery failure');
    }
    return WireBatteryInfo(
      level: 92.0,
      isCharging: true,
      chargingState: WireBatteryChargingState.charging,
      healthStatus: WireBatteryHealthStatus.good,
      health: 'Good',
      hasBattery: true,
    );
  }

  @override
  Future<WireNetworkInfo> getNetworkInfo() async {
    networkCalls++;
    return WireNetworkInfo(
      ipAddress: '192.168.1.8',
      connectionType: WireNetworkConnectionType.wifi,
      networkType: 'wifi',
      macAddress: '00:11:22:33:44:55',
      interfaceName: 'en0',
    );
  }

  @override
  Future<WireStorageInfo> getStorageInfo() async {
    storageCalls++;
    return WireStorageInfo(
      totalBytes: 1000000,
      freeBytes: 400000,
      mediumType: WireStorageMediumType.ssd,
      storageType: 'ssd',
    );
  }

  @override
  Future<WireDisplayInfo> getDisplayInfo() async {
    displayCalls++;
    return WireDisplayInfo(
      width: 2560,
      height: 1600,
      scaleFactor: 2.0,
      refreshRate: 120.0,
    );
  }
}

void main() {
  tearDown(() {
    XueHuaDeviceInfo.setHostApiForTesting(null);
  });

  testWidgets('Example app switches across all 5 modules and refreshes independently', (
    WidgetTester tester,
  ) async {
    final fakeApi = _TestHostApi();
    XueHuaDeviceInfo.setHostApiForTesting(fakeApi);
    await tester.pumpWidget(const DeviceInfoExampleApp());
    await tester.pumpAndSettle();

    // Initial branch: Device
    expect(fakeApi.deviceCalls, 1);
    expect(find.byKey(const Key('device_page_title')), findsOneWidget);
    expect(find.byKey(const Key('device_page_content')), findsOneWidget);
    expect(find.text('DevMac'), findsOneWidget);

    // Switch to Battery
    await tester.tap(find.text('电池').first);
    await tester.pumpAndSettle();
    expect(fakeApi.batteryCalls, 1);
    expect(find.byKey(const Key('battery_page_title')), findsOneWidget);
    expect(find.text('92.0%'), findsOneWidget);

    // Independent refresh of Battery only
    fakeApi.resetCounts();
    await tester.tap(find.byKey(const Key('battery_page_refresh_button')));
    await tester.pumpAndSettle();
    expect(fakeApi.batteryCalls, 1);
    expect(fakeApi.deviceCalls, 0);

    // Subsequent failure keeps previously loaded battery content visible
    fakeApi.failNextBatteryCall = true;
    await tester.tap(find.byKey(const Key('battery_page_refresh_button')));
    await tester.pumpAndSettle();
    expect(find.textContaining('上次刷新失败'), findsOneWidget);
    expect(find.byKey(const Key('battery_page_content')), findsOneWidget);

    // Switch to Network
    await tester.tap(find.text('网络').first);
    await tester.pumpAndSettle();
    expect(find.byKey(const Key('network_page_title')), findsOneWidget);
    expect(find.text('192.168.1.8'), findsOneWidget);

    // Switch to Storage
    await tester.tap(find.text('存储').first);
    await tester.pumpAndSettle();
    expect(find.byKey(const Key('storage_page_title')), findsOneWidget);
    expect(find.text('固态硬盘 (SSD)'), findsOneWidget);

    // Switch to Display
    await tester.tap(find.text('屏幕').first);
    await tester.pumpAndSettle();
    expect(find.byKey(const Key('display_page_title')), findsOneWidget);
    expect(find.text('2560x1600'), findsOneWidget);
  });
}
