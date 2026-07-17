add_library(kcalc_ui STATIC
    CalculatorDisplay.h
    CalculatorDisplay.cpp
    KeyButton.h
    KeyButton.cpp
    CalculatorKeypad.h
    CalculatorKeypad.cpp
    HistoryDialog.h
    HistoryDialog.cpp
    MainWindow.h
    MainWindow.cpp
)
target_include_directories(kcalc_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_ui PUBLIC kcalc_core kcalc_theme kcalc_history Qt5::Widgets)
