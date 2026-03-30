import QtQuick 2.15

Rectangle {
    property real value: 0
    property color color: "#6366f1"
    
    width: 80
    height: 80
    
    Canvas {
        anchors.fill: parent
        onPaint: {
            var ctx = getContext("2d");
            var centerX = width / 2;
            var centerY = height / 2;
            var radius = Math.min(centerX, centerY) - 6;
            
            ctx.clearRect(0, 0, width, height);
            
            ctx.beginPath();
            ctx.arc(centerX, centerY, radius, 0, Math.PI * 2);
            ctx.strokeStyle = "#2a2a3a";
            ctx.lineWidth = 8;
            ctx.stroke();
            
            var angle = (value / 100) * Math.PI * 2 - Math.PI / 2;
            ctx.beginPath();
            ctx.arc(centerX, centerY, radius, -Math.PI / 2, angle);
            ctx.strokeStyle = color;
            ctx.lineWidth = 8;
            ctx.lineCap = "round";
            ctx.stroke();
        }
    }
    
    Rectangle {
        anchors.centerIn: parent
        width: 50
        height: 50
        radius: 25
        color: "#1a1a24"
    }
}
