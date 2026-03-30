import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var rules: []
    property string filterText: ""
    property string blockIpText: ""
    property bool showBlockDialog: false

    property var filteredRules: {
        var f = filterText.toLowerCase()
        if (!f) return rules
        return rules.filter(function(r) {
            return (r.name && r.name.toLowerCase().indexOf(f) >= 0) ||
                   (r.action && r.action.toLowerCase().indexOf(f) >= 0)
        })
    }

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/firewall/rules")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    rules = Array.isArray(d) ? d : (d.rules || [])
                } catch(e) {}
            }
        }
        xhr.send()
    }

    function doBlockIp() {
        if (!blockIpText) return
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/firewall/block_ip")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ ip: blockIpText, label: "Manual block" }))
        blockIpText = ""; showBlockDialog = false; refresh()
    }

    Component.onCompleted: refresh()

    // Stats
    Row {
        id: statsRow
        anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
        height: 70; spacing: 12
        Repeater {
            model: [
                { label: "Total Rules", value: rules.length,                                                    color: "#7c3aed" },
                { label: "Block",       value: rules.filter(function(r){return r.action==="Block"}).length,     color: "#ef4444" },
                { label: "Allow",       value: rules.filter(function(r){return r.action==="Allow"}).length,     color: "#10b981" },
                { label: "Inbound",     value: rules.filter(function(r){return r.direction==="In"}).length,     color: "#06b6d4" }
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
        anchors.top: statsRow.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right
        height: 40; spacing: 10

        Rectangle {
            width: 280; height: 36; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
            Row {
                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14; spacing: 8
                Text { anchors.verticalCenter: parent.verticalCenter; text: "/"; color: "#64748b"; font.pixelSize: 13 }
                TextInput {
                    width: parent.width - 30; anchors.verticalCenter: parent.verticalCenter
                    color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"
                    placeholderText: "Filter rules..."; placeholderTextColor: "#64748b"
                    onTextChanged: filterText = text
                }
            }
        }
        Rectangle {
            height: 36; width: 90; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: rfHov.containsMouse ? "#7c3aed30" : "#7c3aed18"; border.color: "#7c3aed60"; border.width: 1
            Text { anchors.centerIn: parent; text: "Refresh"; color: "#7c3aed"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: rfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: refresh() }
        }
        Rectangle {
            height: 36; width: 110; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: blHov.containsMouse ? "#ef444430" : "#ef444418"; border.color: "#ef444460"; border.width: 1
            Text { anchors.centerIn: parent; text: "Block IP"; color: "#ef4444"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: blHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: showBlockDialog = true }
        }
    }

    // Table
    Rectangle {
        anchors.top: toolbar.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
        radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

        Rectangle {
            id: tblHdr
            anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
            height: 38; color: "#ffffff08"; radius: 16
            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14" }
            Row {
                anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                Repeater {
                    model: ["Name", "Action", "Direction", "Protocol", "Profile"]
                    delegate: Item {
                        width: index === 0 ? (parent.width - 60 - 80 - 80 - 80 - 32) : (index === 1 ? 60 : 80)
                        height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu"; font.letterSpacing: 0.5 }
                    }
                }
            }
        }

        ListView {
            anchors.top: tblHdr.bottom; anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
            clip: true; model: filteredRules
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
            }
            delegate: Rectangle {
                width: ListView.view.width; height: 36
                color: rHov.containsMouse ? "#ffffff08" : "transparent"
                Behavior on color { ColorAnimation { duration: 80 } }
                Row {
                    anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                    Item { width: parent.width - 60 - 80 - 80 - 80 - 32; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.name || ""; color: "#f1f5f9"; font.pixelSize: 12; font.family: "Ubuntu"; elide: Text.ElideRight; width: parent.width - 8 }
                    }
                    Item { width: 60; height: parent.height
                        Rectangle {
                            anchors.verticalCenter: parent.verticalCenter
                            width: actTxt.width + 10; height: 18; radius: 4
                            color: (modelData.action === "Block" || modelData.action === "Deny") ? "#ef444425" : "#10b98125"
                            border.color: (modelData.action === "Block" || modelData.action === "Deny") ? "#ef444460" : "#10b98160"; border.width: 1
                            Text { id: actTxt; anchors.centerIn: parent; text: modelData.action || ""; color: (modelData.action === "Block" || modelData.action === "Deny") ? "#ef4444" : "#10b981"; font.pixelSize: 10; font.bold: true; font.family: "Ubuntu" }
                        }
                    }
                    Item { width: 80; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.direction || ""; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                    Item { width: 80; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.protocol || "Any"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                    Item { width: 80; height: parent.height
                        Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.profile || ""; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                }
                MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true }
            }
        }
    }

    // Block IP dialog
    Rectangle {
        anchors.fill: parent; color: "#000000a0"; visible: showBlockDialog
        MouseArea { anchors.fill: parent; onClicked: showBlockDialog = false }
        Rectangle {
            anchors.centerIn: parent; width: 380; height: 180; radius: 20
            color: "#0e0e1c"; border.color: "#ffffff14"; border.width: 1
            Column {
                anchors.fill: parent; anchors.margins: 24; spacing: 16
                Text { text: "Block IP Address"; color: "#f1f5f9"; font.pixelSize: 16; font.bold: true; font.family: "Ubuntu" }
                Rectangle {
                    width: parent.width; height: 40; radius: 10
                    color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                    TextInput {
                        anchors.fill: parent; anchors.margins: 12
                        color: "#f1f5f9"; font.pixelSize: 13; font.family: "Consolas"
                        placeholderText: "192.168.1.1"; placeholderTextColor: "#64748b"
                        text: blockIpText; onTextChanged: blockIpText = text
                    }
                }
                Row {
                    spacing: 10
                    Rectangle {
                        width: 100; height: 36; radius: 18
                        color: cfHov.containsMouse ? "#ef444430" : "#ef444418"; border.color: "#ef444460"; border.width: 1
                        Text { anchors.centerIn: parent; text: "Block"; color: "#ef4444"; font.pixelSize: 13; font.family: "Ubuntu" }
                        MouseArea { id: cfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: doBlockIp() }
                    }
                    Rectangle {
                        width: 100; height: 36; radius: 18
                        color: cnHov.containsMouse ? "#ffffff0d" : "transparent"; border.color: "#ffffff14"; border.width: 1
                        Text { anchors.centerIn: parent; text: "Cancel"; color: "#64748b"; font.pixelSize: 13; font.family: "Ubuntu" }
                        MouseArea { id: cnHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: showBlockDialog = false }
                    }
                }
            }
        }
    }
}
