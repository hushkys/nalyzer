import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtGraphs 1.6
import QtQuick3D 1.15
import QtCanvasPainter 1.11
import QtQuick.Effects
import Qt.labs.stylekit 1.1
import QtQuick.Timeline 1.11
import QtMultimedia 6.0

import "../components" as Components
import "../styles" as Styles

Rectangle {
    id: root
    color: "transparent"
    
    // 3D Background Scene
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
        
        // 3D Virus Particles
        Model {
            id: virusParticles
            source: "#Sphere"
            position: Qt.vector3d(0, 0, -200)
            scale: Qt.vector3d(100, 100, 100)
            
            materials: [
                PrincipledMaterial {
                    id: virusMaterial
                    baseColor: theme.styleKit.error
                    metalness: 0.8
                    roughness: 0.2
                    opacity: 0.3
                }
            ]
            
            SequentialAnimation {
                running: true
                loops: Animation.Infinite
                
                NumberAnimation {
                    target: virusParticles
                    property: "eulerRotation.y"
                    from: 0
                    to: 360
                    duration: 8000
                    easing.type: Easing.Linear
                }
                
                NumberAnimation {
                    target: virusParticles
                    property: "eulerRotation.x"
                    from: 0
                    to: 360
                    duration: 12000
                    easing.type: Easing.Linear
                }
            }
        }
        
        // 3D Shield Protection
        Model {
            id: shieldModel
            source: "#Cube"
            position: Qt.vector3d(0, 0, -300)
            scale: Qt.vector3d(200, 200, 10)
            
            materials: [
                PrincipledMaterial {
                    id: shieldMaterial
                    baseColor: theme.styleKit.success
                    metalness: 0.9
                    roughness: 0.1
                    opacity: 0.2
                }
            ]
            
            SequentialAnimation {
                running: true
                loops: Animation.Infinite
                
                NumberAnimation {
                    target: shieldModel
                    property: "eulerRotation.z"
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
            
            // Advanced Antivirus Header
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 120
                accentColor: theme.styleKit.error
                themeVariant: "cyberpunk"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 12
                    
                    Text {
                        text: "Advanced Antivirus Center"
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
                            color: advancedAntivirusEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                            anchors.verticalCenter: parent.verticalCenter
                            
                            layer.enabled: true
                            layer.effect: Glow {
                                radius: 8
                                samples: 17
                                color: advancedAntivirusEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                                spread: 0.5
                            }
                        }
                        
                        Text {
                            text: advancedAntivirusEngine.isRunning ? "Real-time Protection Active • ML & Sandbox Enabled" : "Protection Disabled"
                            color: advancedAntivirusEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                            font.pixelSize: theme.styleKit.fontSizeMedium
                            font.family: theme.styleKit.fontFamily
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }
                }
                
                // Qt Canvas Painter Virus Visualization
                Canvas {
                    anchors.fill: parent
                    anchors.margins: 1
                    radius: parent.radius - 1
                    
                    onPaint: {
                        var ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        
                        ctx.antialias = theme.styleKit.canvasAntialiasing
                        ctx.globalAlpha = 0.3
                        
                        // Animated virus patterns
                        var time = new Date().getTime() / 1000
                        for (var i = 0; i < 20; i++) {
                            var x = (Math.sin(time + i) + 1) * width / 2
                            var y = (Math.cos(time * 0.7 + i) + 1) * height / 2
                            var radius = 5 + Math.sin(time + i) * 3
                            
                            ctx.beginPath()
                            ctx.arc(x, y, radius, 0, Math.PI * 2)
                            ctx.fillStyle = advancedAntivirusEngine.isRunning ? theme.styleKit.success : theme.styleKit.error
                            ctx.fill()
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
            
            // Real-time Protection Controls
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 100
                accentColor: theme.styleKit.primary
                themeVariant: "neon"
                
                GridLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    columns: 4
                    columnSpacing: theme.styleKit.spacingMedium
                    rowSpacing: theme.styleKit.spacingMedium
                    
                    Components.ModernGlassButton {
                        Layout.columnSpan: 1
                        Layout.fillWidth: true
                        text: advancedAntivirusEngine.realTimeScanning ? "Stop Real-time" : "Start Real-time"
                        icon: advancedAntivirusEngine.realTimeScanning ? "⏸" : "▶"
                        accent: advancedAntivirusEngine.realTimeScanning ? theme.styleKit.error : theme.styleKit.success
                        highlighted: advancedAntivirusEngine.realTimeScanning
                        
                        onClicked: {
                            if (advancedAntivirusEngine.realTimeScanning) {
                                advancedAntivirusEngine.stopRealTimeProtection()
                            } else {
                                advancedAntivirusEngine.startRealTimeProtection()
                            }
                        }
                    }
                    
                    Components.ModernGlassButton {
                        Layout.columnSpan: 1
                        Layout.fillWidth: true
                        text: "Quick Scan"
                        icon: "🔍"
                        accent: theme.styleKit.info
                        
                        onClicked: {
                            advancedAntivirusEngine.performQuickScan()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        Layout.columnSpan: 1
                        Layout.fillWidth: true
                        text: "Deep Scan"
                        icon: "🔬"
                        accent: theme.styleKit.warning
                        
                        onClicked: {
                            advancedAntivirusEngine.performDeepScan()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        Layout.columnSpan: 1
                        Layout.fillWidth: true
                        text: "Custom Scan"
                        icon: "⚙"
                        accent: theme.styleKit.accent
                        
                        onClicked: {
                            scanDialog.open()
                        }
                    }
                }
            }
            
            // ML & Sandbox Status
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 140
                accentColor: theme.styleKit.accent
                themeVariant: "aurora"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Advanced Protection Features"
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
                        
                        // ML Engine Status
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: advancedAntivirusEngine.mlEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Machine Learning"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "TensorFlow Lite • Neural Networks"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: advancedAntivirusEngine.mlEnabled ? "Disable" : "Enable"
                                icon: advancedAntivirusEngine.mlEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: advancedAntivirusEngine.mlEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    advancedAntivirusEngine.enableMl(!advancedAntivirusEngine.mlEnabled)
                                }
                            }
                        }
                        
                        // Sandbox Status
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: advancedAntivirusEngine.sandboxEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Sandbox Analysis"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "Isolated Environment • Behavior Analysis"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: advancedAntivirusEngine.sandboxEnabled ? "Disable" : "Enable"
                                icon: advancedAntivirusEngine.sandboxEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: advancedAntivirusEngine.sandboxEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    advancedAntivirusEngine.enableSandbox(!advancedAntivirusEngine.sandboxEnabled)
                                }
                            }
                        }
                        
                        // Cloud Reputation
                        Column {
                            spacing: 8
                            
                            Row {
                                spacing: 8
                                
                                Rectangle {
                                    width: 10
                                    height: 10
                                    radius: 5
                                    color: advancedAntivirusEngine.cloudEnabled ? theme.styleKit.success : theme.styleKit.error
                                    anchors.verticalCenter: parent.verticalCenter
                                }
                                
                                Text {
                                    text: "Cloud Reputation"
                                    color: theme.styleKit.textPrimary
                                    font.pixelSize: theme.styleKit.fontSizeMedium
                                    font.bold: true
                                    font.family: theme.styleKit.fontFamily
                                }
                            }
                            
                            Text {
                                text: "VirusTotal API • Real-time Updates"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeSmall
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Components.ModernGlassButton {
                                text: advancedAntivirusEngine.cloudEnabled ? "Disable" : "Enable"
                                icon: advancedAntivirusEngine.cloudEnabled ? "🔓" : "🔒"
                                flat: true
                                accent: advancedAntivirusEngine.cloudEnabled ? theme.styleKit.error : theme.styleKit.success
                                
                                onClicked: {
                                    advancedAntivirusEngine.enableCloud(!advancedAntivirusEngine.cloudEnabled)
                                }
                            }
                        }
                    }
                }
            }
            
            // Real-time Statistics with 3D Charts
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 300
                accentColor: theme.styleKit.primary
                themeVariant: "ocean"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Real-time Protection Statistics"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // 3D Statistics Visualization
                    View3D {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        camera: statsCamera
                        environment: statsEnvironment
                        
                        PerspectiveCamera {
                            id: statsCamera
                            position: Qt.vector3d(0, 100, 400)
                        }
                        
                        SceneEnvironment {
                            id: statsEnvironment
                            antialiasingMode: SceneEnvironment.MSAA
                            backgroundMode: SceneEnvironment.Transparent
                        }
                        
                        // Files Scanned Bar
                        Model {
                            id: filesScannedBar
                            source: "#Cube"
                            position: Qt.vector3d(-150, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: theme.styleKit.info
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            NumberAnimation {
                                target: filesScannedBar
                                property: "scale.y"
                                to: 0.6 + (advancedAntivirusEngine.filesScanned / 10000) * 1.4
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // Threats Detected Bar
                        Model {
                            id: threatsBar
                            source: "#Cube"
                            position: Qt.vector3d(0, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: theme.styleKit.error
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            NumberAnimation {
                                target: threatsBar
                                property: "scale.y"
                                to: 0.6 + (advancedAntivirusEngine.threatsDetected / 100) * 1.4
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // Scan Rate Bar
                        Model {
                            id: scanRateBar
                            source: "#Cube"
                            position: Qt.vector3d(150, 0, 0)
                            scale: Qt.vector3d(20, 60, 20)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: theme.styleKit.success
                                    metalness: 0.3
                                    roughness: 0.7
                                }
                            ]
                            
                            NumberAnimation {
                                target: scanRateBar
                                property: "scale.y"
                                to: 0.6 + (advancedAntivirusEngine.scanRate / 1000) * 1.4
                                duration: 500
                                easing.type: Easing.OutCubic
                            }
                        }
                        
                        // Labels
                        Text {
                            anchors.left: parent.left
                            anchors.bottom: parent.bottom
                            text: "Files Scanned: " + advancedAntivirusEngine.filesScanned
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.bottom: parent.bottom
                            text: "Threats: " + advancedAntivirusEngine.threatsDetected
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        Text {
                            anchors.right: parent.right
                            anchors.bottom: parent.bottom
                            text: "Rate: " + advancedAntivirusEngine.scanRate.toFixed(1) + "/s"
                            color: theme.styleKit.textPrimary
                            font.pixelSize: theme.styleKit.fontSizeSmall
                            font.family: theme.styleKit.fontFamily
                        }
                        
                        // Rotation animation
                        SequentialAnimation {
                            running: true
                            loops: Animation.Infinite
                            
                            NumberAnimation {
                                target: statsCamera
                                property: "eulerRotation.y"
                                from: -10
                                to: 10
                                duration: 3000
                                easing.type: Easing.InOutCubic
                            }
                            
                            NumberAnimation {
                                target: statsCamera
                                property: "eulerRotation.y"
                                from: 10
                                to: -10
                                duration: 3000
                                easing.type: Easing.InOutCubic
                            }
                        }
                    }
                }
            }
            
            // Recent Threats with Canvas Painter
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 250
                accentColor: theme.styleKit.error
                themeVariant: "sunset"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Recent Threats Detected"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    // Qt Canvas Painter Threat Visualization
                    Canvas {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        
                        onPaint: {
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            
                            ctx.antialias = theme.styleKit.canvasAntialiasing
                            ctx.globalAlpha = 0.8
                            
                            // Draw threat timeline
                            var threats = advancedAntivirusEngine.getRecentThreats(20)
                            var barWidth = width / threats.length
                            
                            for (var i = 0; i < threats.length; i++) {
                                var threat = threats[i]
                                var x = i * barWidth
                                var barHeight = threat.severity / 10 * height
                                
                                // Color based on severity
                                if (threat.severity >= 8) {
                                    ctx.fillStyle = theme.styleKit.error
                                } else if (threat.severity >= 5) {
                                    ctx.fillStyle = theme.styleKit.warning
                                } else {
                                    ctx.fillStyle = theme.styleKit.info
                                }
                                
                                ctx.fillRect(x, height - barHeight, barWidth - 2, barHeight)
                                
                                // Add glow effect for high severity
                                if (threat.severity >= 8) {
                                    ctx.shadowColor = theme.styleKit.error
                                    ctx.shadowBlur = 10
                                    ctx.fillRect(x, height - barHeight, barWidth - 2, barHeight)
                                    ctx.shadowBlur = 0
                                }
                            }
                        }
                        
                        Timer {
                            interval: 2000
                            running: true
                            repeat: true
                            onTriggered: parent.requestPaint()
                        }
                    }
                }
            }
            
            // Quarantine Management
            Components.ModernGlassCard {
                Layout.fillWidth: true
                Layout.preferredHeight: 180
                accentColor: theme.styleKit.warning
                themeVariant: "forest"
                
                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16
                    
                    Text {
                        text: "Quarantine Management"
                        color: theme.styleKit.textPrimary
                        font.pixelSize: theme.styleKit.fontSizeXLarge
                        font.bold: true
                        font.family: theme.styleKit.fontFamily
                    }
                    
                    Row {
                        spacing: 16
                        
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Quarantined Files"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Text {
                                text: advancedAntivirusEngine.quarantinedFiles.length.toString()
                                color: theme.styleKit.warning
                                font.pixelSize: theme.styleKit.fontSizeXXLarge
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                            }
                        }
                        
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Total Size"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Text {
                                text: utils.formatFileSize(advancedAntivirusEngine.quarantineSize)
                                color: theme.styleKit.info
                                font.pixelSize: theme.styleKit.fontSizeXXLarge
                                font.bold: true
                                font.family: theme.styleKit.fontFamily
                            }
                        }
                        
                        Column {
                            spacing: 8
                            
                            Text {
                                text: "Last Action"
                                color: theme.styleKit.textSecondary
                                font.pixelSize: theme.styleKit.fontSizeMedium
                                font.family: theme.styleKit.fontFamily
                            }
                            
                            Text {
                                text: advancedAntivirusEngine.lastQuarantineAction
                                color: theme.styleKit.textPrimary
                                font.pixelSize: theme.styleKit.fontSizeLarge
                                font.family: theme.styleKit.fontFamily
                            }
                        }
                        
                        Components.ModernGlassButton {
                            text: "Manage"
                            icon: "🔒"
                            accent: theme.styleKit.warning
                            
                            onClicked: {
                                quarantineDialog.open()
                            }
                        }
                    }
                }
            }
        }
    }
    
    // Custom Scan Dialog
    Dialog {
        id: scanDialog
        title: "Custom Scan Configuration"
        width: 600
        height: 400
        
        Components.ModernGlassCard {
            anchors.fill: parent
            accentColor: theme.styleKit.primary
            themeVariant: "ocean"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16
                
                Text {
                    text: "Configure Custom Scan"
                    color: theme.styleKit.textPrimary
                    font.pixelSize: theme.styleKit.fontSizeXLarge
                    font.bold: true
                    font.family: theme.styleKit.fontFamily
                }
                
                TextField {
                    id: scanPathField
                    Layout.fillWidth: true
                    placeholderText: "Enter scan path (e.g., C:\\Users\\Public)"
                    color: theme.styleKit.textPrimary
                    font.family: theme.styleKit.fontFamily
                }
                
                CheckBox {
                    id: recursiveCheckBox
                    text: "Scan subdirectories recursively"
                    checked: true
                    font.family: theme.styleKit.fontFamily
                }
                
                CheckBox {
                    id: heuristicsCheckBox
                    text: "Enable heuristics analysis"
                    checked: true
                    font.family: theme.styleKit.fontFamily
                }
                
                CheckBox {
                    id: mlCheckBox
                    text: "Enable ML analysis"
                    checked: true
                    font.family: theme.styleKit.fontFamily
                }
                
                CheckBox {
                    id: sandboxCheckBox
                    text: "Enable sandbox analysis"
                    checked: true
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
                            scanDialog.close()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        text: "Start Scan"
                        icon: "🔍"
                        accent: theme.styleKit.success
                        
                        onClicked: {
                            advancedAntivirusEngine.performCustomScan([scanPathField.text])
                            scanDialog.close()
                        }
                    }
                }
            }
        }
    }
    
    // Quarantine Management Dialog
    Dialog {
        id: quarantineDialog
        title: "Quarantine Management"
        width: 800
        height: 600
        
        Components.ModernGlassCard {
            anchors.fill: parent
            accentColor: theme.styleKit.warning
            themeVariant: "forest"
            
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 16
                
                Text {
                    text: "Quarantined Files"
                    color: theme.styleKit.textPrimary
                    font.pixelSize: theme.styleKit.fontSizeXLarge
                    font.bold: true
                    font.family: theme.styleKit.fontFamily
                }
                
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    
                    ListView {
                        model: advancedAntivirusEngine.quarantinedFiles
                        delegate: Components.ModernGlassCard {
                            width: ListView.view.width
                            height: 80
                            accentColor: theme.styleKit.warning
                            themeVariant: "forest"
                            flat: true
                            
                            Row {
                                anchors.fill: parent
                                anchors.margins: 16
                                spacing: 16
                                
                                Column {
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: 4
                                    
                                    Text {
                                        text: modelData.fileName
                                        color: theme.styleKit.textPrimary
                                        font.pixelSize: theme.styleKit.fontSizeMedium
                                        font.bold: true
                                        font.family: theme.styleKit.fontFamily
                                    }
                                    
                                    Text {
                                        text: modelData.threatType + " • " + modelData.quarantineDate
                                        color: theme.styleKit.textSecondary
                                        font.pixelSize: theme.styleKit.fontSizeSmall
                                        font.family: theme.styleKit.fontFamily
                                    }
                                }
                                
                                Column {
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: 4
                                    
                                    Text {
                                        text: utils.formatFileSize(modelData.fileSize)
                                        color: theme.styleKit.info
                                        font.pixelSize: theme.styleKit.fontSizeMedium
                                        font.family: theme.styleKit.fontFamily
                                    }
                                    
                                    Text {
                                        text: "Risk: " + modelData.riskLevel
                                        color: modelData.riskLevel === "High" ? theme.styleKit.error : theme.styleKit.warning
                                        font.pixelSize: theme.styleKit.fontSizeSmall
                                        font.family: theme.styleKit.fontFamily
                                    }
                                }
                                
                                Item {
                                    Layout.fillWidth: true
                                }
                                
                                Column {
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: 8
                                    
                                    Components.ModernGlassButton {
                                        text: "Restore"
                                        icon: "↩"
                                        flat: true
                                        accent: theme.styleKit.success
                                        
                                        onClicked: {
                                            advancedAntivirusEngine.restoreFromQuarantine(modelData.fileId)
                                        }
                                    }
                                    
                                    Components.ModernGlassButton {
                                        text: "Delete"
                                        icon: "🗑"
                                        flat: true
                                        accent: theme.styleKit.error
                                        
                                        onClicked: {
                                            advancedAntivirusEngine.deleteFromQuarantine(modelData.fileId)
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                
                Row {
                    Layout.alignment: Qt.AlignRight
                    spacing: 16
                    
                    Components.ModernGlassButton {
                        text: "Clear All"
                        icon: "🗑"
                        accent: theme.styleKit.error
                        
                        onClicked: {
                            advancedAntivirusEngine.clearQuarantine()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        text: "Export List"
                        icon: "📄"
                        accent: theme.styleKit.info
                        
                        onClicked: {
                            advancedAntivirusEngine.exportQuarantineList()
                        }
                    }
                    
                    Components.ModernGlassButton {
                        text: "Close"
                        icon: "❌"
                        flat: true
                        accent: theme.styleKit.primary
                        
                        onClicked: {
                            quarantineDialog.close()
                        }
                    }
                }
            }
        }
    }
}
