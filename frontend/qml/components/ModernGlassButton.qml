import QtQuick 2.15
import QtQuick.Effects
import Qt.labs.stylekit 1.1
import QtCanvasPainter 1.11
import QtQuick.Timeline 1.11
import "../styles" as Styles

Rectangle {
    id: root
    
    // Public properties
    property alias text: buttonText.text
    property alias icon: iconText.text
    property bool highlighted: false
    property color accent: theme.styleKit.accent
    property bool flat: false
    property bool enabled: true
    property string themeVariant: "primary"
    property bool canvasEnabled: true
    property bool effectsEnabled: true
    property bool timelineEnabled: true
    
    // Default dimensions
    implicitWidth: 120
    implicitHeight: 48
    
    // Modern glassmorphism appearance
    color: flat ? "transparent" : (highlighted ? Qt.rgba(1, 1, 1, 0.2) : Qt.rgba(1, 1, 1, 0.1))
    radius: theme.styleKit.radiusSmall
    border.color: highlighted ? accent : theme.styleKit.border
    border.width: flat ? 0 : 1
    
    // Qt 6.11 Canvas Painter layer
    Canvas {
        id: canvasLayer
        anchors.fill: parent
        anchors.margins: 1
        radius: parent.radius - 1
        visible: canvasEnabled && !flat
        
        onPaint: {
            var ctx = getContext("2d")
            
            // Clear canvas
            ctx.clearRect(0, 0, width, height)
            
            // Set canvas properties
            ctx.antialias = theme.styleKit.canvasAntialiasing
            ctx.globalAlpha = enabled ? 1.0 : 0.5
            
            // Create modern gradient
            var gradient = ctx.createLinearGradient(0, 0, width, height)
            var colors = theme.getCanvasGradient(themeVariant)
            
            for (var i = 0; i < colors.length; i++) {
                gradient.addColorStop(i / (colors.length - 1), colors[i])
            }
            
            // Fill with gradient
            ctx.fillStyle = gradient
            ctx.beginPath()
            ctx.roundRect(0, 0, width, height, radius)
            ctx.fill()
            
            // Add glassmorphism effects
            if (theme.styleKit.canvasShadows) {
                // Inner glow
                ctx.shadowColor = highlighted ? accent : "rgba(255,255,255,0.2)"
                ctx.shadowBlur = 8
                ctx.shadowOffsetX = 0
                ctx.shadowOffsetY = 0
                
                ctx.strokeStyle = "rgba(255,255,255,0.3)"
                ctx.lineWidth = 1
                ctx.stroke()
            }
            
            // Add corner highlights
            if (highlighted) {
                ctx.shadowColor = accent
                ctx.shadowBlur = 15
                ctx.shadowOffsetX = 0
                ctx.shadowOffsetY = 0
                
                ctx.strokeStyle = accent
                ctx.lineWidth = 2
                ctx.stroke()
            }
        }
        
        onEnabledChanged: requestPaint()
        onHighlightedChanged: requestPaint()
        onAccentChanged: requestPaint()
    }
    
    // Qt 6.11 Effects layer
    MultiEffect {
        id: effectsLayer
        anchors.fill: parent
        visible: effectsEnabled && !flat
        
        // Glassmorphism blur
        Blur {
            id: blurEffect
            radius: 10
            samples: 15
            visible: !flat
        }
        
        // Color overlay for accent
        ColorOverlay {
            id: colorOverlay
            color: highlighted ? accent : "transparent"
            opacity: 0.15
            visible: highlighted
        }
        
        // Glow effect
        Glow {
            id: glowEffect
            radius: 12
            samples: 25
            color: highlighted ? accent : "transparent"
            spread: 0.3
            visible: highlighted
        }
    }
    
    // Content
    Row {
        anchors.centerIn: parent
        spacing: 8
        
        Text {
            id: iconText
            visible: text !== ""
            color: enabled ? (highlighted ? accent : theme.styleKit.textPrimary) : theme.styleKit.textDisabled
            font.pixelSize: theme.styleKit.fontSizeLarge
            font.family: theme.styleKit.fontFamily
            anchors.verticalCenter: parent.verticalCenter
            
            // Qt 6.11 text effects
            layer.enabled: highlighted
            layer.effect: DropShadow {
                color: accent
                radius: 3
                samples: 7
                horizontalOffset: 0
                verticalOffset: 0
            }
        }
        
        Text {
            id: buttonText
            color: enabled ? (highlighted ? accent : theme.styleKit.textPrimary) : theme.styleKit.textDisabled
            font.pixelSize: theme.styleKit.fontSizeMedium
            font.bold: true
            font.family: theme.styleKit.fontFamily
            anchors.verticalCenter: parent.verticalCenter
        }
    }
    
    // Qt 6.11 Timeline for complex animations
    Timeline {
        id: timeline
        enabled: timelineEnabled
        
        animations: [
            TimelineAnimation {
                id: hoverInAnimation
                onRunningChanged: if (running) start()
                
                Keyframe {
                    target: root
                    property: "scale"
                    value: 1.0
                    frame: 0
                }
                
                Keyframe {
                    easing.type: Easing.OutCubic
                    target: root
                    property: "scale"
                    value: 1.05
                    frame: 150
                }
                
                Keyframe {
                    target: canvasLayer
                    property: "opacity"
                    value: 1.0
                    frame: 0
                }
                
                Keyframe {
                    target: canvasLayer
                    property: "opacity"
                    value: 1.2
                    frame: 150
                }
            },
            
            TimelineAnimation {
                id: hoverOutAnimation
                onRunningChanged: if (running) start()
                
                Keyframe {
                    target: root
                    property: "scale"
                    value: 1.05
                    frame: 0
                }
                
                Keyframe {
                    easing.type: Easing.OutCubic
                    target: root
                    property: "scale"
                    value: 1.0
                    frame: 150
                }
                
                Keyframe {
                    target: canvasLayer
                    property: "opacity"
                    value: 1.2
                    frame: 0
                }
                
                Keyframe {
                    target: canvasLayer
                    property: "opacity"
                    value: 1.0
                    frame: 150
                }
            },
            
            TimelineAnimation {
                id: pressAnimation
                onRunningChanged: if (running) start()
                
                Keyframe {
                    target: root
                    property: "scale"
                    value: 1.0
                    frame: 0
                }
                
                Keyframe {
                    easing.type: Easing.OutCubic
                    target: root
                    property: "scale"
                    value: 0.95
                    frame: 100
                }
                
                Keyframe {
                    target: effectsLayer
                    property: "opacity"
                    value: 1.0
                    frame: 0
                }
                
                Keyframe {
                    target: effectsLayer
                    property: "opacity"
                    value: 1.3
                    frame: 100
                }
            },
            
            TimelineAnimation {
                id: releaseAnimation
                onRunningChanged: if (running) start()
                
                Keyframe {
                    target: root
                    property: "scale"
                    value: 0.95
                    frame: 0
                }
                
                Keyframe {
                    easing.type: Easing.OutCubic
                    target: root
                    property: "scale"
                    value: 1.0
                    frame: 100
                }
                
                Keyframe {
                    target: effectsLayer
                    property: "opacity"
                    value: 1.3
                    frame: 0
                }
                
                Keyframe {
                    target: effectsLayer
                    property: "opacity"
                    value: 1.0
                    frame: 100
                }
            }
        ]
    }
    
    // Mouse interactions
    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: enabled
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        
        onEntered: {
            if (enabled) {
                hoverInAnimation.start()
            }
        }
        
        onExited: {
            if (enabled) {
                hoverOutAnimation.start()
            }
        }
        
        onPressed: {
            if (enabled) {
                pressAnimation.start()
            }
        }
        
        onReleased: {
            if (enabled) {
                releaseAnimation.start()
            }
        }
        
        onClicked: {
            if (enabled) {
                root.clicked()
            }
        }
        
        onRightClicked: {
            if (enabled) {
                root.rightClicked()
            }
        }
    }
    
    // Ripple effect (Qt 6.11)
    Rectangle {
        id: ripple
        width: 0
        height: 0
        radius: width / 2
        color: highlighted ? accent : "rgba(255,255,255,0.3)"
        anchors.centerIn: parent
        visible: false
        
        SequentialAnimation {
            id: rippleAnimation
            
            PropertyAnimation {
                target: ripple
                property: "width"
                from: 0
                to: Math.max(root.width, root.height) * 2
                duration: 400
                easing.type: Easing.OutCubic
            }
            
            PropertyAnimation {
                target: ripple
                property: "height"
                from: 0
                to: Math.max(root.width, root.height) * 2
                duration: 400
                easing.type: Easing.OutCubic
            }
            
            PropertyAnimation {
                target: ripple
                property: "opacity"
                from: 0.5
                to: 0
                duration: 400
                easing.type: Easing.OutCubic
            }
            
            ScriptAction {
                script: {
                    ripple.visible = false
                    ripple.width = 0
                    ripple.height = 0
                }
            }
        }
    }
    
    // Property change animations
    Behavior on scale {
        NumberAnimation {
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    Behavior on opacity {
        NumberAnimation {
            duration: theme.styleKit.durationNormal
            easing.type: Easing.OutCubic
        }
    }
    
    Behavior on border.color {
        ColorAnimation {
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    Behavior on accent {
        ColorAnimation {
            duration: theme.styleKit.durationNormal
            easing.type: Easing.OutCubic
        }
    }
    
    // Signals
    signal clicked()
    signal rightClicked()
    signal doubleClicked()
    
    // Public methods
    function setThemeVariant(variant) {
        themeVariant = variant
        canvasLayer.requestPaint()
    }
    
    function enableCanvas(enabled) {
        canvasEnabled = enabled
    }
    
    function enableEffects(enabled) {
        effectsEnabled = enabled
    }
    
    function enableTimeline(enabled) {
        timelineEnabled = enabled
    }
    
    function pulse() {
        pulseAnimation.start()
    }
    
    function showRipple(x, y) {
        ripple.x = x
        ripple.y = y
        ripple.visible = true
        rippleAnimation.start()
    }
    
    // Pulse animation
    SequentialAnimation {
        id: pulseAnimation
        
        PropertyAnimation {
            target: root
            property: "scale"
            to: 1.1
            duration: 200
            easing.type: Easing.OutCubic
        }
        
        PropertyAnimation {
            target: root
            property: "scale"
            to: 1.0
            duration: 200
            easing.type: Easing.InCubic
        }
    }
    
    // Connect mouse area to ripple
    Connections {
        target: mouseArea
        function onClicked(mouse) {
            if (enabled) {
                showRipple(mouse.x, mouse.y)
            }
        }
    }
}
