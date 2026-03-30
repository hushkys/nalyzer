pragma Singleton
import QtQuick 2.15

QtObject {
    id: theme
    
    // Theme properties
    property bool isDark: true
    property string currentTheme: "dark"
    
    // Color palette - Dark theme
    readonly property color primary: "#0078D4"
    readonly property color primaryDark: "#106EBE"
    readonly property color accent: "#FF6B35"
    readonly property color accentDark: "#E55A2B"
    
    // Background colors
    readonly property color background: "#0F0F0F"
    readonly property color surface: "#1A1A1A"
    readonly property color card: "#252525"
    readonly property color cardHover: "#2D2D30"
    readonly property color cardActive: "#333337"
    
    // Text colors
    readonly property color textPrimary: "#FFFFFF"
    readonly property color textSecondary: "#A0A0A0"
    readonly property color textDisabled: "#606060"
    readonly property color textAccent: "#0078D4"
    
    // Status colors
    readonly property color success: "#34D399"
    readonly property color warning: "#F59E0B"
    readonly property color error: "#EF4444"
    readonly property color info: "#3B82F6"
    
    // Border colors
    readonly property color border: "rgba(255,255,255,0.1)"
    readonly property color borderActive: "rgba(255,255,255,0.2)"
    readonly property color borderAccent: "#0078D4"
    
    // Shadow colors
    readonly property color shadow: "rgba(0,0,0,0.3)"
    readonly property color shadowLight: "rgba(0,0,0,0.15)"
    
    // Glassmorphism colors
    readonly property color glass: "rgba(255,255,255,0.1)"
    readonly property color glassHover: "rgba(255,255,255,0.15)"
    readonly property color glassActive: "rgba(255,255,255,0.2)"
    
    // Typography
    readonly property font fontFamily: "Segoe UI Variable"
    readonly property font monoFamily: "SF Mono, JetBrains Mono, Consolas"
    
    readonly property int fontSizeXSmall: 10
    readonly property int fontSizeSmall: 12
    readonly property int fontSizeMedium: 14
    readonly property int fontSizeLarge: 16
    readonly property int fontSizeXLarge: 20
    readonly property int fontSizeXXLarge: 24
    readonly property int fontSizeXXXLarge: 32
    
    // Spacing
    readonly property int spacingXSmall: 4
    readonly property int spacingSmall: 8
    readonly property int spacingMedium: 16
    readonly property int spacingLarge: 24
    readonly property int spacingXLarge: 32
    readonly property int spacingXXLarge: 48
    
    // Border radius
    readonly property int radiusXSmall: 4
    readonly property int radiusSmall: 8
    readonly property int radiusMedium: 12
    readonly property int radiusLarge: 16
    readonly property int radiusXLarge: 20
    readonly property int radiusXXLarge: 24
    
    // Animation durations
    readonly property int durationFast: 150
    readonly property int durationNormal: 300
    readonly property int durationSlow: 500
    
    // Easing curves
    readonly property string easingOut: "OutCubic"
    readonly property string easingIn: "InCubic"
    readonly property string easingInOut: "InOutCubic"
    
    // Glassmorphism properties
    readonly property real glassOpacity: 0.1
    readonly property real glassHoverOpacity: 0.15
    readonly property real glassActiveOpacity: 0.2
    readonly property real glassBlur: 20.0
    readonly property real glassBorderOpacity: 0.2
    
    // Theme switching
    function setTheme(themeName) {
        currentTheme = themeName
        isDark = themeName === "dark"
        
        // Update colors based on theme
        if (isDark) {
            // Dark theme colors (already set as readonly)
        } else {
            // Light theme colors would be set here
        }
    }
    
    // Color utilities
    function getStatusColor(status) {
        switch(status.toLowerCase()) {
            case "running":
            case "active":
            case "online":
            case "connected":
                return success
            case "stopped":
            case "inactive":
            case "offline":
            case "disconnected":
                return textDisabled
            case "error":
            case "failed":
            case "critical":
                return error
            case "warning":
            case "pending":
                return warning
            default:
                return info
        }
    }
    
    function getSeverityColor(severity) {
        switch(severity.toLowerCase()) {
            case "critical":
            case "high":
                return error
            case "medium":
                return warning
            case "low":
                return info
            default:
                return textSecondary
        }
    }
    
    function getMetricColor(value, yellowThreshold, redThreshold) {
        if (value >= redThreshold) {
            return error
        } else if (value >= yellowThreshold) {
            return warning
        } else {
            return success
        }
    }
    
    // Glassmorphism gradient
    function getGlassGradient(opacity) {
        return "linear-gradient(135deg, rgba(255,255,255," + opacity + ") 0%, rgba(255,255,255," + (opacity * 0.5) + ") 100%)"
    }
    
    // Theme variants
    property variant themes: ({
        "midnight": {
            primary: "#4A69BD",
            accent: "#FF6B9D",
            background: "#0A0E27",
            surface: "#151931"
        },
        "sunset": {
            primary: "#FF6B35",
            accent: "#F7931E",
            background: "#1A0F0F",
            surface: "#251A1A"
        },
        "forest": {
            primary: "#27AE60",
            accent: "#52C234",
            background: "#0F1A0F",
            surface: "#1A251A"
        },
        "ocean": {
            primary: "#3498DB",
            accent: "#2ECC71",
            background: "#0F1419",
            surface: "#1A1F24"
        }
    })
    
    function applyThemeVariant(themeName) {
        if (themes[themeName]) {
            var variant = themes[themeName]
            // Apply variant colors (would need to be mutable properties)
            console.log("Applied theme variant:", themeName)
        }
    }
}
