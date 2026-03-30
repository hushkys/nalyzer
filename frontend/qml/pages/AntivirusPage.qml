import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var scanHistory: []
    property bool rtpEnabled: false
    property bool scanning: false
    property real scanProgress: 0
    property string scanMode: "quick"
    property int threats: 0
    property int scanned: 0

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/av/history")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    scanHistory = Array.isArray(d) ? d : (d.history || [])
                    threats = scanHistory.filter(function(s){ return s.isMalicious }).length
                    scanned = scanHistory.length
                } catch(e) {}
            }
        }
        xhr.send()
    }

    function toggleRTP(enable) {
        rtpEnabled = enable
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/av/monitor")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ enable: enable }))
    }

    function startScan() {
        scanning = true; scanProgress = 0
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/av/scan")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ mode: scanMode }))
        scanTimer.start()
    }

    Timer { id: scanTimer; interval: 200; repeat: true
        onTriggered: {
            scanProgress = Math.min(scanProgress + 0.02, 1)
            if (scanProgress >= 1) { stop(); scanning = false; refresh() }
        }
    }

    Component.onCompleted: refresh()

    // Status cards
    Row {
        id: statusRow
        anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
        height: 80; spacing: 12

        Rectangle {
            width: (statusRow.width - 24) / 3; height: 80; radius: 16
            color: rtpEnabled ? "#10b98118" : "#ef444418"
            border.color: rtpEnabled ? "#10b98140" : "#ef444440"; border.width: 1
            Row {
                anchors.left: parent.left; anchors.leftMargin: 16; anchors.verticalCenter: parent.verticalCenter; spacing: 14
                Rectangle {
                    width: 44; height: 44; radius: 12
                    color: rtpEnabled ? "#10b98130" : "#ef444430"
                    Text { anchors.centerIn: parent; text: "R"; color: rtpEnabled ? "#10b981" : "#ef4444"; font.pixelSize: 18; font.bold: true; font.family: "Ubuntu" }
                }
                Column {
                    anchors.verticalCenter: parent.verticalCenter; spacing: 3
                    Text { text: "Real-Time Protection"; color: "#f1f5f9"; font.pixelSize: 13; font.bold: true; font.family: "Ubuntu" }
                    Text { text: rtpEnabled ? "Active" : "Disabled"; color: rtpEnabled ? "#10b981" : "#ef4444"; font.pixelSize: 11; font.family: "Ubuntu" }
                }
            }
            Rectangle {
                anchors.right: parent.right; anchors.rightMargin: 16; anchors.verticalCenter: parent.verticalCenter
                width: 48; height: 26; radius: 13
                color: rtpEnabled ? "#10b981" : "#2d2d44"
                Behavior on color { ColorAnimation { duration: 200 } }
                Rectangle {
                    width: 20; height: 20; radius: 10; color: "white"; anchors.verticalCenter: parent.verticalCenter
                    x: rtpEnabled ? parent.width - width - 3 : 3
                    Behavior on x { NumberAnimation { duration: 200 } }
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: toggleRTP(!rtpEnabled) }
            }
        }

        Rectangle {
            width: (statusRow.width - 24) / 3; height: 80; radius: 16
            color: threats > 0 ? "#ef444418" : "#ffffff0d"
            border.color: threats > 0 ? "#ef444440" : "#ffffff14"; border.width: 1
            Column {
                anchors.left: parent.left; anchors.leftMargin: 16; anchors.verticalCenter: parent.verticalCenter; spacing: 3
                Text { text: threats; color: threats > 0 ? "#ef4444" : "#f1f5f9"; font.pixelSize: 28; font.bold: true; font.family: "Ubuntu" }
                Text { text: "Threats Found"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
            }
        }

        Rectangle {
            width: (statusRow.width - 24) / 3; height: 80; radius: 16
            color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
            Column {
                anchors.left: parent.left; anchors.leftMargin: 16; anchors.verticalCenter: parent.verticalCenter; spacing: 3
                Text { text: scanned; color: "#f1f5f9"; font.pixelSize: 28; font.bold: true; font.family: "Ubuntu" }
                Text { text: "Items Scanned"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
            }
        }
    }

    // Scan controls
    Rectangle {
        id: scanRow
        anchors.top: statusRow.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right
        height: 70; radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1

        Row {
            anchors.left: parent.left; anchors.leftMargin: 16; anchors.verticalCenter: parent.verticalCenter; spacing: 12
            Text { anchors.verticalCenter: parent.verticalCenter; text: "Scan Mode:"; color: "#64748b"; font.pixelSize: 12; font.family: "Ubuntu" }
            Repeater {
                model: ["quick", "full", "custom"]
                delegate: Rectangle {
                    height: 32; width: mTxt.width + 20; radius: 16; anchors.verticalCenter: parent.verticalCenter
                    color: scanMode === modelData ? "#7c3aed30" : (mHov.containsMouse ? "#ffffff0d" : "transparent")
                    border.color: scanMode === modelData ? "#7c3aed60" : "#ffffff14"; border.width: 1
                    Text { id: mTxt; anchors.centerIn: parent; text: modelData.charAt(0).toUpperCase() + modelData.slice(1); color: scanMode === modelData ? "#a78bfa" : "#64748b"; font.pixelSize: 12; font.family: "Ubuntu" }
                    MouseArea { id: mHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: scanMode = modelData }
                }
            }
            Rectangle {
                height: 36; width: 120; radius: 18; anchors.verticalCenter: parent.verticalCenter
                enabled: !scanning; opacity: scanning ? 0.6 : 1
                gradient: Gradient { orientation: Gradient.Horizontal
                    GradientStop { position: 0; color: "#7c3aed" }
                    GradientStop { position: 1; color: "#06b6d4" }
                }
                Text { anchors.centerIn: parent; text: scanning ? "Scanning..." : "Start Scan"; color: "white"; font.pixelSize: 13; font.bold: true; font.family: "Ubuntu" }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: if (!scanning) startScan() }
            }
        }

        Rectangle {
            visible: scanning
            anchors.bottom: parent.bottom; anchors.left: parent.left; anchors.right: parent.right
            anchors.margins: 16; anchors.bottomMargin: 10
            height: 4; radius: 2; color: "#1e1e30"
            Rectangle {
                width: parent.width * scanProgress; height: parent.height; radius: parent.radius
                gradient: Gradient { orientation: Gradient.Horizontal
                    GradientStop { position: 0; color: "#7c3aed" }
                    GradientStop { position: 1; color: "#06b6d4" }
                }
                Behavior on width { NumberAnimation { duration: 150 } }
            }
        }
    }

    // History table
    Rectangle {
        anchors.top: scanRow.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
        radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

        Rectangle {
            id: avHdr
            anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
            height: 38; color: "#ffffff08"; radius: 16
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14" }
            Row {
                anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                Repeater {
                    model: ["Status", "Threat Name", "File Path", "Action"]
                    delegate: Item {
                        width: index === 0 ? 80 : (index === 1 ? 180 : (index === 3 ? 100 : parent.width - 80 - 180 - 100 - 32))
                        height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu"; font.letterSpacing: 0.5 }
                    }
                }
            }
        }

        ListView {
            anchors.top: avHdr.bottom; anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
            clip: true; model: scanHistory
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
            }
            delegate: Rectangle {
                width: ListView.view.width; height: 40
                color: modelData.isMalicious ? "#ef444410" : (rHov.containsMouse ? "#ffffff08" : "transparent")
                border.color: modelData.isMalicious ? "#ef444420" : "transparent"; border.width: 1
                Row {
                    anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                    Item { width: 80; height: parent.height
                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: stTxt.width + 10; height: 18; radius: 4
                            color: modelData.isMalicious ? "#ef444425" : "#10b98125"
                            border.color: modelData.isMalicious ? "#ef444460" : "#10b98160"; border.width: 1
                            Text { id: stTxt; anchors.centerIn: parent; text: modelData.isMalicious ? "THREAT" : "CLEAN"; color: modelData.isMalicious ? "#ef4444" : "#10b981"; font.pixelSize: 9; font.bold: true; font.family: "Ubuntu" }
                        }
                    }
                    Item { width: 180; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.threatName || "—"; color: modelData.isMalicious ? "#ef4444" : "#64748b"; font.pixelSize: 12; font.family: "Ubuntu"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: parent.width - 80 - 180 - 100 - 32; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.filePath || ""; color: "#64748b"; font.pixelSize: 11; font.family: "Consolas"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: 100; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.action || "Detected"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                }
                MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true }
            }
        }
    }
}
