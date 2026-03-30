pragma Singleton
import QtQuick 2.15
import QtQuick.Effects
import Qt.labs.stylekit 1.1

QtObject {
    id: theme
    
    // Theme properties
    property bool isDark: true
    property string currentTheme: "dark"
    property string accentColor: "#0078D4"
    property bool glassmorphismEnabled: true
    property bool animationsEnabled: true
    property real globalOpacity: 1.0
    
    // Qt 6.11 StyleKit properties
    property StyleKit styleKit: StyleKit {
        // Modern color palette
        property color primary: "#0078D4"
        property color primaryDark: "#106EBE"
        property color accent: "#FF6B35"
        property color accentDark: "#E55A2B"
        
        // Glassmorphism colors
        property color glass: "rgba(255,255,255,0.1)"
        property color glassHover: "rgba(255,255,255,0.15)"
        property color glassActive: "rgba(255,255,255,0.2)"
        
        // Background colors
        property color background: "#0F0F0F"
        property color surface: "#1A1A1A"
        property color card: "#252525"
        property color cardHover: "#2D2D30"
        property color cardActive: "#333337"
        
        // Text colors
        property color textPrimary: "#FFFFFF"
        property color textSecondary: "#A0A0A0"
        property color textDisabled: "#606060"
        property color textAccent: "#0078D4"
        
        // Status colors
        property color success: "#34D399"
        property color warning: "#F59E0B"
        property color error: "#EF4444"
        property color info: "#3B82F6"
        
        // Border colors
        property color border: "rgba(255,255,255,0.1)"
        property color borderActive: "rgba(255,255,255,0.2)"
        property color borderAccent: "#0078D4"
        
        // Shadow colors
        property color shadow: "rgba(0,0,0,0.3)"
        property color shadowLight: "rgba(0,0,0,0.15)"
        
        // Typography
        property font fontFamily: "Segoe UI Variable"
        property font monoFamily: "SF Mono, JetBrains Mono, Consolas"
        
        // Font sizes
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
        
        // Qt 6.11 Canvas Painter properties
        property real canvasAntialiasing: 2.0
        property bool canvasShadows: true
        property bool canvasGradients: true
        property bool canvasColorEffects: true
        
        // Qt 6.11 Effects properties
        property real effectBlur: 15.0
        property real effectOpacity: 0.8
        property color effectColor: "#0078D4"
        
        // Theme variants
        readonly property var themes: ({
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
            },
            "neon": {
                primary: "#FF00FF",
                accent: "#00FFFF",
                background: "#0A0A0A",
                surface: "#1A1A2E"
            },
            "cyberpunk": {
                primary: "#FF1493",
                accent: "#00CED1",
                background: "#0D0221",
                surface: "#1A1A3E"
            }
        })
        
        // Qt 6.11 modern gradients
        readonly property var gradients: ({
            "glass": ["rgba(255,255,255,0.2)", "rgba(255,255,255,0.05)"],
            "primary": ["#0078D4", "#106EBE"],
            "accent": ["#FF6B35", "#E55A2B"],
            "success": ["#34D399", "#10B981"],
            "warning": ["#F59E0B", "#D97706"],
            "error": ["#EF4444", "#DC2626"],
            "cyber": ["#FF00FF", "#00FFFF"],
            "neon": ["#00FF41", "#FF0080"]
        })
        
        // Qt 6.11 shadow presets
        readonly property var shadows: ({
            "glass": {
                blur: 20,
                spread: 0,
                color: "rgba(0,0,0,0.3)",
                offset: { x: 0, y: 4 }
            },
            "card": {
                blur: 15,
                spread: 0,
                color: "rgba(0,0,0,0.2)",
                offset: { x: 0, y: 2 }
            },
            "button": {
                blur: 10,
                spread: 0,
                color: "rgba(0,0,0,0.15)",
                offset: { x: 0, y: 1 }
            },
            "neon": {
                blur: 30,
                spread: 5,
                color: "#FF00FF",
                offset: { x: 0, y: 0 }
            }
        })
    }
    
    // Dynamic theme switching
    function setTheme(themeName) {
        if (styleKit.themes[themeName]) {
            var variant = styleKit.themes[themeName]
            styleKit.primary = variant.primary
            styleKit.accent = variant.accent
            styleKit.background = variant.background
            styleKit.surface = variant.surface
            currentTheme = themeName
        }
    }
    
    // Color utilities
    function getStatusColor(status) {
        switch(status.toLowerCase()) {
            case "running":
            case "active":
            case "online":
            case "connected":
                return styleKit.success
            case "stopped":
            case "inactive":
            case "offline":
            case "disconnected":
                return styleKit.textDisabled
            case "error":
            case "failed":
            case "critical":
                return styleKit.error
            case "warning":
            case "pending":
                return styleKit.warning
            default:
                return styleKit.info
        }
    }
    
    function getSeverityColor(severity) {
        switch(severity.toLowerCase()) {
            case "critical":
            case "high":
                return styleKit.error
            case "medium":
                return styleKit.warning
            case "low":
                return styleKit.info
            default:
                return styleKit.textSecondary
        }
    }
    
    function getMetricColor(value, yellowThreshold, redThreshold) {
        if (value >= redThreshold) {
            return styleKit.error
        } else if (value >= yellowThreshold) {
            return styleKit.warning
        } else {
            return styleKit.success
        }
    }
    
    // Qt 6.11 Canvas Painter utilities
    function getCanvasGradient(type, colors) {
        if (!colors) {
            colors = styleKit.gradients[type] || styleKit.gradients.primary
        }
        return colors
    }
    
    function getCanvasShadow(type) {
        return styleKit.shadows[type] || styleKit.shadows.glass
    }
    
    // Qt 6.11 Effects utilities
    function getEffect(type, properties) {
        var effect = {
            type: type,
            blur: styleKit.effectBlur,
            opacity: styleKit.effectOpacity,
            color: styleKit.effectColor
        }
        
        if (properties) {
            Object.assign(effect, properties)
        }
        
        return effect
    }
    
    // Glassmorphism gradient
    function getGlassGradient(opacity) {
        return "linear-gradient(135deg, rgba(255,255,255," + opacity + ") 0%, rgba(255,255,255," + (opacity * 0.5) + ") 100%)"
    }
    
    // Animation utilities
    function createAnimation(target, property, toValue, duration) {
        return {
            target: target,
            property: property,
            to: toValue,
            duration: duration || styleKit.durationNormal,
            easing: styleKit.easingOut
        }
    }
    
    // Signal for theme changes
    signal themeChanged()
    
    // Property bindings
    onCurrentThemeChanged: themeChanged()
    onAccentColorChanged: themeChanged()
    onIsDarkChanged: themeChanged()
}
