import QtQuick 2.15
import QtQuick.Effects
import Qt.labs.stylekit 1.1
import QtCanvasPainter 1.11
import "../styles" as Styles

Rectangle {
    id: root
    
    // Public properties
    property alias text: contentText.text
    property alias icon: iconText.text
    property alias title: titleText.text
    property bool highlighted: false
    property color accentColor: theme.styleKit.accent
    property real blurAmount: 20.0
    property real opacity: highlighted ? theme.styleKit.glassActiveOpacity : theme.styleKit.glassOpacity
    property int borderRadius: theme.styleKit.radiusMedium
    property string themeVariant: "glass"
    property bool canvasEnabled: true
    property bool effectsEnabled: true
    
    // Default dimensions
    implicitWidth: 200
    implicitHeight: 100
    
    // Modern glassmorphism appearance
    color: "transparent"
    radius: borderRadius
    border.color: highlighted ? theme.styleKit.borderActive : theme.styleKit.border
    border.width: 1
    
    // Qt 6.11 Canvas Painter layer
    Canvas {
        id: canvasLayer
        anchors.fill: parent
        anchors.margins: 1
        radius: parent.radius - 1
        visible: canvasEnabled
        
        onPaint: {
            var ctx = getContext("2d")
            
            // Clear canvas
            ctx.clearRect(0, 0, width, height)
            
            // Set canvas properties
            ctx.antialias = theme.styleKit.canvasAntialiasing
            ctx.globalAlpha = root.opacity
            
            // Create glassmorphism gradient
            var gradient = ctx.createLinearGradient(0, 0, width, height)
            var colors = theme.getCanvasGradient(themeVariant)
            
            for (var i = 0; i < colors.length; i++) {
                gradient.addColorStop(i / (colors.length - 1), colors[i])
            }
            
            // Fill with gradient
            ctx.fillStyle = gradient
            ctx.beginPath()
            ctx.roundRect(0, 0, width, height, borderRadius)
            ctx.fill()
            
            // Add glassmorphism pattern
            if (theme.styleKit.canvasShadows) {
                ctx.shadowColor = theme.styleKit.shadow
                ctx.shadowBlur = 10
                ctx.shadowOffsetX = 0
                ctx.shadowOffsetY = 4
                
                // Inner glow effect
                ctx.strokeStyle = "rgba(255,255,255,0.1)"
                ctx.lineWidth = 1
                ctx.stroke()
            }
            
            // Add color effects
            if (theme.styleKit.canvasColorEffects) {
                ctx.globalCompositeOperation = "overlay"
                ctx.fillStyle = "rgba(255,255,255,0.05)"
                ctx.fillRect(0, 0, width, height)
            }
        }
        
        // Repaint on property changes
        onOpacityChanged: requestPaint()
        onHighlightedChanged: requestPaint()
        onAccentColorChanged: requestPaint()
    }
    
    // Qt 6.11 Effects layer
    MultiEffect {
        id: effectsLayer
        anchors.fill: parent
        visible: effectsEnabled
        
        // Glassmorphism blur
        Blur {
            id: blurEffect
            radius: blurAmount
            samples: 25
            visible: true
        }
        
        // Color overlay for accent
        ColorOverlay {
            id: colorOverlay
            color: highlighted ? accentColor : "transparent"
            opacity: 0.1
            visible: highlighted
        }
        
        // Glow effect
        Glow {
            id: glowEffect
            radius: 15
            samples: 25
            color: highlighted ? accentColor : "transparent"
            spread: 0.2
            visible: highlighted
        }
        
        // Inner shadow for depth
        InnerShadow {
            id: innerShadow
            radius: 10
            samples: 17
            color: theme.styleKit.shadow
            spread: 0.1
            visible: true
        }
    }
    
    // Content layer
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 8
        
        // Title
        Text {
            id: titleText
            visible: text !== ""
            color: theme.styleKit.textPrimary
            font.pixelSize: theme.styleKit.fontSizeLarge
            font.bold: true
            font.family: theme.styleKit.fontFamily
            Layout.fillWidth: true
            
            // Qt 6.11 text effects
            layer.enabled: true
            layer.effect: DropShadow {
                color: theme.styleKit.shadow
                radius: 2
                samples: 5
                horizontalOffset: 0
                verticalOffset: 1
            }
        }
        
        // Icon and text row
        Row {
            visible: icon !== ""
            spacing: 8
            Layout.alignment: Qt.AlignTop
            
            Text {
                id: iconText
                color: highlighted ? accentColor : theme.styleKit.textSecondary
                font.pixelSize: theme.styleKit.fontSizeXXLarge
                font.family: theme.styleKit.fontFamily
                
                // Icon animation
                SequentialAnimation {
                    running: highlighted
                    loops: Animation.Infinite
                    
                    ScaleAnimator {
                        target: iconText
                        from: 1.0
                        to: 1.1
                        duration: theme.styleKit.durationFast
                        easing.type: Easing.OutCubic
                    }
                    
                    ScaleAnimator {
                        target: iconText
                        from: 1.1
                        to: 1.0
                        duration: theme.styleKit.durationFast
                        easing.type: Easing.InCubic
                    }
                }
            }
            
            Text {
                id: contentText
                color: theme.styleKit.textPrimary
                font.pixelSize: theme.styleKit.fontSizeMedium
                font.family: theme.styleKit.fontFamily
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
            }
        }
        
        // Text only
        Text {
            id: contentText
            visible: icon === ""
            color: theme.styleKit.textPrimary
            font.pixelSize: theme.styleKit.fontSizeMedium
            font.family: theme.styleKit.fontFamily
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
        
        // Custom content area
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }
    
    // Qt 6.11 hover effect
    MouseArea {
        id: hoverArea
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        
        onEntered: {
            hoverAnimation.start()
        }
        
        onExited: {
            resetAnimation.start()
        }
        
        onPressed: {
            pressAnimation.start()
        }
        
        onReleased: {
            releaseAnimation.start()
        }
        
        onClicked: {
            root.clicked()
        }
        
        onRightClicked: {
            root.rightClicked()
        }
    }
    
    // Qt 6.11 animations
    ParallelAnimation {
        id: hoverAnimation
        
        ScaleAnimator {
            target: root
            from: 1.0
            to: 1.02
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
        
        ColorAnimation {
            target: root
            property: "border.color"
            to: theme.styleKit.borderActive
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    ParallelAnimation {
        id: resetAnimation
        
        ScaleAnimator {
            target: root
            from: 1.02
            to: 1.0
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
        
        ColorAnimation {
            target: root
            property: "border.color"
            to: highlighted ? theme.styleKit.borderActive : theme.styleKit.border
            duration: theme.styleKit.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    SequentialAnimation {
        id: pressAnimation
        
        ScaleAnimator {
            target: root
            from: 1.0
            to: 0.95
            duration: 100
            easing.type: Easing.OutCubic
        }
    }
    
    SequentialAnimation {
        id: releaseAnimation
        
        ScaleAnimator {
            target: root
            from: 0.95
            to: 1.0
            duration: 100
            easing.type: Easing.OutCubic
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
    
    Behavior on accentColor {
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
    
    function pulse() {
        pulseAnimation.start()
    }
    
    // Pulse animation
    SequentialAnimation {
        id: pulseAnimation
        
        PropertyAnimation {
            target: root
            property: "scale"
            to: 1.05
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
}
