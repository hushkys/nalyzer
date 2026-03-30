import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var logs: []
    property string filterText: ""
    property string filterLevel: "ALL"

    property var filteredLogs: {
        var arr = logs
        if (filterLevel !== "ALL") arr = arr.filter(function(l){ return l.level === filterLevel })
        var f = filterText.toLowerCase()
        if (f) arr = arr.filter(function(l){ return l.message && l.message.toLowerCase().indexOf(f) >= 0 })
        return arr
    }

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/logs")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    logs = Array.isArray(d) ? d : (d.logs || [])
                } catch(e) {}
            }
        }
        xhr.send()
    }

    function levelColor(l) {
        if (l === "ERROR" || l === "CRITICAL") return "#ef4444"
        if (l === "WARN"  || l === "WARNING")  return "#f59e0b"
        if (l === "INFO")                       return "#06b6d4"
        return "#64748b"
    }

    Timer { interval: 5000; running: true; repeat: true; onTriggered: refresh() }
    Component.onCompleted: refresh()

    // Toolbar
    Row {
        id: toolbar
        anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
        height: 40; spacing: 10

        Rectangle {
            width: 260; height: 36; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
            Row {
                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14; spacing: 8
                Text { anchors.verticalCenter: parent.verticalCenter; text: "/"; color: "#64748b"; font.pixelSize: 13 }
                TextInput {
                    width: parent.width - 30; anchors.verticalCenter: parent.verticalCenter
                    color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"
                    placeholderText: "Filter logs..."; placeholderTextColor: "#64748b"
                    onTextChanged: filterText = text
                }
            }
        }

        Repeater {
            model: ["ALL", "ERROR", "WARN", "INFO", "DEBUG"]
            delegate: Rectangle {
                height: 36; width: lvTxt.width + 20; radius: 18; anchors.verticalCenter: parent.verticalCenter
                color: filterLevel === modelData ? levelColor(modelData) + "25" : (lvHov.containsMouse ? "#ffffff0d" : "transparent")
                border.color: filterLevel === modelData ? levelColor(modelData) + "60" : "#ffffff14"; border.width: 1
                Text { id: lvTxt; anchors.centerIn: parent; text: modelData; color: filterLevel === modelData ? levelColor(modelData) : "#64748b"; font.pixelSize: 11; font.bold: filterLevel === modelData; font.family: "Ubuntu" }
                MouseArea { id: lvHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: filterLevel = modelData }
            }
        }

        Rectangle {
            height: 36; width: 90; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: rfHov.containsMouse ? "#7c3aed30" : "#7c3aed18"; border.color: "#7c3aed60"; border.width: 1
            Text { anchors.centerIn: parent; text: "Refresh"; color: "#7c3aed"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: rfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: refresh() }
        }
    }

    // Log list
    Rectangle {
        anchors.top: toolbar.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
        radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

        ListView {
            anchors.fill: parent; anchors.margins: 8; clip: true; spacing: 2; model: filteredLogs
            verticalLayoutDirection: ListView.BottomToTop
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
            }
            delegate: Rectangle {
                width: ListView.view.width; height: 32; radius: 6
                color: rHov.containsMouse ? "#ffffff08" : "transparent"
                Row {
                    anchors.fill: parent; anchors.leftMargin: 10; anchors.rightMargin: 10; spacing: 10
                    Rectangle {
                        width: 52; height: 18; radius: 4; anchors.verticalCenter: parent.verticalCenter
                        color: levelColor(modelData.level || "INFO") + "20"
                        border.color: levelColor(modelData.level || "INFO") + "50"; border.width: 1
                        Text { anchors.centerIn: parent; text: (modelData.level || "INFO").substring(0,5); color: levelColor(modelData.level || "INFO"); font.pixelSize: 9; font.bold: true; font.family: "Ubuntu" }
                    }
                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.timestamp || ""; color: "#64748b"; font.pixelSize: 10; font.family: "Consolas"; width: 140
                    }
                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.message || ""; color: "#f1f5f9"; font.pixelSize: 12; font.family: "Consolas"
                        width: parent.width - 52 - 140 - 30; elide: Text.ElideRight
                    }
                }
                MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true }
            }
        }
    }
}
