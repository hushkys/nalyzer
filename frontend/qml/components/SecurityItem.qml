import QtQuick 2.15

Rectangle {
    property string name: ""
    property bool status: false
    property color color: "#22c55e"
    
    Row {
        anchors.fill: parent
        anchors.leftMargin: 16
        spacing: 12
        
        Rectangle {
            width: 32
            height: 32
            radius: 8
            color: status ? color + "25" : "#3f3f46"
            
            Rectangle {
                anchors.centerIn: parent
                width: 10
                height: 10
                radius: 5
                color: status ? color : "#6b7280"
            }
        }
        
        Column {
            spacing: 2
            anchors.verticalCenter: parent.verticalCenter
            
            Text {
                text: name
                color: "#ffffff"
                font.pixelSize: 13
                font.weight: Font.Medium
            }
            Text {
                text: status ? "Active" : "Inactive"
                color: status ? color : "#6b7280"
                font.pixelSize: 11
            }
        }
    }
}
