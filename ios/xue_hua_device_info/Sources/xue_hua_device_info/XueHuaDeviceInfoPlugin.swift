import Flutter
import Foundation

public class XueHuaDeviceInfoPlugin: NSObject, FlutterPlugin, XueHuaDeviceInfoHostApi {
    private let deviceCollector = DeviceInfoCollector()
    private let batteryCollector = BatteryInfoCollector()
    private let networkCollector = NetworkInfoCollector()
    private let storageCollector = StorageInfoCollector()
    private let displayCollector = DisplayInfoCollector()

    public static func register(with registrar: FlutterPluginRegistrar) {
        let instance = XueHuaDeviceInfoPlugin()
        instance.networkCollector.start()
        registrar.publish(instance)
        XueHuaDeviceInfoHostApiSetup.register(api: instance, registrar: registrar)
    }

    public func detachFromEngine(for registrar: FlutterPluginRegistrar) {
        networkCollector.stop()
        XueHuaDeviceInfoHostApiSetup.unregister(api: self, registrar: registrar)
    }

    deinit {
        networkCollector.stop()
    }

    func getDeviceInfo() throws -> WireDeviceInfo {
        deviceCollector.collect()
    }

    func getBatteryInfo() throws -> WireBatteryInfo {
        batteryCollector.collect()
    }

    func getNetworkInfo() throws -> WireNetworkInfo {
        networkCollector.collect()
    }

    func getStorageInfo() throws -> WireStorageInfo {
        storageCollector.collect()
    }

    func getDisplayInfo() throws -> WireDisplayInfo {
        displayCollector.collect()
    }
}
