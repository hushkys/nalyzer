import QtQuick 2.15

Rectangle {
    property real value: 0
    property color color: "#6366f1"
    property int size: 100
    property string label: ""
    
    width: size
    height: size
    
    Rectangle {
        anchors.centerIn: parent
        width: size - 8
        height: size - 8
        radius: (size - 8) / 2
        color: "#1a1a24"
        
        Rectangle {
            anchors.centerIn: parent
            width: size - 20
            height: size - 20
            radius: (size - 20) / 2
            color: "#0f0f14"
        }
    }
    
    Rectangle {
        anchors.centerIn: parent
        width: size - 8
        height: size - 8
        radius: (size - 8) / 2
        color: "transparent"
        border.color: "#2a2a3a"
        border.width: 4
    }
    
    Rectangle {
        anchors.centerIn: parent
        width: size - 8
        height: size - 8
        radius: (size - 8) / 2
        color: "transparent"
        border.color: color
        border.width: 4
        rotation: -90
        visible: value > 0
        
        Rectangle {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            width: (size - 8) / 2
            height: 4
            color: color
            rotation: 0
            transformOrigin: Item.Left
            property real angle: value * 360
            rotation: parent.value * 360 - 90
        }
    }
    
    Text {
        text: label
        anchors.centerIn: parent
        anchors.verticalCenterOffset: -2
        color: "#9ca3af"
        font.pixelSize: 12
    }
}
