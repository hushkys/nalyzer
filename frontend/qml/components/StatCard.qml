import QtQuick 2.15

Rectangle {
    property string title: ""
    property var value: 0
    property string icon: ""
    property color color: "#6366f1"
    property real progress: 0
    
    width: 200
    height: 140
    radius: 16
    color: "#1a1a24"
    border.color: "#2a2a3a"
    border.width: 1
    
    Rectangle {
        anchors.fill: parent
        anchors.margins: 1
        radius: parent.radius - 1
        color: "transparent"
        border.color: color + "30"
        border.width: 1
        visible: progress > 0
    }
    
    Column {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12
        
        Row {
            spacing: 10
            
            Rectangle {
                width: 36
                height: 36
                radius: 10
                color: color + "25"
                
                Text {
                    text: icon
                    anchors.centerIn: parent
                    color: color
                    font.pixelSize: 16
                    font.bold: true
                }
            }
            
            Column {
                spacing: 2
                anchors.verticalCenter: parent.verticalCenter
                
                Text {
                    text: title
                    color: "#9ca3af"
                    font.pixelSize: 11
                }
                Text {
                    text: value
                    color: "#ffffff"
                    font.pixelSize: 22
                    font.bold: true
                }
            }
        }
        
        Rectangle {
            width: parent.width
            height: 4
            radius: 2
            color: "#2a2a3a"
            
            Rectangle {
                width: parent.width * Math.min(progress, 1)
                height: parent.height
                radius: parent.radius
                color: color
            }
        }
    }
}
