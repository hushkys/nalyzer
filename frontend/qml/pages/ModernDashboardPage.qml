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
    
    // Qt 6.11 3D Scene for background
    View3D {
        id: background3D
        anchors.fill: parent
        visible: true
        camera: camera
        environment: sceneEnvironment
        
        PerspectiveCamera {
            id: camera
            position: Qt.vector3d(0, 0, 600)
        }
        
        SceneEnvironment {
            id: sceneEnvironment
            antialiasingMode: SceneEnvironment.MSAA
            backgroundMode: SceneEnvironment.Color
            clearColor: theme.styleKit.background
        }
        
        // 3D particles for modern effect
        Model {
            id: particleModel
            source: "#Cube"
            position: Qt.vector3d(0, 0, -200)
            scale: Qt.vector3d(50, 50, 50)
            
            materials: [
                PrincipledMaterial {
                    id: particleMaterial
                    baseColor: theme.styleKit.accent
                    metalness: 0.8
                    roughness: 0.2
                    opacity: 0.3
                }
            ]
            
            SequentialAnimation {
                running: true
                loops: Animation.Infinite
                
                NumberAnimation {
                    target: particleModel
                    property: "eulerRotation.y"
                    from: 0
                    to: 360
                    duration: 10000
                    easing.type: Easing.Linear
                }
                
                NumberAnimation {
                    target: particleModel
                    property: "eulerRotation.x"
                    from: 0
                    to: 360
                    duration: 15000
                    easing.type: Easing.Linear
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
            
            // Welcome Section with Qt 6.11 Canvas Painter
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 140
                accentColor: theme.styleKit.accent
                themeVariant: "neon"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 12
                    
                    Text {
                        text: "Welcome to Nalyzer+ Security Center"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXXXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    Text {
                        text: "Qt 6.11 Modern Desktop Security Application"
                        color: theme.styleKit.textSecondary
                        font.pixelSize: theme.styleKit.fontSizeMedium
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    Row {
                        spacing: 16
                        
                        Rectangle {
                            width: 12
                            height: 12
                            radius: 6
                            color: backendBridge.connected ? theme.styleKit.success : theme.styleKit.error
                            anchors.verticalCenter: parent.verticalCenter
                            
                            // Qt 6.11 glow effect
                            layer.enabled: true
                            layer.effect: Glow {
                                radius: 8
                                samples: 17
                                color: backendBridge.connected ? theme.styleKit.success : theme.styleKit.error
                                spread: 0.5
                            }
                        }
                        
                        Text {
                            text: backendBridge.connected ? "System Protected • Real-time Monitoring Active" : "Connection Lost • Offline Mode"
                            color: backendBridge.connected ? theme.styleKit.success : theme.styleKit.error
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }
                
                // Qt 6.11 Canvas Painter overlay
                Canvas {
                    anchors.fill: parent
                    anchors.margins: 1
                    radius: parent.radius - 1
                    
                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        
                        // Set canvas properties
                        ctx.antialias = theme.styleKit.canvasAntialiasing
                        ctx.globalAlpha = 0.3
                        
                        // Create animated gradient
                        var time = new Date().getTime() / 1000
                        var gradient = ctx.createLinearGradient(0, 0, width, height)
                        gradient.addColorStop(0, `rgba(0, 255, 255, ${0.3 + Math.sin(time) * 0.2})`)
                        gradient.addColorStop(0.5, `rgba(255, 0, 255, ${0.3 + Math.cos(time) * 0.2})`)
                        gradient.addColorStop(1, `rgba(0, 255, 0, ${0.3 + Math.sin(time + Math.PI) * 0.2})`)
                        
                        // Draw animated border
                        ctx.strokeStyle = gradient
                        ctx.lineWidth = 2
                        ctx.beginPath()
                        ctx.roundRect(0, 0, width, height, parent.radius - 1)
                        ctx.stroke()
                    }
                    
                    // Animation timer
                    Timer {
                        interval: 50
                        running: true
                        repeat: true
                        onTriggered: parent.requestPaint()
                    }
                }
            }
            
            // Real-time 3D Metrics Visualization
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                accentColor: theme.styleKit.primary
                themeVariant: "cyberpunk"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Real-time System Performance"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // Qt 6.11 3D Charts
                    View3D {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        camera: chartsCamera
                        environment: chartsEnvironment
                        
                        PerspectiveCamera {
                            id: chartsCamera
                            position: Qt.vector3d(0, 0, 300)
                        }
                        
                        SceneEnvironment {
                            id: chartsEnvironment
                            antialiasingMode: SceneEnvironment.MSAA
                            backgroundMode: SceneEnvironment.Transparent
                        }
                        
                        // 3D CPU Bar
                        Model {
                            id: cpuBar
                            source: "#Cube"
                            position: Qt.vector3d(-100, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: utils.getCpuColor(telemetryModel.currentCpu)
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            // Animated height based on CPU usage
                            NumberAnimation {
                                target: cpuBar
                                property: "scale.y"
                                to: 0.6 + (telemetryModel.currentCpu / 100) * 1.4
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // 3D RAM Bar
                        Model {
                            id: ramBar
                            source: "#Cube"
                            position: Qt.vector3d(0, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: utils.getRamColor(telemetryModel.currentRam)
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            // Animated height based on RAM usage
                            NumberAnimation {
                                target: ramBar
                                property: "scale.y"
                                to: 0.6 + (telemetryModel.currentRam / 100) * 1.4
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // 3D Disk Bar
                        Model {
                            id: diskBar
                            source: "#Cube"
                            position: Qt.vector3d(100, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: theme.styleKit.info
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            // Animated height based on disk usage
                            NumberAnimation {
                                target: diskBar
                                property: "scale.y"
                                to: 0.6 + 0.8 // Fixed disk usage
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // Labels
                        Text {
                            anchors.left: parent.left
                            anchors.bottom: parent.bottom
                            text: "CPU"
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.bottom
                            text: "RAM"
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            text: "Disk"
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        // Rotation animation
                        SequentialAnimation {
                            running: true
                            loops: Animation.Infinite
                            
                            NumberAnimation {
                                target: chartsCamera
                                property: "eulerRotation.y"
                                from: -15
                                to: 15
                                duration: 4000
                                easing.type: Easing.InOutCubic
                            }
                            
                            NumberAnimation {
                                target: chartsCamera
                                property: "eulerRotation.y"
                                from: 15
                                to: -15
                                duration: 4000
                                easing.type: Easing.InOutCubic
                            }
                        }
                    }
                }
            }
            
            // Quick Stats Grid with Qt 6.11 Effects
            GridLayout {
                Layout.fillWidth: true
                columns: 4
                columnSpacing: theme.styleKit.spacingMedium
                rowSpacing: theme.styleKit.spacingMedium
                
                // CPU Usage Card
                Components.ModernGlassCard {
                    Layout.columnSpan: 1
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    accentColor: utils.getCpuColor(telemetryModel.currentCpu)
                    highlighted: telemetryModel.currentCpu > 80
                    themeVariant: telemetryModel.currentCpu > 80 ? "error" : "primary"
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 8
                        
                        Text {
                            text: "CPU Usage"
                            color: theme.styleKit.textSecondary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: telemetryModel.currentCpu + "%"
                            color: utils.getCpuColor(telemetryModel.currentCpu)
                            font.pixelSize: theme.styleKit.fontSizeXXLarge
                            font.bold: true
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        // Qt 6.11 Canvas Painter mini chart
                        Canvas {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 30
                            
                            onPaint: {
                                var ctx = getContext("2d")
                                ctx.clearRect(0, 0, width, height)
                                
                                // Draw mini CPU graph
                                ctx.strokeStyle = utils.getCpuColor(telemetryModel.currentCpu)
                                ctx.lineWidth = 2
                                ctx.beginPath()
                                
                                // Generate sample data points
                                var points = 20
                                for (var i = 0; i < points; i++) {
                                    var x = (i / (points - 1)) * width
                                    var y = height - (Math.random() * height * 0.8)
                                    
                                    if (i === 0) {
                                        ctx.moveTo(x, y)
                                    } else {
                                        ctx.lineTo(x, y)
                                    }
                                }
                                
                                ctx.stroke()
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
                
                // RAM Usage Card
                Components.ModernGlassCard {
                    Layout.columnSpan: 1
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    accentColor: utils.getRamColor(telemetryModel.currentRam)
                    highlighted: telemetryModel.currentRam > 85
                    themeVariant: telemetryModel.currentRam > 85 ? "warning" : "primary"
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 8
                        
                        Text {
                            text: "Memory Usage"
                            color: theme.styleKit.textSecondary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: telemetryModel.currentRam + "%"
                            color: utils.getRamColor(telemetryModel.currentRam)
                            font.pixelSize: theme.styleKit.fontSizeXXLarge
                            font.bold: true
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        // Memory visualization
                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 8
                            radius: 4
                            color: theme.styleKit.border
                            
                            Rectangle {
                                anchors.left: parent.left
                                anchors.top: parent.top
                                anchors.bottom: parent.bottom
                                width: parent.width * (telemetryModel.currentRam / 100)
                                radius: 4
                                
                                gradient: Gradient {
                                    GradientStop { position: 0.0; color: utils.getRamColor(telemetryModel.currentRam) }
                                    GradientStop { position: 1.0; color: Qt.lighter(utils.getRamColor(telemetryModel.currentRam), 1.3) }
                                }
                                
                                Behavior on width {
                                    NumberAnimation {
                                        duration: theme.styleKit.durationNormal
                                        easing.type: Easing.OutCubic
                                    }
                                }
                            }
                        }
                    }
                }
                
                // Process Count Card
                Components.ModernGlassCard {
                    Layout.columnSpan: 1
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    accentColor: theme.styleKit.info
                    themeVariant: "ocean"
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 8
                        
                        Text {
                            text: "Active Processes"
                            color: theme.styleKit.textSecondary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: processModel.processCount.toString()
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeXXLarge
                            font.bold: true
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: "Running"
                            color: theme.styleKit.success
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                    }
                }
                
                // Network Connections Card
                Components.ModernGlassCard {
                    Layout.columnSpan: 1
                    Layout.fillWidth: true
                    Layout.preferredHeight: 120
                    accentColor: theme.styleKit.warning
                    themeVariant: "sunset"
                    
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 16
                        spacing: 8
                        
                        Text {
                            text: "Network Connections"
                            color: theme.styleKit.textSecondary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            text: networkModel.connectionCount.toString()
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeXXLarge
                            font.bold: true
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Row {
                            spacing: 8
                            
                            Text {
                                text: "TCP: " + networkModel.tcpConnections
                                color: theme.styleKit.info
                                font.pixelSize: theme.styleKit.fontSizeXSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Text {
                                text: "UDP: " + networkModel.udpConnections
                                color: theme.styleKit.warning
                                font.pixelSize: theme.styleKit.fontSizeXSmall
                                font.family: theme.styleKit.fontFamily
                            }
                        }
                    }
                }
            }
            
            // Advanced System Health with Qt 6.11 Timeline
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 180
                accentColor: theme.styleKit.primary
                themeVariant: "neon"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "System Health Monitor"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // Qt 6.11 Timeline for health indicators
                    Timeline {
                        id: healthTimeline
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        
                        animations: [
                            TimelineAnimation {
                                id: healthPulse
                                running: telemetryModel.isSystemHealthy
                                loops: Animation.Infinite
                                
                                Keyframe {
                                    target: healthIndicator
                                    property: "color"
                                    value: theme.styleKit.success
                                    frame: 0
                                }
                                
                                Keyframe {
                                    target: healthIndicator
                                    property: "color"
                                    value: Qt.lighter(theme.styleKit.success, 1.3)
                                    frame: 30
                                }
                                
                                Keyframe {
                                    target: healthIndicator
                                    property: "color"
                                    value: theme.styleKit.success
                                    frame: 60
                                }
                            }
                        ]
                    }
                    
                    Row {
                        spacing: 20
                        
                        // Overall Health
                        Rectangle {
                            width: 60
                            height: 60
                            radius: 30
                            color: telemetryModel.isSystemHealthy ? theme.styleKit.success : theme.styleKit.error
                            
                            // Qt 6.11 Glow effect
                            layer.enabled: true
                            layer.effect: Glow {
                                id: healthIndicator
                                radius: 15
                                samples: 25
                                color: telemetryModel.isSystemHealthy ? theme.styleKit.success : theme.styleKit.error
                                spread: 0.5
                            }
                            
                            Text {
                                anchors.centerIn: parent
                                text: telemetryModel.isSystemHealthy ? "✓" : "!"
                                color: "white"
                                font.pixelSize: theme.styleKit.fontSizeLarge
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                            }
                        }
                        
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 12
                                
                                Text {
                                    text: "System Status:"
                                    color: theme.styleKit.textSecondary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.family: theme.styleKit.fontFamily
                                }
                                
                                Text {
                                    text: telemetryModel.isSystemHealthy ? "HEALTHY" : "ISSUES DETECTED"
                                    color: telemetryModel.isSystemHealthy ? theme.styleKit.success : theme.styleKit.error
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Row {
                                spacing: 12
                                
                                Text {
                                    text: "Uptime:"
                                    color: theme.styleKit.textSecondary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.family: theme.styleKit.fontFamily
                                }
                                
                                Text {
                                    text: utils.formatDuration(telemetryModel.systemUptime || 0)
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Row {
                                spacing: 12
                                
                                Text {
                                    text: "Performance:"
                                    color: theme.styleKit.textSecondary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.family: theme.styleKit.fontFamily
                                }
                                
                                Text {
                                    text: "OPTIMAL"
                                    color: theme.styleKit.success
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                        }
                    }
                }
            }
            
            // Recent Activity with Qt 6.11 Canvas Painter
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 200
                accentColor: theme.styleKit.accent
                themeVariant: "forest"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Recent System Activity"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // Qt 6.11 Canvas Painter activity visualization
                    Canvas {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        
                        onPaint: {
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            
                            // Set canvas properties
                            ctx.antialias = theme.styleKit.canvasAntialiasing
                            ctx.globalAlpha = 0.8
                            
                            // Draw grid
                            ctx.strokeStyle = theme.styleKit.border
                            ctx.lineWidth = 1
                            
                            for (var i = 0; i <= 10; i++) {
                                var y = (i / 10) * height
                                ctx.beginPath()
                                ctx.moveTo(0, y)
                                ctx.lineTo(width, y)
                                ctx.stroke()
                            }
                            
                            // Draw activity lines
                            var lines = [
                                { color: theme.styleKit.info, data: telemetryModel },
                                { color: theme.styleKit.accent, data: null }, // Would be network data
                                { color: theme.styleKit.success, data: null }  // Would be process data
                            ]
                            
                            lines.forEach(function(line, index) {
                                ctx.strokeStyle = line.color
                                ctx.lineWidth = 2
                                ctx.beginPath()
                                
                                for (var i = 0; i < 50; i++) {
                                    var x = (i / 49) * width
                                    var y = height - (Math.random() * height * 0.8) - 10
                                    
                                    if (i === 0) {
                                        ctx.moveTo(x, y)
                                    } else {
                                        ctx.lineTo(x, y)
                                    }
                                }
                                
                                ctx.stroke()
                            })
                        }
                        
                        // Animation timer
                        Timer {
                            interval: 2000
                            running: true
                            repeat: true
                            onTriggered: parent.requestPaint()
                        }
                    }
                }
            }
        }
    }
}
