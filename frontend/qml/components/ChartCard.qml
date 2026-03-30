import QtQuick 2.15

Rectangle {
    property string title: ""
    
    radius: 16
    color: "#1a1a24"
    border.color: "#2a2a3a"
    border.width: 1
    
    Column {
        anchors.fill: parent
        
        Rectangle {
            width: parent.width
            height: 48
            radius: parent.radius
            color: "transparent"
            
            Text {
                text: title
                anchors.left: parent.left
                anchors.leftMargin: 16
                anchors.verticalCenter: parent.verticalCenter
                color: "#ffffff"
                font.pixelSize: 14
                font.bold: true
            }
        }
        
        Rectangle {
            width: parent.width
            height: 1
            color: "#2a2a3a"
        }
        
        Item {
            width: parent.width
            height: parent.height - 49
        }
    }
}
