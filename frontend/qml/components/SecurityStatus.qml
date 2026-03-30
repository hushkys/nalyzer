import QtQuick 2.15

Row {
    property string name: ""
    property bool status: true
    property color color: "#22c55e"
    
    spacing: 12
    
    Rectangle {
        width: 40
        height: 40
        radius: 10
        color: status ? color + "25" : "#3f3f46"
        
        Rectangle {
            anchors.centerIn: parent
            width: 12
            height: 12
            radius: 6
            color: status ? color : "#6b7280"
        }
    }
    
    Column {
        spacing: 2
        anchors.verticalCenter: parent.verticalCenter
        
        Text {
            text: name
            color: "#ffffff"
            font.pixelSize: 14
            font.weight: Font.Medium
        }
        Text {
            text: status ? "Active" : "Inactive"
            color: status ? color : "#6b7280"
            font.pixelSize: 11
        }
    }
}
