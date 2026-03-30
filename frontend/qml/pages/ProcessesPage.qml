import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root
    property var procList: []
    property string filterText: ""
    property int sortCol: 0
    property bool sortAsc: true
    property int selectedRow: -1

    function refresh() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/processes")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try { procList = JSON.parse(xhr.responseText) } catch(e) {}
            }
        }
        xhr.send()
    }

    function killSelected() {
        if (selectedRow < 0 || selectedRow >= filteredProcs.length) return
        var pid = filteredProcs[selectedRow].pid
        if (!pid) return
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/kill")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ pid: pid }))
        refresh()
    }

    property var filteredProcs: {
        var f = filterText.toLowerCase()
        var arr = procList.filter(function(p) {
            return !f || (p.name && p.name.toLowerCase().indexOf(f) >= 0)
        })
        arr.sort(function(a, b) {
            var va, vb
            if (sortCol === 0) { va = a.pid || 0; vb = b.pid || 0 }
            else if (sortCol === 1) { va = (a.name||"").toLowerCase(); vb = (b.name||"").toLowerCase() }
            else if (sortCol === 2) { va = a.memoryUsage || 0; vb = b.memoryUsage || 0 }
            else if (sortCol === 3) { va = a.cpuUsage || 0; vb = b.cpuUsage || 0 }
            else { va = a.threads || 0; vb = b.threads || 0 }
            if (va < vb) return sortAsc ? -1 : 1
            if (va > vb) return sortAsc ? 1 : -1
            return 0
        })
        return arr
    }

    function fmtMem(b) {
        if (!b) return "0 MB"
        if (b > 1073741824) return (b/1073741824).toFixed(1) + " GB"
        return Math.round(b/1048576) + " MB"
    }

    Timer { interval: 4000; running: true; repeat: true; onTriggered: refresh() }
    Component.onCompleted: refresh()

    Item { anchors.fill: parent

        Row {
            id: toolbar
            width: parent.width
            anchors.top: parent.top
            spacing: 10
            height: 40

            Rectangle {
                width: 280; height: 36; radius: 18
                color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                Row {
                    anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14; spacing: 8
                    Text { anchors.verticalCenter: parent.verticalCenter; text: "/"; color: "#64748b"; font.pixelSize: 13 }
                    TextInput {
                        width: parent.width - 30; anchors.verticalCenter: parent.verticalCenter
                        color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"
                        placeholderText: "Filter processes..."; placeholderTextColor: "#64748b"
                        onTextChanged: filterText = text
                    }
                }
            }

            Rectangle {
                height: 36; width: cntTxt.width + 24; radius: 18
                color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                Text { id: cntTxt; anchors.centerIn: parent; text: filteredProcs.length + " processes"; color: "#64748b"; font.pixelSize: 12; font.family: "Ubuntu" }
            }

            Rectangle {
                height: 36; width: 90; radius: 18
                color: rfHov.containsMouse ? "#7c3aed30" : "#7c3aed18"
                border.color: "#7c3aed60"; border.width: 1
                Text { anchors.centerIn: parent; text: "Refresh"; color: "#7c3aed"; font.pixelSize: 12; font.family: "Ubuntu" }
                MouseArea { id: rfHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: refresh() }
            }

            Rectangle {
                height: 36; width: 110; radius: 18
                opacity: selectedRow >= 0 ? 1 : 0.4
                color: klHov.containsMouse ? "#ef444430" : "#ef444418"
                border.color: "#ef444460"; border.width: 1
                Text { anchors.centerIn: parent; text: "Kill Process"; color: "#ef4444"; font.pixelSize: 12; font.family: "Ubuntu" }
                MouseArea { id: klHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: killSelected() }
            }
        }

        Rectangle {
            anchors.top: toolbar.bottom
            anchors.topMargin: 12
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            // height auto from anchors
            radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1; clip: true

            Column {
                anchors.fill: parent

                Rectangle {
                    width: parent.width; height: 38; color: "#ffffff08"; radius: 16
                    Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14" }
                    Row {
                        anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                        Repeater {
                            model: [
                                { label: "PID", w: 70, col: 0 },
                                { label: "Name", w: -1, col: 1 },
                                { label: "Memory", w: 100, col: 2 },
                                { label: "CPU %", w: 100, col: 3 },
                                { label: "Threads", w: 80, col: 4 }
                            ]
                            delegate: Item {
                                width: modelData.w > 0 ? modelData.w : (parent.width - 70 - 100 - 100 - 80 - 32)
                                height: parent.height
                                Row {
                                    anchors.left: parent.left; anchors.verticalCenter: parent.verticalCenter; spacing: 4
                                    Text {
                                        text: modelData.label + (sortCol === modelData.col ? (sortAsc ? " ^" : " v") : "")
                                        color: sortCol === modelData.col ? "#a78bfa" : "#64748b"
                                        font.pixelSize: 11; font.bold: sortCol === modelData.col; font.family: "Ubuntu"; font.letterSpacing: 0.5
                                    }
                                }
                                MouseArea {
                                    anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                    onClicked: { if (sortCol === modelData.col) sortAsc = !sortAsc; else { sortCol = modelData.col; sortAsc = true } }
                                }
                            }
                        }
                    }
                }

                ListView {
                    width: parent.width; height: parent.height - 38; clip: true; model: filteredProcs
                    ScrollBar.vertical: ScrollBar {
                        policy: ScrollBar.AsNeeded
                        contentItem: Rectangle { implicitWidth: 4; radius: 2; color: "#7c3aed60" }
                    }
                    delegate: Rectangle {
                        width: ListView.view.width; height: 38
                        color: selectedRow === index ? "#7c3aed20" : (rHov.containsMouse ? "#ffffff08" : "transparent")
                        border.color: selectedRow === index ? "#7c3aed40" : "transparent"; border.width: 1
                        Behavior on color { ColorAnimation { duration: 80 } }
                        Row {
                            anchors.fill: parent; anchors.leftMargin: 16; anchors.rightMargin: 16
                            Item { width: 70; height: parent.height
                                Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.pid || ""; color: "#06b6d4"; font.pixelSize: 12; font.family: "Consolas" }
                            }
                            Item { width: parent.width - 70 - 100 - 100 - 80 - 32; height: parent.height
                                Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.name || ""; color: "#f1f5f9"; font.pixelSize: 12; font.family: "Ubuntu"; elide: Text.ElideRight; width: parent.width - 8 }
                            }
                            Item { width: 100; height: parent.height
                                Text { anchors.verticalCenter: parent.verticalCenter; text: fmtMem(modelData.memoryUsage); color: "#64748b"; font.pixelSize: 12; font.family: "Ubuntu" }
                            }
                            Item { width: 100; height: parent.height
                                Row {
                                    anchors.verticalCenter: parent.verticalCenter; spacing: 6
                                    Rectangle {
                                        width: 40; height: 4; radius: 2; color: "#1e1e30"; anchors.verticalCenter: parent.verticalCenter
                                        Rectangle { width: parent.width * Math.min((modelData.cpuUsage||0)/100,1); height: parent.height; radius: parent.radius; color: (modelData.cpuUsage||0) > 50 ? "#f59e0b" : "#10b981" }
                                    }
                                    Text { text: (modelData.cpuUsage||0).toFixed(1) + "%"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                                }
                            }
                            Item { width: 80; height: parent.height
                                Text { anchors.verticalCenter: parent.verticalCenter; text: modelData.threads || "0"; color: "#64748b"; font.pixelSize: 12; font.family: "Ubuntu" }
                            }
                        }
                        MouseArea { id: rHov; anchors.fill: parent; hoverEnabled: true; onClicked: selectedRow = (selectedRow === index ? -1 : index) }
                    }
                }
            }
        }
    }
}