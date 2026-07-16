Role: 你是一个有20年经验的QT开发工程师，擅长使用QT复刻App的UI界面。

这是一个基于QT5+QML的计算器项目，你需要实现一个Windows原生计算器相同UI风格的计算器，暂时只需要支持简单的加法，不需要做复杂的算式合法性检查。
但是你的UI必须非常接近原生Windows计算器。

系统已经安装有QT6的库，但是你的代码应该兼容QT5，一个示例的cmake文件可以这么写，你可以自己添加需要的内容：
```cmake
cmake_minimum_required(VERSION 3.16)
project(QtHelloWorld VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# -----------------------------------------------------------
# 1. 查找 Qt 6 包
# -----------------------------------------------------------
find_package(Qt5 COMPONENTS Widgets REQUIRED)

# 使用 qt_add_executable 替换 add_executable
# 这个函数会自动处理 MOC 依赖、资源文件 (QRC) 等 Qt 特有步骤。
qt_add_executable(qt_hello_world
    main.cpp
    hello_window.h
    hello_window.cpp
)

# -----------------------------------------------------------
# 2. 链接 Qt 模块
# -----------------------------------------------------------
target_link_libraries(qt_hello_world
    PRIVATE
        Qt6::Widgets
        Qt6::Core
)

# [可选] 设置目标属性，确保 MOC 文件生成到正确的目录
set_target_properties(qt_hello_world PROPERTIES 
    AUTOUIC ON  # 自动处理 UI 文件
    AUTORCC ON  # 自动处理 资源文件
    AUTOMOC ON  # 自动处理 MOC 文件 (通常 qt_add_executable 已经隐式包含了它)
)
```

