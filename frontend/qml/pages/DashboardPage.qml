import QtQuick 2.15
import QtQuick.Controls 2.15

Item {
    id: root

    // ── Live data ─────────────────────────────────────────────────────────
    property real cpu:      0
    property real ram:      0
    property real disk:     0
    property int  procs:    0
    property int  conns:    0
    property real netIn:    0
    property real netOut:   0
    property int  threats:  0
    property string secStatus: "Secure"

    // CPU history for sparkline (last 30 samples)
    property var cpuHistory: []
    property var ramHistory: []

    // Drag-drop widget order
    property var widgetOrder: [0, 1, 2, 3]
    property int dragIndex: -1

    function fetchData() {
        var xhr = new XMLHttpRequest()
        xhr.open("GET", "http://localhost:8080/api/monitoring/detailed")
        xhr.onreadystatechange = function() {
            if (xhr.readyState === 4 && xhr.status === 200) {
                try {
                    var d = JSON.parse(xhr.responseText)
                    cpu  = d.cpuUsage        || 0
                    ram  = d.ramUsage        || 0
                    disk = d.diskUsage       || 0
                    procs = d.runningProcessesCount || 0
                    conns = d.activeSocketsCount    || 0
                    netIn  = d.netBytesRecv  || 0
                    netOut = d.netBytesSent  || 0
                    threats = d.threatCount  || 0
                    secStatus = threats > 0 ? "Threats Detected" : "Secure"

                    // Update history
                    var ch = cpuHistory.slice()
                    ch.push(cpu)
                    if (ch.length > 30) ch.shift()
                    cpuHistory = ch

                    var rh = ramHistory.slice()
                    rh.push(ram)
                    if (rh.length > 30) rh.shift()
                    ramHistory = rh

                    cpuChart.requestPaint()
                    ramChart.requestPaint()
                } catch(e) { console.warn("Dashboard parse error:", e) }
            }
        }
        xhr.send()
    }

    function fmtBytes(b) {
        if (b > 1073741824) return (b/1073741824).toFixed(1) + " GB/s"
        if (b > 1048576)    return (b/1048576).toFixed(1) + " MB/s"
        if (b > 1024)       return (b/1024).toFixed(1) + " KB/s"
        return b + " B/s"
    }

    Timer { interval: 2000; running: true; repeat: true; onTriggered: fetchData() }
    Component.onCompleted: fetchData()

    // ── Layout ────────────────────────────────────────────────────────────
    Flickable {
        anchors.fill: parent
        contentHeight: mainCol.height + 20
        clip: true

        Column {
            id: mainCol
            width: parent.width
            spacing: 16

            // ── Security status banner ────────────────────────────────────
            Rectangle {
                width: parent.width
                height: 72
                radius: 16
                color: threats > 0 ? "#ef444418" : "#10b98118"
                border.color: threats > 0 ? "#ef444440" : "#10b98140"
                border.width: 1

                // Shimmer
                Rectangle {
                    width: parent.width * 0.4; height: parent.height
                    radius: parent.radius
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: "transparent" }
                        GradientStop { position: 0.5; color: threats > 0 ? "#ef444408" : "#10b98108" }
                        GradientStop { position: 1; color: "transparent" }
                    }
                    SequentialAnimation on x {
                        loops: Animation.Infinite
                        NumberAnimation { from: -parent.parent.width*0.4; to: parent.parent.width; duration: 3000; easing.type: Easing.InOutSine }
                        PauseAnimation { duration: 2000 }
                    }
                }

                Row {
                    anchors.left: parent.left
                    anchors.leftMargin: 24
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 16

                    Rectangle {
                        width: 40; height: 40; radius: 12
                        color: threats > 0 ? "#ef444430" : "#10b98130"
                        Text {
                            anchors.centerIn: parent
                            text: threats > 0 ? "!" : "S"
                            color: threats > 0 ? "#ef4444" : "#10b981"
                            font.pixelSize: 18
                            font.bold: true
                            font.family: "Ubuntu"
                        }
                    }

                    Column {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 2
                        Text {
                            text: secStatus
                            color: threats > 0 ? "#ef4444" : "#10b981"
                            font.pixelSize: 16
                            font.bold: true
                            font.family: "Ubuntu"
                        }
                        Text {
                            text: threats > 0
                                ? threats + " active threat(s) require attention"
                                : "All systems protected — no threats detected"
                            color: "#94a3b8"
                            font.pixelSize: 12
                            font.family: "Ubuntu"
                        }
                    }
                }

                // Right side: quick stats
                Row {
                    anchors.right: parent.right
                    anchors.rightMargin: 24
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 24

                    Repeater {
                        model: [
                            { label: "Processes", value: procs },
                            { label: "Connections", value: conns },
                            { label: "Threats", value: threats }
                        ]
                        delegate: Column {
                            spacing: 2
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.value
                                color: "#f1f5f9"
                                font.pixelSize: 18
                                font.bold: true
                                font.family: "Ubuntu"
                            }
                            Text {
                                anchors.horizontalCenter: parent.horizontalCenter
                                text: modelData.label
                                color: "#64748b"
                                font.pixelSize: 10
                                font.family: "Ubuntu"
                            }
                        }
                    }
                }
            }

            // ── Stat cards row ────────────────────────────────────────────
            Row {
                width: parent.width
                spacing: 12

                Repeater {
                    model: [
                        { label: "CPU Usage",    value: cpu,  unit: "%", color: "#7c3aed", hist: "cpu"  },
                        { label: "Memory",       value: ram,  unit: "%", color: "#06b6d4", hist: "ram"  },
                        { label: "Disk",         value: disk, unit: "%", color: "#10b981", hist: "disk" },
                        { label: "Net In",       value: netIn,  unit: "", color: "#f59e0b", hist: "net" },
                        { label: "Net Out",      value: netOut, unit: "", color: "#ec4899", hist: "net2"}
                    ]
                    delegate: StatCard {
                        width: (parent.width - 48) / 5
                        label: modelData.label
                        value: modelData.unit === "" ? fmtBytes(modelData.value) : modelData.value.toFixed(1) + modelData.unit
                        progress: modelData.unit === "" ? 0 : modelData.value / 100
                        accentColor: modelData.color
                        history: modelData.hist === "cpu" ? cpuHistory : (modelData.hist === "ram" ? ramHistory : [])
                    }
                }
            }

            // ── Charts row ────────────────────────────────────────────────
            Row {
                width: parent.width
                spacing: 12

                // CPU chart
                GlassCard {
                    width: (parent.width - 12) / 2
                    height: 220
                    title: "CPU Usage — 60s"
                    accentColor: "#7c3aed"

                    Canvas {
                        id: cpuChart
                        anchors.fill: parent
                        anchors.margins: 16
                        anchors.topMargin: 40

                        onPaint: {
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            if (cpuHistory.length < 2) return

                            var pts = cpuHistory
                            var w = width, h = height
                            var step = w / (pts.length - 1)

                            // Grid lines
                            ctx.strokeStyle = "#ffffff0a"
                            ctx.lineWidth = 1
                            for (var g = 0; g <= 4; g++) {
                                var gy = h - (g / 4) * h
                                ctx.beginPath(); ctx.moveTo(0, gy); ctx.lineTo(w, gy); ctx.stroke()
                            }

                            // Fill gradient
                            var grad = ctx.createLinearGradient(0, 0, 0, h)
                            grad.addColorStop(0, "#7c3aed50")
                            grad.addColorStop(1, "#7c3aed00")
                            ctx.fillStyle = grad
                            ctx.beginPath()
                            ctx.moveTo(0, h)
                            for (var i = 0; i < pts.length; i++) {
                                var px = i * step
                                var py = h - (pts[i] / 100) * h
                                if (i === 0) ctx.lineTo(px, py)
                                else {
                                    var cpx = px - step * 0.4
                                    var ppx = (i-1) * step
                                    var ppy = h - (pts[i-1] / 100) * h
                                    ctx.bezierCurveTo(ppx + step*0.4, ppy, cpx, py, px, py)
                                }
                            }
                            ctx.lineTo(w, h); ctx.closePath(); ctx.fill()

                            // Line
                            ctx.strokeStyle = "#a78bfa"
                            ctx.lineWidth = 2
                            ctx.shadowColor = "#7c3aed"
                            ctx.shadowBlur = 8
                            ctx.beginPath()
                            for (var j = 0; j < pts.length; j++) {
                                var lx = j * step
                                var ly = h - (pts[j] / 100) * h
                                if (j === 0) ctx.moveTo(lx, ly)
                                else {
                                    var lcpx = lx - step * 0.4
                                    var lpx = (j-1) * step
                                    var lpy = h - (pts[j-1] / 100) * h
                                    ctx.bezierCurveTo(lpx + step*0.4, lpy, lcpx, ly, lx, ly)
                                }
                            }
                            ctx.stroke()
                            ctx.shadowBlur = 0

                            // Current value dot
                            if (pts.length > 0) {
                                var lv = pts[pts.length-1]
                                var dx = (pts.length-1) * step
                                var dy = h - (lv/100)*h
                                ctx.fillStyle = "#a78bfa"
                                ctx.shadowColor = "#7c3aed"
                                ctx.shadowBlur = 12
                                ctx.beginPath(); ctx.arc(dx, dy, 4, 0, Math.PI*2); ctx.fill()
                                ctx.shadowBlur = 0
                            }
                        }
                    }

                    Text {
                        anchors.top: parent.top
                        anchors.right: parent.right
                        anchors.topMargin: 14
                        anchors.rightMargin: 16
                        text: cpu.toFixed(1) + "%"
                        color: "#a78bfa"
                        font.pixelSize: 20
                        font.bold: true
                        font.family: "Ubuntu"
                    }
                }

                // RAM chart
                GlassCard {
                    width: (parent.width - 12) / 2
                    height: 220
                    title: "Memory Usage — 60s"
                    accentColor: "#06b6d4"

                    Canvas {
                        id: ramChart
                        anchors.fill: parent
                        anchors.margins: 16
                        anchors.topMargin: 40

                        onPaint: {
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            if (ramHistory.length < 2) return

                            var pts = ramHistory
                            var w = width, h = height
                            var step = w / (pts.length - 1)

                            ctx.strokeStyle = "#ffffff0a"
                            ctx.lineWidth = 1
                            for (var g = 0; g <= 4; g++) {
                                var gy = h - (g / 4) * h
                                ctx.beginPath(); ctx.moveTo(0, gy); ctx.lineTo(w, gy); ctx.stroke()
                            }

                            var grad = ctx.createLinearGradient(0, 0, 0, h)
                            grad.addColorStop(0, "#06b6d450")
                            grad.addColorStop(1, "#06b6d400")
                            ctx.fillStyle = grad
                            ctx.beginPath()
                            ctx.moveTo(0, h)
                            for (var i = 0; i < pts.length; i++) {
                                var px = i * step
                                var py = h - (pts[i] / 100) * h
                                if (i === 0) ctx.lineTo(px, py)
                                else {
                                    var cpx = px - step * 0.4
                                    var ppx = (i-1) * step
                                    var ppy = h - (pts[i-1] / 100) * h
                                    ctx.bezierCurveTo(ppx + step*0.4, ppy, cpx, py, px, py)
                                }
                            }
                            ctx.lineTo(w, h); ctx.closePath(); ctx.fill()

                            ctx.strokeStyle = "#67e8f9"
                            ctx.lineWidth = 2
                            ctx.shadowColor = "#06b6d4"
                            ctx.shadowBlur = 8
                            ctx.beginPath()
                            for (var j = 0; j < pts.length; j++) {
                                var lx = j * step
                                var ly = h - (pts[j] / 100) * h
                                if (j === 0) ctx.moveTo(lx, ly)
                                else {
                                    var lcpx = lx - step * 0.4
                                    var lpx = (j-1) * step
                                    var lpy = h - (pts[j-1] / 100) * h
                                    ctx.bezierCurveTo(lpx + step*0.4, lpy, lcpx, ly, lx, ly)
                                }
                            }
                            ctx.stroke()
                            ctx.shadowBlur = 0
                        }
                    }

                    Text {
                        anchors.top: parent.top
                        anchors.right: parent.right
                        anchors.topMargin: 14
                        anchors.rightMargin: 16
                        text: ram.toFixed(1) + "%"
                        color: "#67e8f9"
                        font.pixelSize: 20
                        font.bold: true
                        font.family: "Ubuntu"
                    }
                }
            }

            // ── Donut gauges row ──────────────────────────────────────────
            Row {
                width: parent.width
                spacing: 12

                Repeater {
                    model: [
                        { label: "CPU",    value: cpu,  color: "#7c3aed", bg: "#7c3aed20" },
                        { label: "Memory", value: ram,  color: "#06b6d4", bg: "#06b6d420" },
                        { label: "Disk",   value: disk, color: "#10b981", bg: "#10b98120" }
                    ]
                    delegate: GlassCard {
                        width: (parent.width - 24) / 3
                        height: 160
                        title: modelData.label

                        DonutGauge {
                            anchors.centerIn: parent
                            anchors.verticalCenterOffset: 8
                            size: 100
                            value: modelData.value / 100
                            color: modelData.color
                            bgColor: modelData.bg
                            label: modelData.value.toFixed(0) + "%"
                        }
                    }
                }
            }
        }
    }

    // ── Inline components ─────────────────────────────────────────────────
    component GlassCard: Rectangle {
        property string title: ""
        property color accentColor: "#7c3aed"
        radius: 16
        color: "#ffffff0d"
        border.color: "#ffffff14"
        border.width: 1

        // Top accent line
        Rectangle {
            width: 60; height: 2; radius: 1
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.leftMargin: 16
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0; color: accentColor }
                GradientStop { position: 1; color: "transparent" }
            }
        }

        Text {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.topMargin: 14
            anchors.leftMargin: 16
            text: title
            color: "#64748b"
            font.pixelSize: 11
            font.family: "Ubuntu"
            font.letterSpacing: 0.5
        }
    }

    component StatCard: Rectangle {
        property string label: ""
        property string value: "0"
        property real progress: 0
        property color accentColor: "#7c3aed"
        property var history: []

        height: 110
        radius: 16
        color: "#ffffff0d"
        border.color: "#ffffff14"
        border.width: 1

        // Hover glow
        Rectangle {
            anchors.fill: parent
            radius: parent.radius
            color: "transparent"
            border.color: accentColor + "30"
            border.width: 1
            visible: cardHov.containsMouse
        }

        // Top accent
        Rectangle {
            width: 40; height: 2; radius: 1
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.leftMargin: 14
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0; color: accentColor }
                GradientStop { position: 1; color: "transparent" }
            }
        }

        Column {
            anchors.left: parent.left
            anchors.leftMargin: 14
            anchors.top: parent.top
            anchors.topMargin: 16
            spacing: 4

            Text {
                text: label
                color: "#64748b"
                font.pixelSize: 10
                font.family: "Ubuntu"
                font.letterSpacing: 0.5
            }
            Text {
                text: value
                color: "#f1f5f9"
                font.pixelSize: 22
                font.bold: true
                font.family: "Ubuntu"
            }
        }

        // Mini sparkline
        Canvas {
            id: sparkCanvas
            anchors.right: parent.right
            anchors.rightMargin: 12
            anchors.top: parent.top
            anchors.topMargin: 14
            width: 60; height: 36
            visible: history.length > 1

            onPaint: {
                var ctx = getContext("2d")
                ctx.clearRect(0, 0, width, height)
                if (history.length < 2) return
                var pts = history
                var w = width, h = height
                var step = w / (pts.length - 1)
                var grad = ctx.createLinearGradient(0, 0, 0, h)
                grad.addColorStop(0, accentColor + "60")
                grad.addColorStop(1, accentColor + "00")
                ctx.fillStyle = grad
                ctx.beginPath(); ctx.moveTo(0, h)
                for (var i = 0; i < pts.length; i++) {
                    var px = i * step, py = h - (pts[i]/100)*h
                    if (i === 0) ctx.lineTo(px, py)
                    else ctx.lineTo(px, py)
                }
                ctx.lineTo(w, h); ctx.closePath(); ctx.fill()
                ctx.strokeStyle = accentColor
                ctx.lineWidth = 1.5
                ctx.beginPath()
                for (var j = 0; j < pts.length; j++) {
                    var lx = j * step, ly = h - (pts[j]/100)*h
                    if (j === 0) ctx.moveTo(lx, ly); else ctx.lineTo(lx, ly)
                }
                ctx.stroke()
            }

            Connections {
                target: root
                function onCpuHistoryChanged() { sparkCanvas.requestPaint() }
                function onRamHistoryChanged() { sparkCanvas.requestPaint() }
            }
        }

        // Progress bar
        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 14
            anchors.bottomMargin: 12
            height: 4; radius: 2
            color: "#1e1e30"

            Rectangle {
                width: parent.width * Math.min(progress, 1)
                height: parent.height; radius: parent.radius
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0; color: accentColor }
                    GradientStop { position: 1; color: Qt.lighter(accentColor, 1.3) }
                }
                Behavior on width { NumberAnimation { duration: 400; easing.type: Easing.OutCubic } }
            }
        }

        MouseArea { id: cardHov; anchors.fill: parent; hoverEnabled: true }
    }

    component DonutGauge: Item {
        property real value: 0
        property color color: "#7c3aed"
        property color bgColor: "#1e1e30"
        property string label: ""
        property int size: 80

        width: size; height: size

        Canvas {
            anchors.fill: parent
            property real animValue: 0

            Behavior on animValue { NumberAnimation { duration: 600; easing.type: Easing.OutCubic } }

            onAnimValueChanged: requestPaint()
            Component.onCompleted: animValue = value

            Connections {
                target: parent.parent
                function onValueChanged() { parent.animValue = parent.parent.value }
            }

            onPaint: {
                var ctx = getContext("2d")
                ctx.clearRect(0, 0, width, height)
                var cx = width/2, cy = height/2
                var r = Math.min(width, height)/2 - 8
                var lw = 10

                // Background arc
                ctx.strokeStyle = bgColor
                ctx.lineWidth = lw
                ctx.lineCap = "round"
                ctx.beginPath()
                ctx.arc(cx, cy, r, -Math.PI/2, Math.PI*1.5)
                ctx.stroke()

                // Value arc
                if (animValue > 0) {
                    var grad = ctx.createLinearGradient(0, 0, width, height)
                    grad.addColorStop(0, color)
                    grad.addColorStop(1, Qt.lighter(color, 1.4).toString())
                    ctx.strokeStyle = grad
                    ctx.shadowColor = color
                    ctx.shadowBlur = 12
                    ctx.beginPath()
                    ctx.arc(cx, cy, r, -Math.PI/2, -Math.PI/2 + animValue * Math.PI * 2)
                    ctx.stroke()
                    ctx.shadowBlur = 0
                }
            }
        }

        Text {
            anchors.centerIn: parent
            text: label
            color: "#f1f5f9"
            font.pixelSize: size * 0.16
            font.bold: true
            font.family: "Ubuntu"
        }
    }
}
