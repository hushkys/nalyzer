import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var incidents: []
    property string filterSeverity: "ALL"
    property int selectedRow: -1

    property var filteredIncidents: {
        if (filterSeverity === "ALL") return incidents
        return incidents.filter(function(i) { return i.severity === filterSeverity })
    }

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/incidents")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    incidents = Array.isArray(d) ? d : (d.incidents || [])
                } catch(e) {}
            }
        }
        xhr.send()
    }

    function severityColor(s) {
        if (s === "CRITICAL") return "#ef4444"
        if (s === "HIGH")     return "#f59e0b"
        if (s === "MEDIUM")   return "#eab308"
        return "#06b6d4"
    }

    Timer { interval: 5000; running: true; repeat: true; onTriggered: refresh() }
    Component.onCompleted: refresh()

    // Stats / filter cards
    Row {
        id: statsRow
        anchors.top: parent.top; anchors.left: parent.left; anchors.right: parent.right
        height: 70; spacing: 12
        Repeater {
            model: [
                { label: "Total",    sev: "ALL",      color: "#7c3aed" },
                { label: "Critical", sev: "CRITICAL", color: "#ef4444" },
                { label: "High",     sev: "HIGH",     color: "#f59e0b" },
                { label: "Medium",   sev: "MEDIUM",   color: "#eab308" }
            ]
            delegate: Rectangle {
                width: (statsRow.width - 36) / 4; height: 70; radius: 14
                color: filterSeverity === modelData.sev ? modelData.color + "20" : "#ffffff0d"
                border.color: filterSeverity === modelData.sev ? modelData.color + "60" : "#ffffff14"; border.width: 1
                Behavior on color { ColorAnimation { duration: 150 } }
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
                    Text {
                        text: modelData.sev === "ALL" ? incidents.length : incidents.filter(function(i){ return i.severity === modelData.sev }).length
                        color: "#f1f5f9"; font.pixelSize: 22; font.bold: true; font.family: "Ubuntu"
                    }
                    Text { text: modelData.label; color: "#64748b"; font.pixelSize: 10; font.family: "Ubuntu" }
                }
                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: filterSeverity = modelData.sev }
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
            height: 36; width: 90; radius: 18; anchors.verticalCenter: parent.verticalCenter
            color: rfHov.containsMouse ? "#7c3aed30" : "#7c3aed18"; border.color: "#7c3aed60"; border.width: 1
            Text { anchors.centerIn: parent; text: "Refresh"; color: "#7c3aed"; font.pixelSize: 12; font.family: "Ubuntu" }
            MouseArea { id: rfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: refresh() }
        }
        Text {
            anchors.verticalCenter: parent.verticalCenter
            text: filteredIncidents.length + " incidents"; color: "#64748b"; font.pixelSize: 12; font.family: "Ubuntu"
        }
    }

    // List
    Rectangle {
        anchors.top: toolbar.bottom; anchors.topMargin: 12
        anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
        radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

        ListView {
            anchors.fill: parent; anchors.margins: 8; clip: true; spacing: 6; model: filteredIncidents
            ScrollBar.vertical: ScrollBar {
                policy: ScrollBar.AsNeeded
                contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
            }
            delegate: Rectangle {
                width: ListView.view.width; height: 68; radius: 12
                color: selectedRow === index ? severityColor(modelData.severity) + "18" : (rHov.containsMouse ? "#ffffff08" : "#ffffff0d")
                border.color: selectedRow === index ? severityColor(modelData.severity) + "50" : "#ffffff14"; border.width: 1
                Behavior on color { ColorAnimation { duration: 80 } }

                Rectangle {
                    width: 3; height: parent.height - 16; radius: 2
                    anchors.left: parent.left; anchors.leftMargin: 8; anchors.verticalCenter: parent.verticalCenter
                    color: severityColor(modelData.severity)
                }

                Row {
                    anchors.left: parent.left; anchors.leftMargin: 20
                    anchors.right: parent.right; anchors.rightMargin: 16
                    anchors.verticalCenter: parent.verticalCenter; spacing: 14

                    Rectangle {
                        width: 70; height: 22; radius: 6; anchors.verticalCenter: parent.verticalCenter
                        color: severityColor(modelData.severity) + "25"
                        border.color: severityColor(modelData.severity) + "60"; border.width: 1
                        Text { anchors.centerIn: parent; text: modelData.severity || "INFO"; color: severityColor(modelData.severity); font.pixelSize: 10; font.bold: true; font.family: "Ubuntu" }
                    }

                    Column {
                        anchors.verticalCenter: parent.verticalCenter; spacing: 4; width: parent.width - 70 - 120 - 28
                        Text { text: modelData.message || modelData.title || "Security Event"; color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"; elide: Text.ElideRight; width: parent.width }
                        Text { text: modelData.source || modelData.type || ""; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }

                    Text {
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData.timestamp || ""; color: "#64748b"; font.pixelSize: 10; font.family: "Ubuntu"
                        width: 120; horizontalAlignment: Text.AlignRight
                    }
                }
                MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true; onClicked: selectedRow = (selectedRow === index ? -1 : index) }
            }
        }
    }
}
