import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: window
    width: 340
    height: 535
    minimumWidth: 320
    minimumHeight: 500
    title: "计算器"
    visible: true

    // ============================================================
    // 颜色常量 (Windows 11 计算器风格)
    // ============================================================
    readonly property color colorBackground: "#F3F3F3"
    readonly property color colorDisplayBg: "#FFFFFF"
    readonly property color colorDisplayText: "#1A1A1A"
    readonly property color colorExpressionText: "#666666"
    readonly property color colorNumberBtn: "#F9F9F9"
    readonly property color colorNumberBtnHover: "#E5E5E5"
    readonly property color colorNumberBtnPressed: "#CCCCCC"
    readonly property color colorFuncBtn: "#F2F2F2"
    readonly property color colorFuncBtnHover: "#DFDFDF"
    readonly property color colorFuncBtnPressed: "#C8C8C8"
    readonly property color colorOperatorBtn: "#F9F9F9"
    readonly property color colorOperatorBtnHover: "#E5E5E5"
    readonly property color colorOperatorBtnPressed: "#CCCCCC"
    readonly property color colorEqualsBtn: "#005AD7"
    readonly property color colorEqualsBtnHover: "#0045AB"
    readonly property color colorEqualsBtnPressed: "#003580"
    readonly property color colorBtnBorder: "#E0E0E0"
    readonly property color colorTextDark: "#1A1A1A"
    readonly property color colorTextLight: "#FFFFFF"
    readonly property color colorTextGray: "#444444"

    background: Rectangle { color: colorBackground }

    // ============================================================
    // 计算器逻辑
    // ============================================================
    QtObject {
        id: calc

        // 状态
        property string displayValue: "0"
        property string expressionValue: ""
        property real previousValue: 0
        property real currentValue: 0
        property string pendingOperator: ""
        property bool newInput: false
        property bool justEvaluated: false
        property bool errorState: false

        // 格式化数字显示
        function formatNumber(value) {
            if (!isFinite(value) || isNaN(value)) {
                errorState = true;
                return "错误";
            }
            if (Number.isInteger(value) && Math.abs(value) < 1e15) {
                return value.toString();
            }
            // 处理大数/小数
            if (Math.abs(value) > 1e14 || (Math.abs(value) < 1e-10 && value !== 0)) {
                return value.toExponential(10).replace(/\.?0+e/, "e");
            }
            // 限制小数位数为 10 位
            var str = value.toFixed(10);
            // 去掉末尾多余的 0
            if (str.indexOf(".") !== -1) {
                while (str.charAt(str.length - 1) === "0") {
                    str = str.slice(0, -1);
                }
                if (str.charAt(str.length - 1) === ".") {
                    str = str.slice(0, -1);
                }
            }
            return str;
        }

        // 更新显示
        function updateDisplay() {
            displayValue = formatNumber(currentValue);
        }

        // 输入数字
        function inputDigit(digit) {
            if (errorState) {
                clear();
            }
            if (justEvaluated) {
                clear();
                justEvaluated = false;
            }
            if (newInput || displayValue === "0") {
                displayValue = digit.toString();
                newInput = false;
            } else {
                if (displayValue.length < 16) {
                    displayValue += digit.toString();
                }
            }
            currentValue = parseFloat(displayValue);
        }

        // 输入小数点
        function inputDecimal() {
            if (errorState) {
                clear();
            }
            if (justEvaluated) {
                clear();
                justEvaluated = false;
            }
            if (newInput) {
                displayValue = "0.";
                newInput = false;
            } else if (displayValue.indexOf(".") === -1) {
                displayValue += ".";
            }
            currentValue = parseFloat(displayValue);
        }

        // 清除所有
        function clear() {
            displayValue = "0";
            expressionValue = "";
            previousValue = 0;
            currentValue = 0;
            pendingOperator = "";
            newInput = false;
            justEvaluated = false;
            errorState = false;
        }

        // 清除当前输入
        function clearEntry() {
            if (errorState) {
                clear();
                return;
            }
            displayValue = "0";
            currentValue = 0;
            newInput = true;
        }

        // 退格
        function backspace() {
            if (errorState) {
                clear();
                return;
            }
            if (newInput || justEvaluated) return;
            if (displayValue.length > 1) {
                if (displayValue === "-0") {
                    displayValue = "0";
                } else {
                    displayValue = displayValue.slice(0, -1);
                }
            } else {
                displayValue = "0";
            }
            currentValue = parseFloat(displayValue);
        }

        // 正负切换
        function negate() {
            if (errorState) {
                clear();
                return;
            }
            if (displayValue !== "0") {
                if (displayValue.charAt(0) === "-") {
                    displayValue = displayValue.slice(1);
                } else {
                    displayValue = "-" + displayValue;
                }
                currentValue = parseFloat(displayValue);
            }
        }

        // 执行计算
        function calculate() {
            if (pendingOperator === "" || errorState) return;

            var result = 0;
            var prev = previousValue;
            var curr = currentValue;

            switch (pendingOperator) {
                case "+":
                    result = prev + curr;
                    break;
                case "-":
                    result = prev - curr;
                    break;
                case "×":
                    result = prev * curr;
                    break;
                case "÷":
                    if (curr === 0) {
                        errorState = true;
                        displayValue = "不能除以零";
                        return;
                    }
                    result = prev / curr;
                    break;
                default:
                    return;
            }

            displayValue = formatNumber(result);
            if (!errorState) {
                currentValue = result;
            }
            pendingOperator = "";
        }

        // 设置运算符
        function setOperator(op) {
            if (errorState) return;

            if (justEvaluated) {
                pendingOperator = op;
                previousValue = currentValue;
                newInput = true;
                justEvaluated = false;
                expressionValue = formatNumber(previousValue) + " " + op;
                return;
            }

            if (pendingOperator !== "") {
                // 链式运算
                var prevDisplay = displayValue;
                calculate();
                if (!errorState) {
                    previousValue = currentValue;
                    expressionValue = formatNumber(previousValue) + " " + op;
                }
            } else {
                previousValue = currentValue;
                expressionValue = formatNumber(previousValue) + " " + op;
            }
            pendingOperator = op;
            newInput = true;
        }

        // 等于
        function equals() {
            if (errorState) return;

            if (pendingOperator !== "") {
                var op = pendingOperator;
                var rightOperand = displayValue;
                expressionValue = formatNumber(previousValue) + " " + op + " " + rightOperand + " =";
                calculate();
                justEvaluated = true;
                if (!errorState) {
                    newInput = true;
                }
            } else {
                justEvaluated = true;
                newInput = true;
            }
        }

        // 百分比
        function percent() {
            if (errorState) {
                clear();
                return;
            }
            currentValue = currentValue / 100;
            displayValue = formatNumber(currentValue);
        }

        // 倒数
        function reciprocal() {
            if (errorState) {
                clear();
                return;
            }
            if (currentValue === 0) {
                errorState = true;
                displayValue = "不能除以零";
                return;
            }
            currentValue = 1 / currentValue;
            displayValue = formatNumber(currentValue);
        }

        // 平方
        function square() {
            if (errorState) {
                clear();
                return;
            }
            currentValue = currentValue * currentValue;
            displayValue = formatNumber(currentValue);
        }

        // 平方根
        function squareRoot() {
            if (errorState) {
                clear();
                return;
            }
            if (currentValue < 0) {
                errorState = true;
                displayValue = "无效输入";
                return;
            }
            currentValue = Math.sqrt(currentValue);
            displayValue = formatNumber(currentValue);
        }
    }

    // ============================================================
    // 主布局
    // ============================================================
    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ----------------------------------------------------------
        // 显示区域
        // ----------------------------------------------------------
        Rectangle {
            id: displayArea
            Layout.fillWidth: true
            Layout.preferredHeight: 130
            color: colorDisplayBg

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 12
                spacing: 4

                // 表达式显示
                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 28
                    color: "transparent"

                    Text {
                        id: expressionText
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: calc.expressionValue
                        font.pixelSize: 16
                                font.family: "Arial"
                        color: colorExpressionText
                        horizontalAlignment: Text.AlignRight
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideLeft
                    }
                }

                // 数字显示
                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "transparent"

                    Text {
                        id: displayText
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: calc.displayValue
                        font.pixelSize: 56
                                font.family: "Arial, sans-serif"
                        font.weight: Font.Light
                        color: calc.errorState ? "#D00000" : colorDisplayText
                        horizontalAlignment: Text.AlignRight
                        verticalAlignment: Text.AlignVCenter
                        elide: Text.ElideLeft
                        maximumLineCount: 1

                        // 数字太大时缩小字体
                        property real availableWidth: parent.width - 4
                    }
                }
            }

            // 底部边框线
            Rectangle {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                height: 1
                color: "#E0E0E0"
            }
        }

        // ----------------------------------------------------------
        // 按钮区域
        // ----------------------------------------------------------
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: colorBackground

            // 内边距
            Rectangle {
                anchors.fill: parent
                anchors.margins: 4
                color: "transparent"

                GridLayout {
                    id: buttonGrid
                    anchors.fill: parent
                    columns: 4
                    columnSpacing: 4
                    rowSpacing: 4

                    // ---- 第 1 行: %  CE  C  ⌫ ----
                    CalculatorButton {
                        btnText: "%"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.percent()
                    }
                    CalculatorButton {
                        btnText: "CE"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.clearEntry()
                    }
                    CalculatorButton {
                        btnText: "C"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.clear()
                    }
                    CalculatorButton {
                        btnText: "⌫"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.backspace()
                    }

                    // ---- 第 2 行: 1/x  x²  √x  ÷ ----
                    CalculatorButton {
                        btnText: "1/x"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.reciprocal()
                    }
                    CalculatorButton {
                        btnText: "x²"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.square()
                    }
                    CalculatorButton {
                        btnText: "√x"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.squareRoot()
                    }
                    CalculatorButton {
                        btnText: "÷"
                        btnCategory: "operator"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.setOperator("÷")
                    }

                    // ---- 第 3 行: 7  8  9  × ----
                    CalculatorButton {
                        btnText: "7"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(7)
                    }
                    CalculatorButton {
                        btnText: "8"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(8)
                    }
                    CalculatorButton {
                        btnText: "9"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(9)
                    }
                    CalculatorButton {
                        btnText: "×"
                        btnCategory: "operator"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.setOperator("×")
                    }

                    // ---- 第 4 行: 4  5  6  - ----
                    CalculatorButton {
                        btnText: "4"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(4)
                    }
                    CalculatorButton {
                        btnText: "5"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(5)
                    }
                    CalculatorButton {
                        btnText: "6"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(6)
                    }
                    CalculatorButton {
                        btnText: "-"
                        btnCategory: "operator"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.setOperator("-")
                    }

                    // ---- 第 5 行: 1  2  3  + ----
                    CalculatorButton {
                        btnText: "1"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(1)
                    }
                    CalculatorButton {
                        btnText: "2"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(2)
                    }
                    CalculatorButton {
                        btnText: "3"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(3)
                    }
                    CalculatorButton {
                        btnText: "+"
                        btnCategory: "operator"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.setOperator("+")
                    }

                    // ---- 第 6 行: ±  0  .  = ----
                    CalculatorButton {
                        btnText: "±"
                        btnCategory: "function"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.negate()
                    }
                    CalculatorButton {
                        btnText: "0"
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDigit(0)
                    }
                    CalculatorButton {
                        btnText: "."
                        btnCategory: "number"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.inputDecimal()
                    }
                    CalculatorButton {
                        btnText: "="
                        btnCategory: "equals"
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        onClicked: calc.equals()
                    }
                }
            }
        }
    }

    // ============================================================
    // 键盘支持
    // ============================================================
    Shortcut {
        sequence: "Escape"
        onActivated: calc.clear()
    }
    Shortcut {
        sequence: "Backspace"
        onActivated: calc.backspace()
    }
    Shortcut {
        sequence: "Delete"
        onActivated: calc.clearEntry()
    }
    Shortcut {
        sequence: "Return"
        onActivated: calc.equals()
    }
    Shortcut {
        sequence: "Enter"
        onActivated: calc.equals()
    }
    Shortcut {
        sequence: "="
        onActivated: calc.equals()
    }
    Shortcut {
        sequence: "+"
        onActivated: calc.setOperator("+")
    }
    Shortcut {
        sequence: "-"
        onActivated: calc.setOperator("-")
    }
    Shortcut {
        sequence: "*"
        onActivated: calc.setOperator("×")
    }
    Shortcut {
        sequence: "/"
        onActivated: calc.setOperator("÷")
    }
    Shortcut {
        sequence: "%"
        onActivated: calc.percent()
    }
    Shortcut {
        sequence: "."
        onActivated: calc.inputDecimal()
    }
    Shortcut {
        sequence: "Ctrl+Backspace"
        onActivated: calc.clear()
    }

    // 数字键 0-9
    Shortcut { sequence: "0"; onActivated: calc.inputDigit(0) }
    Shortcut { sequence: "1"; onActivated: calc.inputDigit(1) }
    Shortcut { sequence: "2"; onActivated: calc.inputDigit(2) }
    Shortcut { sequence: "3"; onActivated: calc.inputDigit(3) }
    Shortcut { sequence: "4"; onActivated: calc.inputDigit(4) }
    Shortcut { sequence: "5"; onActivated: calc.inputDigit(5) }
    Shortcut { sequence: "6"; onActivated: calc.inputDigit(6) }
    Shortcut { sequence: "7"; onActivated: calc.inputDigit(7) }
    Shortcut { sequence: "8"; onActivated: calc.inputDigit(8) }
    Shortcut { sequence: "9"; onActivated: calc.inputDigit(9) }
}

