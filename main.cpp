// Date:   Thu Jul 16 21:33:13 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#include <QApplication>
#include "calculator_ui.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application-wide attributes
    QApplication::setApplicationName("KCalculator2");
    QApplication::setApplicationVersion("1.0");
    QApplication::setOrganizationName("KCalculator");

    CalculatorUI calculator;
    calculator.show();

    return app.exec();
}


