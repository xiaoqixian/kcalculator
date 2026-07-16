import QtQuick 2.15
import QtQuick.Controls 2.15

// ============================================================
// Windows 11 计算器风格按钮组件
// ============================================================
Rectangle {
    id: control

    // 属性
    property string btnText: ""
    property string btnCategory: "number"  // "number", "function", "operator", "equals"
    property bool isPressed: false
    property bool isHovered: false

    // 颜色映射
    readonly property color normalColor: {
        switch (btnCategory) {
            case "number":   return "#F9F9F9"
            case "function": return "#F2F2F2"
            case "operator": return "#F9F9F9"
            case "equals":   return "#005AD7"
            default:         return "#F9F9F9"
        }
    }
    readonly property color hoverColor: {
        switch (btnCategory) {
            case "number":   return "#E5E5E5"
            case "function": return "#DFDFDF"
            case "operator": return "#E5E5E5"
            case "equals":   return "#0045AB"
            default:         return "#E5E5E5"
        }
    }
    readonly property color pressedColor: {
        switch (btnCategory) {
            case "number":   return "#CCCCCC"
            case "function": return "#C8C8C8"
            case "operator": return "#CCCCCC"
            case "equals":   return "#003580"
            default:         return "#CCCCCC"
        }
    }
    readonly property color textColor: {
        return (btnCategory === "equals") ? "#FFFFFF" : "#1A1A1A"
    }
    readonly property int textSize: {
        if (btnText === "⌫" || btnText === "%") return 20
        if (btnText === "1/x" || btnText === "√x") return 18
        return 24
    }
    readonly property color borderColor: {
        return (btnCategory === "equals") ? "transparent" : "#E0E0E0"
    }

    // 信号
    signal clicked()

    // 按钮外观
    radius: 4
    color: {
        if (isPressed) return pressedColor
        if (isHovered) return hoverColor
        return normalColor
    }
    border.color: borderColor
    border.width: 1
    implicitWidth: 72
    implicitHeight: 56

    // 按钮文字
    Text {
        id: label
        anchors.centerIn: parent
        text: control.btnText
        font.pixelSize: textSize
        font.family: "Arial, sans-serif"
        font.weight: (btnCategory === "equals") ? Font.Medium : Font.Normal
        color: textColor
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    // 鼠标交互
    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true

        onEntered: { isHovered = true }
        onExited:  { isHovered = false; isPressed = false }
        onPressed: { isPressed = true }
        onReleased: {
            isPressed = false
            if (containsMouse) {
                control.clicked()
                // 点击反馈动画
                clickAnim.restart()
            }
        }
    }

    // 点击反馈（轻微缩放动效）
    NumberAnimation {
        id: clickAnim
        target: control
        property: "scale"
        from: 0.97
        to: 1.0
        duration: 80
        easing.type: Easing.OutQuad
    }

    // 键盘焦点指示
    Rectangle {
        id: focusIndicator
        anchors.fill: parent
        anchors.margins: 3
        radius: 2
        color: "transparent"
        border.color: "#999999"
        border.width: 1
        visible: control.activeFocus
    }

    // 可访问性
    Accessible.name: btnText
    Accessible.role: Accessible.Button
    Accessible.onPressAction: control.clicked()
}

