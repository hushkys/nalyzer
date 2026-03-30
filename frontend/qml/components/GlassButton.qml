import QtQuick 2.15
import QtGraphicalEffects 1.15
import "../styles" as Styles

Rectangle {
    id: root
    
    // Public properties
    property alias text: buttonText.text
    property alias icon: iconText.text
    property bool highlighted: false
    property color accent: theme.primary
    property bool flat: false
    property bool enabled: true
    
    // Default dimensions
    implicitWidth: 120
    implicitHeight: 48
    
    // Glassmorphism appearance
    color: flat ? "transparent" : (highlighted ? Qt.rgba(1, 1, 1, 0.2) : Qt.rgba(1, 1, 1, 0.1))
    radius: theme.radiusSmall
    border.color: highlighted ? accent : theme.border
    border.width: flat ? 0 : 1
    
    // Layer for blur effect
    layer.enabled: !flat
    layer.effect: GaussianBlur {
        radius: 15.0
        samples: 25
        
        fragmentShader: "
            varying vec2 coord;
            uniform sampler2D source;
            uniform float radius;
            void main() {
                vec4 color = vec4(0.0);
                float total = 0.0;
                
                for(float x = -radius; x <= radius; x++) {
                    for(float y = -radius; y <= radius; y++) {
                        vec2 offset = vec2(x, y) / 1000.0;
                        color += texture(source, coord + offset);
                        total += 1.0;
                    }
                }
                
                vec4 blurred = color / total;
                gl_FragColor = blurred * 0.8 + vec4(0.1, 0.1, 0.1, 0.1);
            }
        "
    }
    
    // Background gradient for depth
    Rectangle {
        anchors.fill: parent
        anchors.margins: 1
        radius: parent.radius - 1
        color: "transparent"
        visible: !flat
        
        gradient: Gradient {
            GradientStop { 
                position: 0.0 
                color: highlighted ? Qt.rgba(accent.r, accent.g, accent.b, 0.3) : Qt.rgba(1, 1, 1, 0.2) 
            }
            GradientStop { 
                position: 1.0 
                color: highlighted ? Qt.rgba(accent.r, accent.g, accent.b, 0.1) : Qt.rgba(1, 1, 1, 0.05) 
            }
        }
    }
    
    // Content
    Row {
        anchors.centerIn: parent
        spacing: 8
        
        Text {
            id: iconText
            visible: text !== ""
            color: enabled ? (highlighted ? accent : theme.textPrimary) : theme.textDisabled
            font.pixelSize: theme.fontSizeLarge
            font.family: theme.fontFamily
            anchors.verticalCenter: parent.verticalCenter
        }
        
        Text {
            id: buttonText
            color: enabled ? (highlighted ? accent : theme.textPrimary) : theme.textDisabled
            font.pixelSize: theme.fontSizeMedium
            font.bold: true
            font.family: theme.fontFamily
            anchors.verticalCenter: parent.verticalCenter
        }
    }
    
    // Hover effect
    MouseArea {
        anchors.fill: parent
        hoverEnabled: enabled
        
        onClicked: {
            if (enabled) {
                root.clicked()
            }
        }
        
        onEntered: {
            if (enabled) {
                parent.scale = 1.05
                parent.color = flat ? Qt.rgba(accent.r, accent.g, accent.b, 0.1) : Qt.rgba(1, 1, 1, 0.15)
            }
        }
        
        onExited: {
            if (enabled) {
                parent.scale = 1.0
                parent.color = flat ? "transparent" : (highlighted ? Qt.rgba(1, 1, 1, 0.2) : Qt.rgba(1, 1, 1, 0.1))
            }
        }
        
        onPressed: {
            if (enabled) {
                parent.scale = 0.95
            }
        }
        
        onReleased: {
            if (enabled) {
                parent.scale = 1.0
            }
        }
    }
    
    // Scale animation
    Behavior on scale {
        NumberAnimation {
            duration: theme.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    // Color animation
    Behavior on color {
        ColorAnimation {
            duration: theme.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    // Border color animation
    Behavior on border.color {
        ColorAnimation {
            duration: theme.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    // Click animation
    SequentialAnimation {
        id: clickAnimation
        
        PropertyAnimation {
            target: root
            property: "scale"
            to: 0.95
            duration: 100
            easing.type: Easing.OutCubic
        }
        
        PropertyAnimation {
            target: root
            property: "scale"
            to: 1.0
            duration: 100
            easing.type: Easing.OutCubic
        }
    }
    
    signal clicked()
}
