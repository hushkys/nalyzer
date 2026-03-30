import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphs 1.6
import QtQuick3D 1.15
import QtCanvasPainter 1.11
import QtQuick.Effects
import Qt.labs.stylekit 1.1
import QtQuick.Timeline 1.11

import "../components" as Components
import "../styles" as Styles

Rectangle {
    id: root
    color: "transparent"
    
    // 3D Network Background
    View3D {
        id: background3D
        anchors.fill: parent
        visible: true
        camera: camera
        environment: sceneEnvironment
        
        PerspectiveCamera {
            id: camera
            position: Qt.vector3d(0, 0, 800)
        }
        
        SceneEnvironment {
            id: sceneEnvironment
            antialiasingMode: SceneEnvironment.MSAA
            backgroundMode: SceneEnvironment.Color
            clearColor: theme.styleKit.background
        }
        
        // 3D Network Nodes
        Repeater3D {
            model: 20
            delegate: Model {
                source: "#Sphere"
                position: Qt.vector3d(
                    (Math.random() - 0.5) * 600,
                    (Math.random() - 0.5) * 400,
                    (Math.random() - 0.5) * 200
                )
                scale: Qt.vector3d(20, 20, 20)
                
                materials: [
                    PrincipledMaterial {
                        baseColor: index % 2 === 0 ? theme.styleKit.accent : theme.styleKit.primary
                        metalness: 0.8
                        roughness: 0.2
                        opacity: 0.3
                    }
                ]
                
                SequentialAnimation {
                    running: true
                    loops: Animation.Infinite
                    
                    NumberAnimation {
                        target: this.parent
                        property: "eulerRotation.x"
                        from: 0
                        to: 360
                        duration: 8000 + index * 500
                        easing.type: Easing.Linear
                    }
                    
                    NumberAnimation {
                        target: this.parent
                        property: "eulerRotation.y"
                        from: 0
                        to: 360
                        duration: 12000 + index * 300
                        easing.type: Easing.Linear
                    }
                }
            }
        }
        
        // 3D Network Connections
        Repeater3D {
            model: 15
            delegate: Model {
                source: "#Cylinder"
                position: Qt.vector3d(
                    (Math.random() - 0.5) * 500,
                    (Math.random() - 0.5) * 300,
                    (Math.random() - 0.5) * 100
                )
                scale: Qt.vector3d(5, 100, 5)
                
                materials: [
                    PrincipledMaterial {
                        baseColor: theme.styleKit.info
                        metalness: 0.6
                        roughness: 0.4
                        opacity: 0.2
                    }
                ]
                
                SequentialAnimation {
                    running: true
                    loops: Animation.Infinite
                    
                    NumberAnimation {
                        target: this.parent
                        property: "eulerRotation.z"
                        from: 0
                        to: 360
                        duration: 10000 + index * 200
                        easing.type: Easing.Linear
                    }
                }
            }
        }
    }
    
    ScrollView {
        anchors.fill: parent
        clip: true
        
        ColumnLayout {
            width: parent.width
            spacing: theme.styleKit.spacingLarge
            
            // Web Filter Header
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 120
                accentColor: theme.styleKit.accent
                themeVariant: "cyberpunk"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 12
                    
                    Text {
                        text: "Web Filter Hack Engine"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXXXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    Row {
                        spacing: 16
                        
                        Rectangle {
                            width: 12
                            height: 12
                            radius: 6
                            color: webFilterEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                            anchors.verticalCenter: parent.verticalCenter
                            
                            layer.enabled: true
                            layer.effect: Glow {
                                radius: 8
                                samples: 17
                                color: webFilterEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                                spread: 0.5
                            }
                        }
                        
                        Text {
                            text: webFilterEngine.isRunning ? "Advanced Filtering Active • All Modes Enabled" : "Filtering Disabled"
                            color: webFilterEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                            font.pixelSize: theme.styleKit.fontSizeMedium
                            font.family: theme.styleKit.fontFamily
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }
                
                // Qt Canvas Painter Network Visualization
                Canvas {
                    anchors.fill: parent
                    anchors.margins: 1
                    radius: parent.radius - 1
                    
                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        
                        ctx.antialias = theme.styleKit.canvasAntialiasing
                        ctx.globalAlpha = 0.3
                        
                        // Animated network connections
                        var time = new Date().getTime() / 1000
                        for (var i = 0; i < 15; i++) {
                            var startX = (Math.sin(time + i * 0.5) + 1) * width / 2
                            var startY = (Math.cos(time * 0.7 + i * 0.3) + 1) * height / 2
                            var endX = (Math.sin(time + i * 0.5 + Math.PI) + 1) * width / 2
                            var endY = (Math.cos(time * 0.7 + i * 0.3 + Math.PI) + 1) * height / 2
                            
                            ctx.beginPath()
                            ctx.moveTo(startX, startY)
                            ctx.lineTo(endX, endY)
                            ctx.strokeStyle = webFilterEngine.isRunning ? theme.styleKit.accent : theme.styleKit.error
                            ctx.lineWidth = 2
                            ctx.stroke()
                        }
                    }
                    
                    Timer {
                        interval: 50
                        running: true
                        repeat: true
                        onTriggered: parent.requestPaint()
                    }
                }
            }
            
            // Filter Mode Selection
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 160
                accentColor: theme.styleKit.primary
                themeVariant: "neon"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Advanced Filter Modes"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    GridLayout {
                        Layout.fillWidth: true
                        columns: 3
                        columnSpacing: theme.styleKit.spacingMedium
                        rowSpacing: theme.styleKit.spacingMedium
                        
                        // DNS Hijacking Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.dnsHijackingEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "DNS Hijacking"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "Intercept DNS queries • Redirect to blocked IP"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.dnsHijackingEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.dnsHijackingEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.dnsHijackingEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableDnsHijacking(!webFilterEngine.dnsHijackingEnabled)
                                }
                            }
                        }
                        
                        // Hosts Manipulation Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.hostsManipulationEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Hosts Manipulation"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "Modify hosts file • System-level blocking"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.hostsManipulationEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.hostsManipulationEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.hostsManipulationEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableHostsManipulation(!webFilterEngine.hostsManipulationEnabled)
                                }
                            }
                        }
                        
                        // LSP Filtering Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.lspFilteringEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "LSP Filtering"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "Layered Service Provider • Deep packet inspection"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.lspFilteringEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.lspFilteringEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.lspFilteringEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableLspFiltering(!webFilterEngine.lspFilteringEnabled)
                                }
                            }
                        }
                        
                        // Browser Extension Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.browserExtensionEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Browser Extension"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "Chrome/Firefox extension • Content filtering"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.browserExtensionEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.browserExtensionEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.browserExtensionEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableBrowserExtension(!webFilterEngine.browserExtensionEnabled)
                                }
                            }
                        }
                        
                        // SSL Inspection Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.sslInspectionEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "SSL Inspection"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "MITM attack • HTTPS decryption"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.sslInspectionEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.sslInspectionEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.sslInspectionEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableSslInspection(!webFilterEngine.sslInspectionEnabled)
                                }
                            }
                        }
                        
                        // Hybrid Mode
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: webFilterEngine.hybridModeEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Hybrid Mode"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "All modes combined • Maximum protection"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.hybridModeEnabled ? "Disable" : "Enable"
                                icon: webFilterEngine.hybridModeEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.hybridModeEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    webFilterEngine.enableHybridMode(!webFilterEngine.hybridModeEnabled)
                                }
                            }
                        }
                    }
                }
            }
            
            // Social Media Filtering
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                accentColor: theme.styleKit.warning
                themeVariant: "sunset"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Social Media Filtering"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    GridLayout {
                        Layout.fillWidth: true
                        columns: 4
                        columnSpacing: theme.styleKit.spacingMedium
                        rowSpacing: theme.styleKit.spacingMedium
                        
                        // Instagram
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Instagram"
                                color: theme.styleKit.textPrimary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Rectangle {
                                width: 60
                                height: 60
                                radius: 30
                                color: "#E4405F"
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "📷"
                                    font.pixelSize: 24
                                }
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.instagramBlocked ? "Unblock" : "Block"
                                icon: webFilterEngine.instagramBlocked ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.instagramBlocked ? theme.styleKit.success : theme.styleKit.error
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                onClicked: {
                                    webFilterEngine.blockInstagram(!webFilterEngine.instagramBlocked)
                                }
                            }
                        }
                        
                        // Facebook
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Facebook"
                                color: theme.styleKit.textPrimary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Rectangle {
                                width: 60
                                height: 60
                                radius: 30
                                color: "#1877F2"
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "📘"
                                    font.pixelSize: 24
                                }
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.facebookBlocked ? "Unblock" : "Block"
                                icon: webFilterEngine.facebookBlocked ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.facebookBlocked ? theme.styleKit.success : theme.styleKit.error
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                onClicked: {
                                    webFilterEngine.blockFacebook(!webFilterEngine.facebookBlocked)
                                }
                            }
                        }
                        
                        // TikTok
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "TikTok"
                                color: theme.styleKit.textPrimary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Rectangle {
                                width: 60
                                height: 60
                                radius: 30
                                color: "#000000"
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "🎵"
                                    font.pixelSize: 24
                                }
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.tiktokBlocked ? "Unblock" : "Block"
                                icon: webFilterEngine.tiktokBlocked ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.tiktokBlocked ? theme.styleKit.success : theme.styleKit.error
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                onClicked: {
                                    webFilterEngine.blockTiktok(!webFilterEngine.tiktokBlocked)
                                }
                            }
                        }
                        
                        // Twitter
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Twitter"
                                color: theme.styleKit.textPrimary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Rectangle {
                                width: 60
                                height: 60
                                radius: 30
                                color: "#1DA1F2"
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                Text {
                                    anchors.centerIn: parent
                                    text: "🐦"
                                    font.pixelSize: 24
                                }
                            }
                            
                            Components.ModernGlassButton {
                                text: webFilterEngine.twitterBlocked ? "Unblock" : "Block"
                                icon: webFilterEngine.twitterBlocked ? "🔓" : "🔒"
                                flat: true
                                accent: webFilterEngine.twitterBlocked ? theme.styleKit.success : theme.styleKit.error
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                onClicked: {
                                    webFilterEngine.blockTwitter(!webFilterEngine.twitterBlocked)
                                }
                            }
                        }
                    }
                }
            }
            
            // Real-time Statistics
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                accentColor: theme.styleKit.info
                themeVariant: "ocean"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Real-time Filtering Statistics"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // Qt Canvas Painter Statistics Visualization
                    Canvas {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        
                        onPaint: {
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            
                            ctx.antialias = theme.styleKit.canvasAntialiasing
                            ctx.globalAlpha = 0.8
                            
                            // Draw statistics bars
                            var stats = [
                                { label: "DNS Queries", value: webFilterEngine.dnsQueriesBlocked, color: theme.styleKit.accent },
                                { label: "Hosts Modified", value: webFilterEngine.hostsModified, color: theme.styleKit.primary },
                                { label: "LSP Packets", value: webFilterEngine.lspPacketsFiltered, color: theme.styleKit.info },
                                { label: "SSL Sessions", value: webFilterEngine.sslSessionsInspected, color: theme.styleKit.warning }
                            ]
                            
                            var barWidth = width / stats.length
                            var maxValue = Math.max(...stats.map(s => s.value))
                            
                            for (var i = 0; i < stats.length; i++) {
                                var stat = stats[i]
                                var x = i * barWidth
                                var barHeight = maxValue > 0 ? (stat.value / maxValue) * height * 0.8 : 0
                                
                                // Draw bar
                                ctx.fillStyle = stat.color
                                ctx.fillRect(x + barWidth * 0.1, height - barHeight - 30, barWidth * 0.8, barHeight)
                                
                                // Draw label
                                ctx.fillStyle = theme.styleKit.textPrimary
                                ctx.font = theme.styleKit.fontSizeSmall + "px " + theme.styleKit.fontFamily
                                ctx.textAlign = "center"
                                ctx.fillText(stat.label, x + barWidth / 2, height - 10)
                                
                                // Draw value
                                ctx.fillStyle = theme.styleKit.textSecondary
                                ctx.fillText(stat.value.toString(), x + barWidth / 2, height - barHeight - 35)
                            }
                        }
                        
                        Timer {
                            interval: 1000
                            running: true
                            repeat: true
                            onTriggered: parent.requestPaint()
                        }
                    }
                }
            }
            
            // Blocked Domains List
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 250
                accentColor: theme.styleKit.error
                themeVariant: "matrix"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Row {
                        spacing: 16
                        
                        Text {
                            text: "Blocked Domains"
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeXLarge
                            font.bold: true
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: "(" + webFilterEngine.blockedDomains.length + " total)"
                            color: theme.styleKit.textSecondary
                            font.pixelSize: theme.styleKit.fontSizeMedium
                            font.family: theme.styleKit.fontFamily
                            anchors.verticalCenter: parent.verticalCenter
                        }
                        
                        Item {
                            Layout.fillWidth: true
                        }
                        
                        Components.ModernGlassButton {
                            text: "Add Domain"
                            icon: "➕"
                            accent: theme.styleKit.success
                            
                            onClicked: {
                                addDomainDialog.open()
                            }
                        }
                    }
                    
                    ScrollView {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        
                        ListView {
                            model: webFilterEngine.blockedDomains
                            delegate: Components.ModernGlassCard {
                                width: ListView.view.width
                                height: 60
                                accentColor: theme.styleKit.error
                                themeVariant: "matrix"
                                flat: true
                                
                                Row {
                                    anchors.fill: parent
                                    anchors.margins: 16
                                    spacing: 16
                                    
                                    Text {
                                        text: modelData.domain
                                        color: theme.styleKit.textPrimary
                                        font.pixelSize: theme.styleKit.fontSizeMedium
                                        font.bold: true
                                        font.family: theme.styleKit.fontFamily
                                        anchors.verticalCenter: parent.verticalCenter
                                    }
                                    
                                    Text {
                                        text: modelData.method
                                        color: theme.styleKit.textSecondary
                                        font.pixelSize: theme.styleKit.fontSizeSmall
                                        font.family: theme.styleKit.fontFamily
                                        anchors.verticalCenter: parent.verticalCenter
                                    }
                                    
                                    Text {
                                        text: modelData.blockedCount + " blocks"
                                        color: theme.styleKit.info
                                        font.pixelSize: theme.styleKit.fontSizeSmall
                                        font.family: theme.styleKit.fontFamily
                                        anchors.verticalCenter: parent.verticalCenter
                                    }
                                    
                                    Item {
                                        Layout.fillWidth: true
                                    }
                                    
                                    Components.ModernGlassButton {
                                        text: "Remove"
                                        icon: "🗑"
                                        flat: true
                                        accent: theme.styleKit.error
                                        
                                        onClicked: {
                                            webFilterEngine.removeBlockedDomain(modelData.domain)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Add Domain Dialog
    Dialog {
        id: addDomainDialog
        title: "Add Blocked Domain"
        width: 500
        height: 300
        
        Components.ModernGlassCard {
            anchors.fill: parent
            accentColor: theme.styleKit.primary
            themeVariant: "ocean"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16
                
                Text {
                    text: "Add Domain to Block"
                    color: theme.styleKit.textPrimary
                    font.pixelSize: theme.styleKit.fontSizeXLarge
                    font.bold: true
                    font.family: theme.styleKit.fontFamily
                }
                
                TextField {
                    id: domainField
                    Layout.fillWidth: true
                    placeholderText: "Enter domain (e.g., example.com)"
                    color: theme.styleKit.textPrimary
                    font.family: theme.styleKit.fontFamily
                }
                
                ComboBox {
                    id: methodCombo
                    Layout.fillWidth: true
                    model: ["DNS Hijacking", "Hosts File", "LSP Filtering", "Browser Extension", "SSL Inspection"]
                    currentIndex: 0
                }
                
                TextField {
                    id: reasonField
                    Layout.fillWidth: true
                    placeholderText: "Reason for blocking (optional)"
                    color: theme.styleKit.textPrimary
                    font.family: theme.styleKit.fontFamily
                }
                
                Row {
                    Layout.alignment: Qt.AlignRight
                    spacing: 16
                    
                    Components.ModernGlassButton {
                        text: "Cancel"
                        icon: "❌"
                        flat: true
                        accent: theme.styleKit.error
                        
                        onClicked: {
                            addDomainDialog.close()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        text: "Block Domain"
                        icon: "🔒"
                        accent: theme.styleKit.success
                        
                        onClicked: {
                            webFilterEngine.blockDomain(domainField.text, methodCombo.currentText, reasonField.text)
                            addDomainDialog.close()
                        }
                    }
                }
            }
        }
    }
}
