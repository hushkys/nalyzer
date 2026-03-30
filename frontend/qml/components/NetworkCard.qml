import QtQuick 2.15

Rectangle {
    property real networkIn: 0
    property real networkOut: 0
    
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
                text: "Network Activity"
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
            anchors.margins: 16
            spacing: 16
            
            NetworkStatBar {
                label: "Download"
                value: formatBytes(networkIn)
                progress: Math.min(networkIn / 100000000, 1)
                color: "#22c55e"
            }
            
            NetworkStatBar {
                label: "Upload"
                value: formatBytes(networkOut)
                progress: Math.min(networkOut / 50000000, 1)
                color: "#6366f1"
            }
        }
    }
    
    function formatBytes(bytes) {
        if (bytes <= 0) return "0 B"
        var units = ["B", "KB", "MB", "GB", "TB"]
        var i = 0
        while (bytes >= 1024 && i < units.length - 1) {
            bytes /= 1024
            i++
        }
        return bytes.toFixed(1) + " " + units[i]
    }
}

