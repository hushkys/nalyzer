import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: win
    visible: true
    width: 1600
    height: 1000
    minimumWidth: 1280
    minimumHeight: 800
    title: "Nalyzer+ Security Center"
    color: "#07070f"

    property int   currentPage:   0
    property bool  sidebarExpanded: true
    property int   sidebarW:      sidebarExpanded ? 240 : 68

    readonly property color clrBg:        "#07070f"
    readonly property color clrSurface:   "#0e0e1c"
    readonly property color clrGlass:     "#ffffff0d"
    readonly property color clrGlassHov:  "#ffffff18"
    readonly property color clrBorder:    "#ffffff14"
    readonly property color clrBorderHi:  "#ffffff28"
    readonly property color clrPrimary:   "#7c3aed"
    readonly property color clrPrimaryLt: "#a78bfa"
    readonly property color clrAccent:    "#06b6d4"
    readonly property color clrGreen:     "#10b981"
    readonly property color clrRed:       "#ef4444"
    readonly property color clrOrange:    "#f59e0b"
    readonly property color clrText:      "#f1f5f9"
    readonly property color clrMuted:     "#64748b"
    readonly property color clrSubtle:    "#1e1e30"

    property var navItems: [
        { label: "Dashboard",  icon: "D" },
        { label: "Network",    icon: "N" },
        { label: "Processes",  icon: "P" },
        { label: "Firewall",   icon: "F" },
        { label: "Antivirus",  icon: "A" },
        { label: "Incidents",  icon: "I" },
        { label: "Logs",       icon: "L" },
        { label: "Settings",   icon: "S" }
    ]

    Rectangle {
        anchors.fill: parent
        gradient: Gradient {
            orientation: Gradient.Vertical
            GradientStop { position: 0.0; color: "#07070f" }
            GradientStop { position: 0.5; color: "#0c0c1a" }
            GradientStop { position: 1.0; color: "#07070f" }
        }
    }

    Item {
        anchors.fill: parent
        opacity: 0.4

        Rectangle {
            width: 600; height: 600; radius: 300
            x: -100; y: -100
            gradient: RadialGradient {
                centerX: 300; centerY: 300; focalX: 300; focalY: 300; radius: 300
                GradientStop { position: 0.0; color: "#7c3aed30" }
                GradientStop { position: 1.0; color: "transparent" }
            }
            SequentialAnimation on x {
                loops: Animation.Infinite
                NumberAnimation { to: -50;  duration: 8000; easing.type: Easing.InOutSine }
                NumberAnimation { to: -150; duration: 8000; easing.type: Easing.InOutSine }
            }
        }

        Rectangle {
            width: 500; height: 500; radius: 250
            x: win.width - 350; y: win.height - 350
            gradient: RadialGradient {
                centerX: 250; centerY: 250; focalX: 250; focalY: 250; radius: 250
                GradientStop { position: 0.0; color: "#06b6d428" }
                GradientStop { position: 1.0; color: "transparent" }
            }
        }
    }

    Row {
        anchors.fill: parent
        spacing: 0

        Rectangle {
            id: sidebar
            width: sidebarW
            height: parent.height
            color: "transparent"
            Behavior on width { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }

            Rectangle {
                anchors.fill: parent
                color: "#0a0a18"
                border.color: "#ffffff14"
                border.width: 1
                Rectangle {
                    width: 1; height: parent.height
                    anchors.right: parent.right
                    gradient: Gradient {
                        GradientStop { position: 0.0; color: "transparent" }
                        GradientStop { position: 0.3; color: "#7c3aed40" }
                        GradientStop { position: 0.7; color: "#06b6d430" }
                        GradientStop { position: 1.0; color: "transparent" }
                    }
                }
            }

            Column {
                anchors.fill: parent
                spacing: 0

                Item {
                    width: parent.width
                    height: 72

                    Row {
                        anchors.left: parent.left
                        anchors.leftMargin: sidebarExpanded ? 20 : 14
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 12
                        Behavior on anchors.leftMargin { NumberAnimation { duration: 200 } }

                        Rectangle {
                            width: 38; height: 38; radius: 10
                            gradient: Gradient {
                                orientation: Gradient.Horizontal
                                GradientStop { position: 0.0; color: "#7c3aed" }
                                GradientStop { position: 1.0; color: "#06b6d4" }
                            }
                            Text { anchors.centerIn: parent; text: "N+"; color: "white"; font.pixelSize: 14; font.bold: true; font.family: "Ubuntu" }
                        }

                        Column {
                            visible: sidebarExpanded
                            opacity: sidebarExpanded ? 1 : 0
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 1
                            Behavior on opacity { NumberAnimation { duration: 150 } }
                            Text { text: "NALYZER+"; color: "#f1f5f9"; font.pixelSize: 13; font.bold: true; font.letterSpacing: 1.5; font.family: "Ubuntu" }
                            Text { text: "Security Center"; color: "#64748b"; font.pixelSize: 10; font.family: "Ubuntu" }
                        }
                    }

                    Rectangle {
                        width: 24; height: 24; radius: 6
                        anchors.right: parent.right; anchors.rightMargin: 8; anchors.verticalCenter: parent.verticalCenter
                        color: collapseHov.containsMouse ? "#ffffff18" : "transparent"
                        border.color: collapseHov.containsMouse ? "#ffffff28" : "transparent"
                        Text { anchors.centerIn: parent; text: sidebarExpanded ? "<" : ">"; color: "#64748b"; font.pixelSize: 11; font.bold: true }
                        MouseArea { id: collapseHov; anchors.fill: parent; hoverEnabled: true; onClicked: sidebarExpanded = !sidebarExpanded }
                    }
                }

                Rectangle { width: parent.width - 24; height: 1; anchors.horizontalCenter: parent.horizontalCenter; color: "#ffffff14" }
                Item { height: 12 }

                Repeater {
                    model: navItems
                    delegate: Item {
                        width: sidebar.width
                        height: 44

                        Rectangle {
                            anchors.fill: parent
                            anchors.leftMargin: 8; anchors.rightMargin: 8
                            radius: 10
                            color: currentPage === index ? "#7c3aed28" : (navHov.containsMouse ? "#ffffff0d" : "transparent")
                            border.color: currentPage === index ? "#7c3aed50" : "transparent"
                            border.width: 1
                            Behavior on color { ColorAnimation { duration: 120 } }

                            Rectangle {
                                width: 3; height: 22; radius: 2
                                anchors.left: parent.left; anchors.leftMargin: -1; anchors.verticalCenter: parent.verticalCenter
                                color: "#7c3aed"
                                visible: currentPage === index
                            }

                            Row {
                                anchors.left: parent.left
                                anchors.leftMargin: sidebarExpanded ? 14 : 10
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 12
                                Behavior on anchors.leftMargin { NumberAnimation { duration: 200 } }

                                Rectangle {
                                    width: 26; height: 26; radius: 8
                                    color: currentPage === index ? "#7c3aed40" : "transparent"
                                    border.color: currentPage === index ? "#7c3aed60" : "transparent"; border.width: 1
                                    Text { anchors.centerIn: parent; text: modelData.icon; color: currentPage === index ? "#a78bfa" : "#64748b"; font.pixelSize: 12; font.bold: true; font.family: "Ubuntu" }
                                }

                                Text {
                                    visible: sidebarExpanded
                                    opacity: sidebarExpanded ? 1 : 0
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: modelData.label
                                    color: currentPage === index ? "#f1f5f9" : "#64748b"
                                    font.pixelSize: 13; font.family: "Ubuntu"
                                    Behavior on opacity { NumberAnimation { duration: 150 } }
                                }
                            }

                            MouseArea {
                                id: navHov; anchors.fill: parent; hoverEnabled: true; cursorShape: Qt.PointingHandCursor
                                onClicked: currentPage = index
                            }
                        }
                    }
                }

                Item {
                    width: parent.width; height: 60
                    Row {
                        anchors.left: parent.left; anchors.leftMargin: sidebarExpanded ? 20 : 16; anchors.verticalCenter: parent.verticalCenter; spacing: 10
                        Behavior on anchors.leftMargin { NumberAnimation { duration: 200 } }
                        Rectangle {
                            width: 8; height: 8; radius: 4
                            color: backendBridge.connected ? "#10b981" : "#ef4444"
                            SequentialAnimation on opacity {
                                loops: Animation.Infinite
                                NumberAnimation { to: 0.4; duration: 800 }
                                NumberAnimation { to: 1.0; duration: 800 }
                            }
                        }
                        Text { visible: sidebarExpanded; text: backendBridge.connected ? "Connected" : "Offline"; color: backendBridge.connected ? "#10b981" : "#ef4444"; font.pixelSize: 11; font.family: "Ubuntu" }
                    }
                }
            }
        }

        Item {
            width: parent.width - sidebarW
            height: parent.height
            Behavior on width { NumberAnimation { duration: 200; easing.type: Easing.OutCubic } }

            Rectangle {
                id: topBar
                width: parent.width; height: 60
                color: "transparent"; z: 10
                Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: "#ffffff14" }

                Item {
                    anchors.fill: parent
                    anchors.leftMargin: 28; anchors.rightMargin: 20

                    Text {
                        anchors.left: parent.left; anchors.verticalCenter: parent.verticalCenter
                        text: navItems[currentPage].label
                        color: "#f1f5f9"; font.pixelSize: 20; font.bold: true; font.family: "Ubuntu"
                    }

                    Row {
                        anchors.right: parent.right; anchors.verticalCenter: parent.verticalCenter; spacing: 12

                        Rectangle {
                            width: 260; height: 36; radius: 18
                            color: "#ffffff0d"
                            border.color: searchFocus.activeFocus ? "#7c3aed80" : "#ffffff14"; border.width: 1
                            Row {
                                anchors.fill: parent; anchors.leftMargin: 14; anchors.rightMargin: 14; spacing: 8
                                Text { anchors.verticalCenter: parent.verticalCenter; text: "/"; color: "#64748b"; font.pixelSize: 13 }
                                TextInput {
                                    id: searchFocus; width: parent.width - 30; anchors.verticalCenter: parent.verticalCenter
                                    color: "#f1f5f9"; font.pixelSize: 13; font.family: "Ubuntu"
                                    placeholderText: "Search..."; placeholderTextColor: "#64748b"
                                }
                            }
                        }

                        Rectangle {
                            width: 100; height: 30; radius: 15
                            color: backendBridge.connected ? "#10b98120" : "#ef444420"
                            border.color: backendBridge.connected ? "#10b98160" : "#ef444460"; border.width: 1
                            Row {
                                anchors.centerIn: parent; spacing: 6
                                Rectangle { width: 6; height: 6; radius: 3; anchors.verticalCenter: parent.verticalCenter; color: backendBridge.connected ? "#10b981" : "#ef4444" }
                                Text { anchors.verticalCenter: parent.verticalCenter; text: backendBridge.connected ? "Online" : "Offline"; color: backendBridge.connected ? "#10b981" : "#ef4444"; font.pixelSize: 11; font.family: "Ubuntu" }
                            }
                        }
                    }
                }
            }

            Item {
                anchors.top: topBar.bottom; anchors.left: parent.left; anchors.right: parent.right; anchors.bottom: parent.bottom
                anchors.margins: 20; anchors.topMargin: 16

                Loader {
                    id: pageLoader
                    anchors.fill: parent
                    source: {
                        switch(currentPage) {
                            case 0: return "pages/DashboardPage.qml"
                            case 1: return "pages/NetworkPage.qml"
                            case 2: return "pages/ProcessesPage.qml"
                            case 3: return "pages/FirewallPage.qml"
                            case 4: return "pages/AntivirusPage.qml"
                            case 5: return "pages/IncidentsPage.qml"
                            case 6: return "pages/LogsPage.qml"
                            case 7: return "pages/SettingsPage.qml"
                            default: return "pages/DashboardPage.qml"
                        }
                    }
                    onStatusChanged: {
                        if (status === Loader.Error)
                            console.error("Page load error:", source, errorString())
                    }
                }

                Rectangle {
                    anchors.fill: parent; color: "#07070fcc"; radius: 16
                    visible: pageLoader.status === Loader.Loading
                    Column {
                        anchors.centerIn: parent; spacing: 16
                        Rectangle {
                            width: 40; height: 40; radius: 20; anchors.horizontalCenter: parent.horizontalCenter
                            gradient: Gradient { orientation: Gradient.Horizontal
                                GradientStop { position: 0; color: "#7c3aed" }
                                GradientStop { position: 1; color: "#06b6d4" }
                            }
                            RotationAnimation on rotation { loops: Animation.Infinite; from: 0; to: 360; duration: 1000 }
                        }
                        Text { anchors.horizontalCenter: parent.horizontalCenter; text: "Loading..."; color: "#64748b"; font.pixelSize: 13; font.family: "Ubuntu" }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        backendBridge.realTimeUpdates = true
    }
}