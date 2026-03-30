import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var connList: []
    property string filterText: ""
    property int selectedRow: -1

    property var filteredConns: {
        var f = filterText.toLowerCase()
        if (!f) return connList
        return connList.filter(function(c) {
            return (c.src && c.src.toLowerCase().indexOf(f) >= 0) ||
                   (c.dest && c.dest.toLowerCase().indexOf(f) >= 0) ||
                   (c.remoteAddress && c.remoteAddress.toLowerCase().indexOf(f) >= 0) ||
                   (c.protocol && c.protocol.toLowerCase().indexOf(f) >= 0) ||
                   (c.processName && c.processName.toLowerCase().indexOf(f) >= 0)
        })
    }

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/network")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    connList = Array.isArray(d) ? d : (d.connections || [])
                } catch(e) {}
            }
        }
        xhr.send()
    }

    function blockSelected() {
        if (selectedRow < 0 || selectedRow >= filteredConns.length) return
        var ip = filteredConns[selectedRow].remoteAddress || filteredConns[selectedRow].dest
        if (!ip) return
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/firewall/block_ip")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ ip: ip, label: "Blocked from Network view" }))
    }

    Timer { interval: 3000; running: true; repeat: true; onTriggered: refresh() }
    Component.onCompleted: refresh()

    // Stats row
    Row {
        id: statsRow
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 70
        spacing: 12

        Repeater {
            model: [
                { label: "Total",    value: connList.length,                                                    color: "#7c3aed" },
                { label: "TCP",      value: connList.filter(function(c){return c.protocol==="TCP"}).length,     color: "#06b6d4" },
                { label: "UDP",      value: connList.filter(function(c){return c.protocol==="UDP"}).length,     color: "#10b981" },
                { label: "Filtered", value: filteredConns.length,                                               color: "#f59e0b" }
            ]
            delegate: Rectangle {
                width: (statsRow.width - 36) / 4; height: 70; radius: 14
                color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                Rectangle {
                    width: 36; height: 2; radius: 1
                    anchors.top: parent.top; anchors.left: parent.left; anchors.leftMargin: 14
                    gradient: Gradient { orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: modelData.color }
                        GradientStop { position: 1; color: "transparent" }
                    }
                }
                Column {
                    anchors.left: parent.left; anchors.leftMargin: 14; anchors.verticalCenter: parent.verticalCenter; spacing: 2
                    Text { text: modelData.value; color: "#f1f5f9"; font.pixelSize: 22; font.bold: true; font.family: "Ubuntu" }
                    Text { text: modelData.label; color: "#64748b"; font.pixelSize: 10; font.family: "Ubuntu" }
                }
            }
        }
    }

    // Toolbar
    Row {
        id: toolbar
        anchors.top: statsRow.bottom
        anchors.topMargin: 12
        anchors.left: parent.left
        anchors.right: parent.right
        height: 40
        spacing: 10

        Rectangle {
            width: 280; height: 36; radius: 18
            anchors.verticalCenter: parent.verticalCenter
            color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
            Row {
                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14; spacing: 8
                Text { anchors.verticalCenter: parent.verticalCenter; text: "/"; color: "#64748b"; font.pixelSize: 13 }
                TextInput {
                    width: parent.width - 30; anchors.verticalCenter: parent.verticalCenter
                    color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"
                    placeholderText: "Filter by IP, protocol, process..."; placeholderTextColor: "#64748b"
                    onTextChanged: filterText = text
                }
            }
        }

        Rectangle {
            height: 36; width: 90; radius: 18
            anchors.verticalCenter: parent.verticalCenter
            color: rfHov.containsMouse ? "#7c3aed30" : "#7c3aed18"
            border.color: "#7c3aed60"; border.width: 1
            Text { anchors.centerIn: parent; text: "Refresh"; color: "#7c3aed"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: rfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: refresh() }
        }

        Rectangle {
            height: 36; width: 110; radius: 18
            anchors.verticalCenter: parent.verticalCenter
            opacity: selectedRow >= 0 ? 1 : 0.4
            color: blHov.containsMouse ? "#ef444430" : "#ef444418"
            border.color: "#ef444460"; border.width: 1
            Text { anchors.centerIn: parent; text: "Block IP"; color: "#ef4444"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: blHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: blockSelected() }
        }
    }

    // Table
    Rectangle {
        anchors.top: toolbar.bottom
        anchors.topMargin: 12
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

        Rectangle {
            id: tblHeader
            anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
            height: 38; color: "#ffffff08"; radius: 16
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14" }
            Row {
                anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                Repeater {
                    model: ["Proto", "Source", "Destination", "Process", "State", "Size"]
                    delegate: Item {
                        width: index === 1 || index === 2 ? 170 : (index === 3 ? 140 : (index === 4 ? 100 : 70))
                        height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu"; font.letterSpacing: 0.5 }
                    }
                }
            }
        }

        ListView {
            anchors.top: tblHeader.bottom; anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
            clip: true; model: filteredConns
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
            }
            delegate: Rectangle {
                width: ListView.view.width; height: 36
                color: selectedRow === index ? "#7c3aed20" : (rHov.containsMouse ? "#ffffff08" : "transparent")
                border.color: selectedRow === index ? "#7c3aed40" : "transparent"; border.width: 1
                Behavior on color { ColorAnimation { duration: 80 } }

                property string proto: modelData.protocol || ""
                property string src: modelData.src || modelData.localAddress || ""
                property string dst: modelData.dest || modelData.remoteAddress || ""
                property string proc: modelData.processName || ""
                property string state: modelData.state || ""
                property int sz: modelData.length || 0

                Row {
                    anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                    Item { width: 70; height: parent.height
                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: protoTxt.width + 10; height: 18; radius: 4
                            color: proto === "TCP" ? "#06b6d425" : "#10b98125"
                            border.color: proto === "TCP" ? "#06b6d460" : "#10b98160"; border.width: 1
                            Text { id: protoTxt; anchors.centerIn: parent; text: proto; color: proto === "TCP" ? "#06b6d4" : "#10b981"; font.pixelSize: 10; font.bold: true; font.family: "Ubuntu" }
                        }
                    }
                    Item { width: 170; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: src; color: "#f1f5f9"; font.pixelSize: 11; font.family: "Consolas"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: 170; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: dst; color: "#64748b"; font.pixelSize: 11; font.family: "Consolas"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: 140; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: proc; color: "#f1f5f9"; font.pixelSize: 11; font.family: "Ubuntu"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: 100; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: state; color: state === "ESTABLISHED" ? "#10b981" : "#64748b"; font.pixelSize: 10; font.family: "Ubuntu" }
                    }
                    Item { width: 70; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: sz > 0 ? sz + " B" : "—"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                }
                MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true; onClicked: selectedRow = (selectedRow === index ? -1 : index) }
            }
        }
    }
}
