import QtQuick 2.15
import QtGraphicalEffects 1.15
import "../styles" as Styles

Rectangle {
    id: root
    
    // Public properties
    property real value: 0.0  // 0.0 to 1.0
    property color color: theme.primary
    property color backgroundColor: theme.border
    property real height: 6
    
    // Default dimensions
    implicitWidth: 200
    implicitHeight: height
    height: height
    
    // Background
    Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: backgroundColor
        opacity: 0.3
    }
    
    // Progress fill with gradient
    Rectangle {
        id: progressFill
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        width: parent.width * Math.max(0, Math.min(1, value))
        radius: height / 2
        clip: true
        
        gradient: Gradient {
            GradientStop { position: 0.0; color: Qt.lighter(root.color, 1.2) }
            GradientStop { position: 1.0; color: root.color }
        }
        
        // Animated glow effect
        Rectangle {
            anchors.fill: parent
            radius: parent.radius
            color: "transparent"
            
            Rectangle {
                width: parent.width
                height: parent.height
                radius: parent.radius
                gradient: Gradient {
                    GradientStop { position: 0.0; color: Qt.rgba(color.r, color.g, color.b, 0.3) }
                    GradientStop { position: 0.5; color: Qt.rgba(color.r, color.g, color.b, 0.6) }
                    GradientStop { position: 1.0; color: Qt.rgba(color.r, color.g, color.b, 0.3) }
                }
                
                // Animated position
                SequentialAnimation {
                    running: true
                    loops: Animation.Infinite
                    
                    PropertyAnimation {
                        target: glowEffect
                        property: "opacity"
                        to: 1.0
                        duration: 1000
                    }
                    
                    PropertyAnimation {
                        target: glowEffect
                        property: "opacity"
                        to: 0.3
                        duration: 1000
                    }
                }
            }
        }
    }
    
    // Glow effect
    Glow {
        id: glowEffect
        anchors.fill: progressFill
        radius: 8
        samples: 17
        color: root.color
        source: progressFill
        opacity: 0.6
    }
    
    // Smooth value animation
    Behavior on value {
        NumberAnimation {
            duration: theme.durationNormal
            easing.type: Easing.OutCubic
        }
    }
    
    // Color animation
    Behavior on color {
        ColorAnimation {
            duration: theme.durationNormal
            easing.type: Easing.OutCubic
        }
    }
}
