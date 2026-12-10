import Cocoa
import CoreGraphics

struct DisplayInfoCollector {
    func collect() -> WireDisplayInfo {
        let displayId = CGMainDisplayID()
        let mode = CGDisplayCopyDisplayMode(displayId)

        // Prefer CGDisplayMode pixel dimensions (physical Retina pixels).
        // CGDisplayPixelsWide/High can report the point size on HiDPI.
        let width: Int64
        let height: Int64
        if let mode, mode.pixelWidth > 0, mode.pixelHeight > 0 {
            width = Int64(mode.pixelWidth)
            height = Int64(mode.pixelHeight)
        } else {
            width = Int64(CGDisplayPixelsWide(displayId))
            height = Int64(CGDisplayPixelsHigh(displayId))
        }

        var refresh: Double?
        if let mode, mode.refreshRate > 0 {
            refresh = mode.refreshRate
        }

        let screenMetrics: (scale: Double, fps: Double?) = MainThreadExecutor.run {
            let matchingScreen = NSScreen.screens.first { screen in
                (screen.deviceDescription[NSDeviceDescriptionKey("NSScreenNumber")] as? CGDirectDisplayID) == displayId
            } ?? NSScreen.main ?? NSScreen.screens.first

            let scale = Double(matchingScreen?.backingScaleFactor ?? 1.0)
            var fps: Double?
            if #available(macOS 12.0, *), let screen = matchingScreen, screen.maximumFramesPerSecond > 0 {
                fps = Double(screen.maximumFramesPerSecond)
            }
            return (scale, fps)
        }

        // Built-in panels sometimes report 0 from CG; NSScreen.maximumFramesPerSecond is reliable (macOS 12+).
        if refresh == nil {
            refresh = screenMetrics.fps
        }

        return WireDisplayInfo(
            width: width,
            height: height,
            scaleFactor: screenMetrics.scale,
            refreshRate: refresh
        )
    }
}
