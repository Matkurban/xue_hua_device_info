package com.xuehua.xue_hua_device_info.collectors

import android.content.Context
import android.hardware.display.DisplayManager
import android.view.Display
import android.view.WindowManager
import com.xuehua.xue_hua_device_info.WireDisplayInfo

/** Collects Android default display physical resolution, scale, and refresh rate. */
internal class DisplayInfoCollector(private val context: Context) {
    fun collect(): WireDisplayInfo {
        val display = resolveDefaultDisplay()
        val metrics = context.resources.displayMetrics
        val mode = display?.mode
        val width = (mode?.physicalWidth ?: metrics.widthPixels).toLong()
        val height = (mode?.physicalHeight ?: metrics.heightPixels).toLong()
        val refreshRate =
            when {
                mode != null && mode.refreshRate > 0f -> mode.refreshRate.toDouble()
                display != null && display.refreshRate > 0f -> display.refreshRate.toDouble()
                else -> null
            }
        return WireDisplayInfo(
            width = width,
            height = height,
            scaleFactor = metrics.density.toDouble(),
            refreshRate = refreshRate,
        )
    }

    private fun resolveDefaultDisplay(): Display? {
        val dm = context.getSystemService(Context.DISPLAY_SERVICE) as? DisplayManager
        val fromManager = dm?.getDisplay(Display.DEFAULT_DISPLAY)
        if (fromManager != null) return fromManager
        val wm = context.getSystemService(Context.WINDOW_SERVICE) as? WindowManager
        @Suppress("DEPRECATION")
        return wm?.defaultDisplay
    }
}
