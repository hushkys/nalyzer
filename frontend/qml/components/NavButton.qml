import QtQuick 2.15

Rectangle {
    property string name: ""
    property string icon: ""
    property bool isActive: false
    signal clicked()
    
    width: 220
    height: 48
    radius: 12
    color: isActive ? "#6366f125" : "transparent"
    border.color: isActive ? "#6366f150" : "transparent"
    border.width: 1
    
    Row {
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
        anchors.leftMargin: 16
        spacing: 14
        
        Rectangle {
            width: 32
            height: 32
            radius: 8
            color: isActive ? "#6366f1" : "#1f1f2e"
            
            Text {
                text: icon
                anchors.centerIn: parent
                color: isActive ? "white" : "#9ca3af"
                font.pixelSize: 14
                font.bold: true
            }
        }
        
        Text {
            text: name
            anchors.verticalCenter: parent.verticalCenter
            color: isActive ? "#ffffff" : "#9ca3af"
            font.pixelSize: 14
            font.weight: isActive ? Font.Medium : Font.Normal
        }
    }
    
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        onEntered: {
            if (!isActive) parent.color = "#ffffff08"
        }
        onExited: {
            if (!isActive) parent.color = "transparent"
        }
        onClicked: clicked()
    }
}
