# Date:   Thu Jul 16 21:32:13 2026
# Mail:   lunar_ubuntu@qq.com
# Author: https://github.com/xiaoqixian
cmake_minimum_required(VERSION 3.16)
project(KCalculator2 VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# -----------------------------------------------------------
# 1. 查找 Qt 包 (优先 Qt6，回退 Qt5)
# -----------------------------------------------------------
find_package(Qt6 COMPONENTS Widgets Core QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Widgets Core REQUIRED)
    set(QT_VERSION_MAJOR 5)
    set(QT_LIBS Qt5::Widgets Qt5::Core)
    message(STATUS "Using Qt5")
else()
    set(QT_VERSION_MAJOR 6)
    set(QT_LIBS Qt6::Widgets Qt6::Core)
    message(STATUS "Using Qt6")
endif()

# -----------------------------------------------------------
# 2. 源文件
# -----------------------------------------------------------
set(SOURCES
    main.cpp
    calculator_logic.cpp
    calculator_button.cpp
    calculator_ui.cpp
)

set(HEADERS
    calculator_logic.h
    calculator_button.h
    calculator_ui.h
)

qt_add_executable(kcalculator2
    ${SOURCES}
    ${HEADERS}
)

# -----------------------------------------------------------
# 3. 链接 Qt 模块
# -----------------------------------------------------------
target_link_libraries(kcalculator2
    PRIVATE
        ${QT_LIBS}
)

# -----------------------------------------------------------
# 4. 目标属性
# -----------------------------------------------------------
set_target_properties(kcalculator2 PROPERTIES
    AUTOUIC ON
    AUTORCC ON
    AUTOMOC ON
)


