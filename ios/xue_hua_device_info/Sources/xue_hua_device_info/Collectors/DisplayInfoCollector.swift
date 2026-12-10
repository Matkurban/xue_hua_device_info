import UIKit

struct DisplayInfoCollector {
    func collect() -> WireDisplayInfo {
        MainThreadExecutor.run {
            let screen = resolveActiveScreen()
            let bounds = screen.bounds
            let scale = screen.scale
            return WireDisplayInfo(
                width: Int64(bounds.width * scale),
                height: Int64(bounds.height * scale),
                scaleFactor: Double(scale),
                refreshRate: Double(screen.maximumFramesPerSecond)
            )
        }
    }

    private func resolveActiveScreen() -> UIScreen {
        let scenes = UIApplication.shared.connectedScenes.compactMap { $0 as? UIWindowScene }
        if let active = scenes.first(where: { $0.activationState == .foregroundActive }) {
            return active.screen
        }
        if let firstScene = scenes.first {
            return firstScene.screen
        }
        return UIScreen.main
    }
}
