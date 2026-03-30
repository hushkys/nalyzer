import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root

    property var toggles: [
        { label: "Protection",         desc: "Master protection switch",        key: "protection_enabled", val: true  },
        { label: "Firewall",           desc: "Network traffic filtering",        key: "firewall_enabled",   val: true  },
        { label: "Antivirus RTP",      desc: "Real-time file scanning",          key: "av_enabled",         val: true  },
        { label: "SIEM",               desc: "Security event correlation",       key: "siem_enabled",       val: false },
        { label: "XDR",                desc: "Extended detection & response",    key: "xdr_enabled",        val: false },
        { label: "Web Filter",         desc: "Domain blocking & DNS filtering",  key: "webfilter_enabled",  val: true  },
        { label: "Dynamic Firewall",   desc: "Adaptive rule generation",         key: "dynfw_enabled",      val: false },
        { label: "Auto-Block Threats", desc: "Automatic threat remediation",     key: "auto_block_threats", val: true  },
        { label: "Monitoring",         desc: "System telemetry collection",      key: "monitoring_enabled", val: true  },
        { label: "Notifications",      desc: "Desktop alert popups",             key: "notifications",      val: true  }
    ]

    property var toggleStates: ({})

    Component.onCompleted: {
        var s = {}
        for (var i = 0; i < toggles.length; i++) s[toggles[i].key] = toggles[i].val
        toggleStates = s
    }

    function saveSetting(key, value) {
        var xhr = new XMLHttpRequest()
        xhr.open("POST", "http://localhost:8080/api/settings")
        xhr.setRequestHeader("Content-Type", "application/json")
        xhr.send(JSON.stringify({ key: key, value: "" + value }))
    }

    ScrollView {
        anchors.fill: parent
        contentWidth: parent.width
        ScrollBar.vertical.policy: ScrollBar.AsNeeded

        Column {
            width: parent.width
            spacing: 16
            bottomPadding: 20

            // Security toggles
            Rectangle {
                width: parent.width
                height: togglesCol.implicitHeight + 32
                radius: 16; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1

                Rectangle {
                    width: 60; height: 2; radius: 1
                    anchors.top: parent.top; anchors.left: parent.left; anchors.leftMargin: 20
                    gradient: Gradient { orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: "#7c3aed" }
                        GradientStop { position: 1; color: "transparent" }
                    }
                }

                Column {
                    id: togglesCol
                    anchors.top: parent.top; anchors.topMargin: 16
                    anchors.left: parent.left; anchors.leftMargin: 20
                    anchors.right: parent.right; anchors.rightMargin: 20
                    spacing: 0

                    Text { text: "Security Modules"; color: "#f1f5f9"; font.pixelSize: 14; font.bold: true; font.family: "Ubuntu"; bottomPadding: 12 }

                    Repeater {
                        model: toggles
                        delegate: Rectangle {
                            width: parent.width; height: 52; color: "transparent"
                            Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14"; opacity: 0.5; visible: index < toggles.length - 1 }
                            Row {
                                anchors.fill: parent; anchors.leftMargin: 4; anchors.rightMargin: 4
                                Column {
                                    anchors.verticalCenter: parent.verticalCenter; spacing: 3; width: parent.width - 70
                                    Text { text: modelData.label; color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu" }
                                    Text { text: modelData.desc; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                                }
                                Rectangle {
                                    id: tog
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 48; height: 26; radius: 13
                                    property bool on: toggleStates[modelData.key] !== undefined ? toggleStates[modelData.key] : modelData.val
                                    color: on ? "#7c3aed" : "#2d2d44"
                                    Behavior on color { ColorAnimation { duration: 200 } }
                                    Rectangle {
                                        width: 20; height: 20; radius: 10; color: "white"; anchors.verticalCenter: parent.verticalCenter
                                        x: tog.on ? tog.width - width - 3 : 3
                                        Behavior on x { NumberAnimation { duration: 200 } }
                                    }
                                    MouseArea {
                                        anchors.fill: parent; cursorShape: Qt.PointingHandCursor
                                        onClicked: {
                                            tog.on = !tog.on
                                            var s = root.toggleStates
                                            s[modelData.key] = tog.on
                                            root.toggleStates = s
                                            saveSetting(modelData.key, tog.on)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // Log retention
            Rectangle {
                width: parent.width; height: 80; radius: 16
                color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                Rectangle {
                    width: 60; height: 2; radius: 1
                    anchors.top: parent.top; anchors.left: parent.left; anchors.leftMargin: 20
                    gradient: Gradient { orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: "#06b6d4" }
                        GradientStop { position: 1; color: "transparent" }
                    }
                }
                Row {
                    anchors.fill: parent; anchors.margins: 20; spacing: 16
                    Column {
                        anchors.verticalCenter: parent.verticalCenter; spacing: 3; width: parent.width - 160
                        Text { text: "Log Retention"; color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu" }
                        Text { text: "How long to keep security logs"; color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                    Row {
                        anchors.verticalCenter: parent.verticalCenter; spacing: 8
                        Rectangle {
                            width: 32; height: 32; radius: 8; color: minHov.containsMouse ? "#ffffff0d" : "transparent"; border.color: "#ffffff14"; border.width: 1
                            Text { anchors.centerIn: parent; text: "-"; color: "#f1f5f9"; font.pixelSize: 16; font.bold: true }
                            MouseArea { id: minHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: if (logDays.value > 1) logDays.value-- }
                        }
                        Rectangle {
                            width: 60; height: 32; radius: 8; color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                            Text { anchors.centerIn: parent; text: logDays.value + "d"; color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu" }
                        }
                        Rectangle {
                            width: 32; height: 32; radius: 8; color: plusHov.containsMouse ? "#ffffff0d" : "transparent"; border.color: "#ffffff14"; border.width: 1
                            Text { anchors.centerIn: parent; text: "+"; color: "#f1f5f9"; font.pixelSize: 16; font.bold: true }
                            MouseArea { id: plusHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor; onClicked: if (logDays.value < 365) logDays.value++ }
                        }
                        QtObject { id: logDays; property int value: 30; onValueChanged: saveSetting("log_retention_days", value) }
                    }
                }
            }

            // About
            Rectangle {
                width: parent.width; height: 80; radius: 16
                color: "#ffffff0d"; border.color: "#ffffff14"; border.width: 1
                Row {
                    anchors.left: parent.left; anchors.leftMargin: 20; anchors.verticalCenter: parent.verticalCenter; spacing: 16
                    Rectangle {
                        width: 44; height: 44; radius: 12
                        gradient: Gradient { orientation: Gradient.Horizontal
                            GradientStop { position: 0; color: "#7c3aed" }
                            GradientStop { position: 1; color: "#06b6d4" }
                        }
                        Text { anchors.centerIn: parent; text: "N+"; color: "white"; font.pixelSize: 14; font.bold: true; font.family: "Ubuntu" }
                    }
                    Column {
                        anchors.verticalCenter: parent.verticalCenter; spacing: 3
                        Text { text: "Nalyzer+ Security Center"; color: "#f1f5f9"; font.pixelSize: 14; font.bold: true; font.family: "Ubuntu" }
                        Text { text: "Version 3.0.0  —  Backend: " + (backendBridge.connected ? "Connected" : "Offline"); color: "#64748b"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                }
            }
        }
    }
}
