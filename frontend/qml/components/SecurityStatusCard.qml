import QtQuick 2.15

Rectangle {
    property bool firewallActive: true
    property bool avActive: true
    property bool siemActive: true
    property bool xdrActive: true
    
    radius: 16
    color: "#1a1a24"
    border.color: "#2a2a3a"
    border.width: 1
    
    Column {
        anchors.fill: parent
        spacing: 0
        
        Rectangle {
            width: parent.width
            height: 48
            color: "transparent"
            
            Text {
                text: "Security Status"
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
        
        Column {
            anchors.fill: parent
            anchors.topMargin: 16
            spacing: 12
            
            SecurityItem {
                name: "Firewall"
                status: firewallActive
                color: "#6366f1"
            }
            
            SecurityItem {
                name: "Antivirus"
                status: avActive
                color: "#22c55e"
            }
            
            SecurityItem {
                name: "SIEM"
                status: siemActive
                color: "#f59e0b"
            }
            
            SecurityItem {
                name: "XDR"
                status: xdrActive
                color: "#06b6d4"
            }
        }
    }
}

