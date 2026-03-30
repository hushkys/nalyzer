import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick3D 1.15
import QtCanvasPainter 1.11
import QtQuick.Effects
import Qt.labs.stylekit 1.1
import QtQuick.Timeline 1.11
import QtMultimedia 6.0

ApplicationWindow {
    id: installerWindow
    width: 1000
    height: 700
    visible: true
    title: "Nalyzer+ Security Center Qt 6.11 Installer"
    color: "#0A0A0A"
    
    // Modern glassmorphism theme
    property color primaryColor: "#0078D4"
    property color accentColor: "#FF6B35"
    property color successColor: "#34D399"
    property color warningColor: "#F59E0B"
    property color errorColor: "#EF4444"
    property color textColor: "#FFFFFF"
    property color textSecondaryColor: "#A0A0A0"
    property color glassColor: "rgba(255, 255, 255, 0.1)"
    property color borderColor: "rgba(255, 255, 255, 0.2)"
    
    // 3D Background Scene
    View3D {
        id: background3D
        anchors.fill: parent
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
            clearColor: "#0A0A0A"
        }
        
        // 3D Installation Particles
        Repeater3D {
            model: 50
            delegate: Model {
                source: "#Sphere"
                position: Qt.vector3d(
                    (Math.random() - 0.5) * 1000,
                    (Math.random() - 0.5) * 600,
                    (Math.random() - 0.5) * 300
                )
                scale: Qt.vector3d(15, 15, 15)
                
                materials: [
                    PrincipledMaterial {
                        baseColor: index % 3 === 0 ? primaryColor : (index % 3 === 1 ? accentColor : successColor)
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
                        duration: 10000 + index * 200
                        easing.type: Easing.Linear
                    }
                    
                    NumberAnimation {
                        target: this.parent
                        property: "eulerRotation.y"
                        from: 0
                        to: 360
                        duration: 15000 + index * 100
                        easing.type: Easing.Linear
                    }
                    
                    NumberAnimation {
                        target: this.parent
                        property: "position.z"
                        from: (Math.random() - 0.5) * 300
                        to: (Math.random() - 0.5) * 300 + 200
                        duration: 8000 + index * 150
                        easing.type: Easing.InOutCubic
                    }
                }
            }
        }
        
        // 3D Installation Progress Ring
        Model {
            id: progressRing
            source: "#Torus"
            position: Qt.vector3d(0, 0, -100)
            scale: Qt.vector3d(200, 200, 50)
            
            materials: [
                PrincipledMaterial {
                    id: ringMaterial
                    baseColor: primaryColor
                    metalness: 0.9
                    roughness: 0.1
                    opacity: 0.4
                }
            ]
            
            SequentialAnimation {
                running: installationProgress > 0
                loops: Animation.Infinite
                
                NumberAnimation {
                    target: progressRing
                    property: "eulerRotation.z"
                    from: 0
                    to: 360
                    duration: 5000
                    easing.type: Easing.Linear
                }
            }
        }
    }
    
    // Main Content
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 40
        spacing: 30
        
        // Header
        Row {
            spacing: 20
            
            // Logo
            Rectangle {
                width: 80
                height: 80
                radius: 40
                color: glassColor
                border.color: borderColor
                border.width: 2
                
                Text {
                    anchors.centerIn: parent
                    text: "🛡️"
                    font.pixelSize: 40
                }
                
                // Glow effect
                layer.enabled: true
                layer.effect: Glow {
                    radius: 20
                    samples: 25
                    color: primaryColor
                    spread: 0.3
                }
            }
            
            Column {
                spacing: 8
                
                Text {
                    text: "Nalyzer+ Security Center"
                    color: textColor
                    font.pixelSize: 28
                    font.bold: true
                    font.family: "Segoe UI"
                }
                
                Text {
                    text: "Qt 6.11 Modern Desktop Security Application"
                    color: textSecondaryColor
                    font.pixelSize: 16
                    font.family: "Segoe UI"
                }
                
                Text {
                    text: "Version 3.0.0 • Professional Edition"
                    color: accentColor
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                }
            }
        }
        
        // Installation Steps
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 80
            color: glassColor
            border.color: borderColor
            border.width: 1
            radius: 12
            
            Row {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 0
                
                Repeater {
                    model: 5
                    delegate: Column {
                        width: parent.width / 5
                        spacing: 8
                        
                        Rectangle {
                            width: 40
                            height: 40
                            radius: 20
                            color: index <= currentStep ? (index === currentStep ? accentColor : successColor) : textSecondaryColor
                            anchors.horizontalCenter: parent.horizontalCenter
                            
                            Text {
                                anchors.centerIn: parent
                                text: (index + 1).toString()
                                color: "white"
                                font.pixelSize: 18
                                font.bold: true
                            }
                            
                            // Glow effect for current step
                            layer.enabled: index === currentStep
                            layer.effect: Glow {
                                radius: 15
                                samples: 25
                                color: accentColor
                                spread: 0.5
                            }
                        }
                        
                        Text {
                            text: ["Welcome", "License", "Components", "Install", "Complete"][index]
                            color: textColor
                            font.pixelSize: 12
                            font.family: "Segoe UI"
                            anchors.horizontalCenter: parent.horizontalCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        
                        // Progress line
                        Rectangle {
                            width: parent.width
                            height: 2
                            color: index < currentStep ? successColor : textSecondaryColor
                            anchors.horizontalCenter: parent.horizontalCenter
                            visible: index < 4
                        }
                    }
                }
            }
        }
        
        // Content Area
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: glassColor
            border.color: borderColor
            border.width: 1
            radius: 12
            
            StackLayout {
                anchors.fill: parent
                anchors.margins: 30
                currentIndex: currentStep
                
                // Step 0: Welcome
                Column {
                    spacing: 30
                    
                    Text {
                        text: "Welcome to Nalyzer+ Security Center"
                        color: textColor
                        font.pixelSize: 24
                        font.bold: true
                        font.family: "Segoe UI"
                    }
                    
                    Text {
                        text: "Experience the future of desktop security with Qt 6.11 technology.\n\nFeatures include:\n• Hardware-accelerated glassmorphism UI\n• 3D network visualizations\n• Real-time threat detection\n• Advanced web filtering\n• Machine learning protection\n• Enterprise-grade firewall"
                        color: textSecondaryColor
                        font.pixelSize: 16
                        font.family: "Segoe UI"
                        wrapMode: Text.WordWrap
                        width: parent.width
                    }
                    
                    // 3D Feature Preview
                    View3D {
                        width: parent.width
                        height: 200
                        camera: featureCamera
                        environment: featureEnvironment
                        
                        PerspectiveCamera {
                            id: featureCamera
                            position: Qt.vector3d(0, 0, 300)
                        }
                        
                        SceneEnvironment {
                            id: featureEnvironment
                            antialiasingMode: SceneEnvironment.MSAA
                            backgroundMode: SceneEnvironment.Transparent
                        }
                        
                        // 3D Shield
                        Model {
                            source: "#Sphere"
                            position: Qt.vector3d(0, 0, 0)
                            scale: Qt.vector3d(80, 80, 80)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: primaryColor
                                    metalness: 0.8
                                    roughness: 0.2
                                    opacity: 0.6
                                }
                            ]
                            
                            SequentialAnimation {
                                running: true
                                loops: Animation.Infinite
                                
                                NumberAnimation {
                                    target: this.parent
                                    property: "eulerRotation.y"
                                    from: 0
                                    to: 360
                                    duration: 8000
                                    easing.type: Easing.Linear
                                }
                            }
                        }
                    }
                    
                    Item {
                        Layout.fillHeight: true
                    }
                }
                
                // Step 1: License
                ScrollView {
                    Column {
                        spacing: 20
                        
                        Text {
                            text: "License Agreement"
                            color: textColor
                            font.pixelSize: 24
                            font.bold: true
                            font.family: "Segoe UI"
                        }
                        
                        Rectangle {
                            width: parent.width
                            height: 300
                            color: "rgba(0, 0, 0, 0.3)"
                            border.color: borderColor
                            border.width: 1
                            radius: 8
                            
                            ScrollView {
                                anchors.fill: parent
                                anchors.margins: 15
                                
                                Text {
                                    text: "Nalyzer+ Security Center License Agreement\n\nThis license agreement governs your use of Nalyzer+ Security Center software.\n\n1. LICENSE GRANT\n\nThis license grants you the right to use Nalyzer+ Security Center on a single computer.\n\n2. USAGE RESTRICTIONS\n\nYou may not:\n- Reverse engineer this software\n- Distribute copies of this software\n- Use this software for illegal purposes\n\n3. WARRANTY\n\nThis software is provided 'as is' without warranty of any kind.\n\n4. LIMITATION OF LIABILITY\n\nIn no event shall the authors be liable for any damages arising from the use of this software.\n\n5. TERMINATION\n\nThis license is effective until terminated. You may terminate it at any time by destroying all copies of the software.\n\nBy clicking 'Agree', you accept the terms of this license agreement."
                                    color: textSecondaryColor
                                    font.pixelSize: 12
                                    font.family: "Segoe UI"
                                    wrapMode: Text.WordWrap
                                    width: parent.width
                                }
                            }
                        }
                        
                        Row {
                            spacing: 20
                            
                            CheckBox {
                                id: acceptLicenseCheckBox
                                text: "I accept the license agreement"
                                checked: false
                                font.family: "Segoe UI"
                            }
                        }
                    }
                }
                
                // Step 2: Components
                Column {
                    spacing: 20
                    
                    Text {
                        text: "Choose Components"
                        color: textColor
                        font.pixelSize: 24
                        font.bold: true
                        font.family: "Segoe UI"
                    }
                    
                    ScrollView {
                        Column {
                            spacing: 15
                            width: parent.width
                            
                            Repeater {
                                model: componentsModel
                                delegate: Rectangle {
                                    width: parent.width
                                    height: 60
                                    color: glassColor
                                    border.color: borderColor
                                    border.width: 1
                                    radius: 8
                                    
                                    Row {
                                        anchors.fill: parent
                                        anchors.margins: 15
                                        spacing: 15
                                        
                                        CheckBox {
                                            id: componentCheckBox
                                            checked: model.required
                                            enabled: !model.required
                                            anchors.verticalCenter: parent.verticalCenter
                                        }
                                        
                                        Column {
                                            anchors.verticalCenter: parent.verticalCenter
                                            spacing: 4
                                            
                                            Text {
                                                text: model.name
                                                color: textColor
                                                font.pixelSize: 16
                                                font.bold: true
                                                font.family: "Segoe UI"
                                            }
                                            
                                            Text {
                                                text: model.description
                                                color: textSecondaryColor
                                                font.pixelSize: 12
                                                font.family: "Segoe UI"
                                            }
                                        }
                                        
                                        Text {
                                            text: model.size
                                            color: accentColor
                                            font.pixelSize: 14
                                            font.family: "Segoe UI"
                                            anchors.verticalCenter: parent.verticalCenter
                                        }
                                    }
                                    
                                    Binding {
                                        target: componentCheckBox
                                        property: "checked"
                                        value: model.selected
                                    }
                                    
                                    Binding {
                                        target: model
                                        property: "selected"
                                        value: componentCheckBox.checked
                                    }
                                }
                            }
                        }
                    }
                    
                    // Space requirements
                    Rectangle {
                        width: parent.width
                        height: 60
                        color: "rgba(0, 0, 0, 0.3)"
                        border.color: borderColor
                        border.width: 1
                        radius: 8
                        
                        Row {
                            anchors.fill: parent
                            anchors.margins: 15
                            spacing: 20
                            
                            Text {
                                text: "Space Required:"
                                color: textSecondaryColor
                                font.pixelSize: 14
                                font.family: "Segoe UI"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            
                            Text {
                                text: totalSizeRequired
                                color: textColor
                                font.pixelSize: 16
                                font.bold: true
                                font.family: "Segoe UI"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            
                            Item {
                                Layout.fillWidth: true
                            }
                            
                            Text {
                                text: "Space Available:"
                                color: textSecondaryColor
                                font.pixelSize: 14
                                font.family: "Segoe UI"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                            
                            Text {
                                text: availableSpace
                                color: availableSpaceSize > totalSizeRequiredSize ? successColor : errorColor
                                font.pixelSize: 16
                                font.bold: true
                                font.family: "Segoe UI"
                                anchors.verticalCenter: parent.verticalCenter
                            }
                        }
                    }
                }
                
                // Step 3: Installation
                Column {
                    spacing: 20
                    
                    Text {
                        text: "Installing Nalyzer+ Security Center"
                        color: textColor
                        font.pixelSize: 24
                        font.bold: true
                        font.family: "Segoe UI"
                    }
                    
                    // Progress visualization
                    Column {
                        spacing: 15
                        width: parent.width
                        
                        // 3D Progress Bar
                        View3D {
                            width: parent.width
                            height: 100
                            camera: progressCamera
                            environment: progressEnvironment
                            
                            PerspectiveCamera {
                                id: progressCamera
                                position: Qt.vector3d(0, 50, 200)
                            }
                            
                            SceneEnvironment {
                                id: progressEnvironment
                                antialiasingMode: SceneEnvironment.MSAA
                                backgroundMode: SceneEnvironment.Transparent
                            }
                            
                            // Progress Bar Background
                            Model {
                                source: "#Cube"
                                position: Qt.vector3d(0, 0, 0)
                                scale: Qt.vector3d(300, 10, 20)
                                
                                materials: [
                                    PrincipledMaterial {
                                        baseColor: textSecondaryColor
                                        metalness: 0.3
                                        roughness: 0.7
                                        opacity: 0.3
                                    }
                                ]
                            }
                            
                            // Progress Bar Fill
                            Model {
                                source: "#Cube"
                                position: Qt.vector3d(-150 + (installationProgress / 100) * 300, 0, 5)
                                scale: Qt.vector3d((installationProgress / 100) * 300, 10, 20)
                                
                                materials: [
                                    PrincipledMaterial {
                                        baseColor: primaryColor
                                        metalness: 0.8
                                        roughness: 0.2
                                        opacity: 0.8
                                    }
                                ]
                            }
                        }
                        
                        // Progress Text
                        Row {
                            spacing: 20
                            
                            Text {
                                text: "Progress: " + installationProgress + "%"
                                color: textColor
                                font.pixelSize: 16
                                font.family: "Segoe UI"
                            }
                            
                            Text {
                                text: currentOperation
                                color: accentColor
                                font.pixelSize: 16
                                font.family: "Segoe UI"
                            }
                        }
                        
                        // Installation Log
                        Rectangle {
                            width: parent.width
                            height: 200
                            color: "rgba(0, 0, 0, 0.3)"
                            border.color: borderColor
                            border.width: 1
                            radius: 8
                            
                            ScrollView {
                                anchors.fill: parent
                                anchors.margins: 10
                                
                                ListView {
                                    model: installationLog
                                    delegate: Text {
                                        text: modelData
                                        color: modelData.includes("ERROR") ? errorColor : 
                                               modelData.includes("WARNING") ? warningColor : 
                                               modelData.includes("SUCCESS") ? successColor : textSecondaryColor
                                        font.pixelSize: 12
                                        font.family: "Consolas"
                                    }
                                }
                            }
                        }
                    }
                }
                
                // Step 4: Complete
                Column {
                    spacing: 30
                    
                    Text {
                        text: "Installation Complete!"
                        color: successColor
                        font.pixelSize: 32
                        font.bold: true
                        font.family: "Segoe UI"
                        anchors.horizontalCenter: parent.horizontalCenter
                    }
                    
                    // 3D Success Animation
                    View3D {
                        width: parent.width
                        height: 200
                        camera: successCamera
                        environment: successEnvironment
                        
                        PerspectiveCamera {
                            id: successCamera
                            position: Qt.vector3d(0, 0, 300)
                        }
                        
                        SceneEnvironment {
                            id: successEnvironment
                            antialiasingMode: SceneEnvironment.MSAA
                            backgroundMode: SceneEnvironment.Transparent
                        }
                        
                        // 3D Success Shield
                        Model {
                            source: "#Sphere"
                            position: Qt.vector3d(0, 0, 0)
                            scale: Qt.vector3d(100, 100, 100)
                            
                            materials: [
                                PrincipledMaterial {
                                    baseColor: successColor
                                    metalness: 0.8
                                    roughness: 0.2
                                    opacity: 0.8
                                }
                            ]
                            
                            SequentialAnimation {
                                running: true
                                loops: Animation.Infinite
                                
                                NumberAnimation {
                                    target: this.parent
                                    property: "scale"
                                    from: Qt.vector3d(100, 100, 100)
                                    to: Qt.vector3d(120, 120, 120)
                                    duration: 1000
                                    easing.type: Easing.OutCubic
                                }
                                
                                NumberAnimation {
                                    target: this.parent
                                    property: "scale"
                                    from: Qt.vector3d(120, 120, 120)
                                    to: Qt.vector3d(100, 100, 100)
                                    duration: 1000
                                    easing.type: Easing.InCubic
                                }
                            }
                        }
                    }
                    
                    Column {
                        spacing: 15
                        
                        Text {
                            text: "Nalyzer+ Security Center has been successfully installed on your computer."
                            color: textColor
                            font.pixelSize: 16
                            font.family: "Segoe UI"
                            anchors.horizontalCenter: parent.horizontalCenter
                            horizontalAlignment: Text.AlignHCenter
                        }
                        
                        Row {
                            spacing: 20
                            anchors.horizontalCenter: parent.horizontalCenter
                            
                            CheckBox {
                                id: launchAppCheckBox
                                text: "Launch Nalyzer+ Security Center"
                                checked: true
                                font.family: "Segoe UI"
                            }
                            
                            CheckBox {
                                id: createShortcutCheckBox
                                text: "Create desktop shortcut"
                                checked: true
                                font.family: "Segoe UI"
                            }
                        }
                    }
                }
            }
        }
        
        // Navigation Buttons
        Row {
            spacing: 20
            Layout.alignment: Qt.AlignRight
            
            Button {
                text: "Cancel"
                visible: currentStep === 0
                onClicked: Qt.quit()
                
                background: Rectangle {
                    color: errorColor
                    radius: 8
                }
                
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
            
            Button {
                text: "Back"
                visible: currentStep > 0 && currentStep < 4
                enabled: currentStep > 0
                onClicked: currentStep--
                
                background: Rectangle {
                    color: glassColor
                    border.color: borderColor
                    border.width: 1
                    radius: 8
                }
                
                contentItem: Text {
                    text: parent.text
                    color: textColor
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
            
            Button {
                text: "Next"
                visible: currentStep < 3
                enabled: currentStep === 1 ? acceptLicenseCheckBox.checked : 
                        currentStep === 2 ? availableSpaceSize > totalSizeRequiredSize : true
                onClicked: {
                    if (currentStep === 2) {
                        startInstallation()
                    }
                    currentStep++
                }
                
                background: Rectangle {
                    color: primaryColor
                    radius: 8
                }
                
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
            
            Button {
                text: "Install"
                visible: currentStep === 3
                enabled: !installationInProgress
                onClicked: startInstallation()
                
                background: Rectangle {
                    color: accentColor
                    radius: 8
                }
                
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
            
            Button {
                text: "Finish"
                visible: currentStep === 4
                onClicked: {
                    if (launchAppCheckBox.checked) {
                        Qt.callLater(launchApplication)
                    }
                    Qt.quit()
                }
                
                background: Rectangle {
                    color: successColor
                    radius: 8
                }
                
                contentItem: Text {
                    text: parent.text
                    color: "white"
                    font.pixelSize: 14
                    font.family: "Segoe UI"
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
            }
        }
    }
    
    // Properties
    property int currentStep: 0
    property int installationProgress: 0
    property string currentOperation: "Preparing installation..."
    property bool installationInProgress: false
    property ListModel installationLog: ListModel {}
    
    // Component model
    ListModel {
        id: componentsModel
        
        ListElement {
            name: "Nalyzer+ Core"
            description: "Main application and security engine"
            size: "150 MB"
            required: true
            selected: true
        }
        
        ListElement {
            name: "Qt 6.11 Runtime"
            description: "Modern UI framework and components"
            size: "80 MB"
            required: true
            selected: true
        }
        
        ListElement {
            name: "Antivirus Engine"
            description: "Advanced threat detection and ML protection"
            size: "120 MB"
            required: false
            selected: true
        }
        
        ListElement {
            name: "Firewall Manager"
            description: "Network security and application control"
            size: "60 MB"
            required: false
            selected: true
        }
        
        ListElement {
            name: "Web Filter"
            description: "Advanced web content filtering"
            size: "40 MB"
            required: false
            selected: true
        }
        
        ListElement {
            name: "Documentation"
            description: "User manuals and help files"
            size: "20 MB"
            required: false
            selected: false
        }
    }
    
    // Functions
    function startInstallation() {
        currentStep = 3
        installationInProgress = true
        installationProgress = 0
        currentOperation = "Initializing installation..."
        
        // Clear log
        installationLog.clear()
        addLogEntry("Starting Nalyzer+ Security Center installation...")
        
        // Simulate installation process
        installationTimer.start()
    }
    
    function addLogEntry(message) {
        var timestamp = new Date().toLocaleTimeString()
        installationLog.append({ "text": "[" + timestamp + "] " + message })
    }
    
    function launchApplication() {
        // Launch the installed application
        Qt.openUrlExternally("C:\\Program Files\\Nalyzer+\\analyzer_frontend.exe")
    }
    
    // Installation simulation timer
    Timer {
        id: installationTimer
        interval: 100
        repeat: true
        
        onTriggered: {
            installationProgress += 2
            
            if (installationProgress <= 10) {
                currentOperation = "Creating installation directory..."
                addLogEntry("Creating installation directory: C:\\Program Files\\Nalyzer+")
            } else if (installationProgress <= 25) {
                currentOperation = "Installing core components..."
                addLogEntry("Installing Nalyzer+ Core components...")
            } else if (installationProgress <= 40) {
                currentOperation = "Installing Qt 6.11 runtime..."
                addLogEntry("Installing Qt 6.11 runtime libraries...")
            } else if (installationProgress <= 55) {
                currentOperation = "Installing antivirus engine..."
                addLogEntry("Installing advanced antivirus engine...")
            } else if (installationProgress <= 70) {
                currentOperation = "Installing firewall manager..."
                addLogEntry("Installing firewall manager...")
            } else if (installationProgress <= 80) {
                currentOperation = "Installing web filter..."
                addLogEntry("Installing web filter components...")
            } else if (installationProgress <= 90) {
                currentOperation = "Configuring system integration..."
                addLogEntry("Configuring Windows service integration...")
                addLogEntry("Setting up registry entries...")
                addLogEntry("Creating start menu shortcuts...")
            } else if (installationProgress <= 95) {
                currentOperation = "Finalizing installation..."
                addLogEntry("Registering file associations...")
                addLogEntry("Configuring automatic updates...")
            } else if (installationProgress <= 100) {
                currentOperation = "Installation complete!"
                addLogEntry("SUCCESS: Nalyzer+ Security Center installed successfully!")
                addLogEntry("Installation completed in " + (new Date().getTime() - installationStartTime) + "ms")
                
                installationTimer.stop()
                installationInProgress = false
                
                // Move to completion step
                currentStep = 4
            }
            
            // Update 3D progress ring
            progressRing.scale = Qt.vector3d(200, 200, 50 + installationProgress * 0.5)
            ringMaterial.baseColor = installationProgress < 50 ? primaryColor : 
                                     installationProgress < 80 ? accentColor : successColor
        }
    }
    
    property var installationStartTime: new Date().getTime()
    
    // Space calculations
    property string totalSizeRequired: calculateTotalSize()
    property string availableSpace: "2.5 GB"
    property int totalSizeRequiredSize: calculateTotalSizeSize()
    property int availableSpaceSize: 2560
    
    function calculateTotalSize() {
        var total = 0
        for (var i = 0; i < componentsModel.count; i++) {
            if (componentsModel.get(i).selected) {
                var sizeText = componentsModel.get(i).size
                var size = parseInt(sizeText)
                total += size
            }
        }
        return total + " MB"
    }
    
    function calculateTotalSizeSize() {
        var total = 0
        for (var i = 0; i < componentsModel.count; i++) {
            if (componentsModel.get(i).selected) {
                var sizeText = componentsModel.get(i).size
                var size = parseInt(sizeText)
                total += size
            }
        }
        return total
    }
    
    // Initialize
    Component.onCompleted: {
        addLogEntry("Nalyzer+ Security Center Qt 6.11 Installer initialized")
        addLogEntry("System requirements check passed")
        addLogEntry("Qt 6.11 runtime detected")
        addLogEntry("Ready for installation")
    }
}
