import QtQuick 2.15
import QtGraphicalEffects 1.15
import "../styles" as Styles

Rectangle {
    id: root
    
    // Public properties
    property alias text: contentText.text
    property alias icon: iconText.text
    property alias title: titleText.text
    property bool highlighted: false
    property color accentColor: theme.primary
    property real blurAmount: 20.0
    property real opacity: highlighted ? theme.glassActiveOpacity : theme.glassOpacity
    property int borderRadius: theme.radiusMedium
    
    // Default dimensions
    implicitWidth: 200
    implicitHeight: 100
    
    // Glassmorphism appearance
    color: "transparent"
    radius: borderRadius
    border.color: highlighted ? theme.borderActive : theme.border
    border.width: 1
    
    // Layer for blur effect
    layer.enabled: true
    layer.effect: GaussianBlur {
        radius: blurAmount
        samples: 25
        
        // Custom fragment shader for glassmorphism
        property color overlayColor: Qt.rgba(1, 1, 1, root.opacity)
        
        fragmentShader: "
            varying vec2 coord;
            uniform sampler2D source;
            uniform float radius;
            uniform vec4 overlayColor;
            void main() {
                vec4 color = vec4(0.0);
                float total = 0.0;
                float samples = float(radius * 2.0 + 1.0);
                
                for(float x = -radius; x <= radius; x++) {
                    for(float y = -radius; y <= radius; y++) {
                        vec2 offset = vec2(x, y) / 1000.0;
                        color += texture(source, coord + offset);
                        total += 1.0;
                    }
                }
                
                vec4 blurred = color / total;
                gl_FragColor = blurred * 0.7 + overlayColor;
            }
        "
    }
    
    // Background gradient for depth
    Rectangle {
        anchors.fill: parent
        anchors.margins: 1
        radius: parent.radius - 1
        color: "transparent"
        
        gradient: Gradient {
            GradientStop { 
                position: 0.0 
                color: Qt.rgba(1, 1, 1, root.opacity * 0.3) 
            }
            GradientStop { 
                position: 1.0 
                color: Qt.rgba(1, 1, 1, root.opacity * 0.1) 
            }
        }
    }
    
    // Content
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 8
        
        // Title
        Text {
            id: titleText
            visible: text !== ""
            color: theme.textPrimary
            font.pixelSize: theme.fontSizeLarge
            font.bold: true
            font.family: theme.fontFamily
            Layout.fillWidth: true
        }
        
        // Icon and text row
        Row {
            visible: icon !== ""
            spacing: 8
            Layout.alignment: Qt.AlignTop
            
            Text {
                id: iconText
                color: highlighted ? accentColor : theme.textSecondary
                font.pixelSize: theme.fontSizeXXLarge
                font.family: theme.fontFamily
            }
            
            Text {
                id: contentText
                color: theme.textPrimary
                font.pixelSize: theme.fontSizeMedium
                font.family: theme.fontFamily
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
            }
        }
        
        // Text only
        Text {
            id: contentText
            visible: icon === ""
            color: theme.textPrimary
            font.pixelSize: theme.fontSizeMedium
            font.family: theme.fontFamily
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
        }
        
        // Custom content
        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true
        }
    }
    
    // Hover effect
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        
        onEntered: {
            parent.scale = 1.02
            parent.opacity = theme.glassHoverOpacity
        }
        
        onExited: {
            parent.scale = 1.0
            parent.opacity = highlighted ? theme.glassActiveOpacity : theme.glassOpacity
        }
    }
    
    // Scale animation
    Behavior on scale {
        NumberAnimation {
            duration: theme.durationFast
            easing.type: Easing.OutCubic
        }
    }
    
    // Opacity animation
    Behavior on opacity {
        NumberAnimation {
            duration: theme.durationNormal
            easing.type: Easing.OutCubic
        }
    }
    
    // Border color animation
    Behavior on border.color {
        ColorAnimation {
            duration: theme.durationNormal
            easing.type: Easing.OutCubic
        }
    }
}
