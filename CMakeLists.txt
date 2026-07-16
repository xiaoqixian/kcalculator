# Date:   Thu Jul 16 20:58:10 2026
# Mail:   lunar_ubuntu@qq.com
# Author: https://github.com/xiaoqixian
cmake_minimum_required(VERSION 3.16)
project(KCalculator VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# -----------------------------------------------------------
# 1. 查找 Qt 包（优先 Qt6，兼容 Qt5）
# -----------------------------------------------------------
find_package(Qt6 COMPONENTS Quick Qml QUIET)
if(NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Quick Qml REQUIRED)
    set(QT_VERSION_MAJOR 5)
else()
    set(QT_VERSION_MAJOR 6)
endif()

# -----------------------------------------------------------
# 2. 可执行文件和源文件
# -----------------------------------------------------------
qt_add_executable(kcalculator
    main.cpp
    resources.qrc
)

# -----------------------------------------------------------
# 3. 链接 Qt 模块
# -----------------------------------------------------------
target_link_libraries(kcalculator
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Quick
        Qt${QT_VERSION_MAJOR}::Qml
)

# -----------------------------------------------------------
# 4. 设置目标属性
# -----------------------------------------------------------
set_target_properties(kcalculator PROPERTIES
    AUTORCC ON
    AUTOMOC ON
)



