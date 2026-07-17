add_subdirectory(common)
add_subdirectory(parser)
add_subdirectory(memory)
add_subdirectory(history)
add_subdirectory(theme)
add_subdirectory(core)
add_subdirectory(ui)
add_subdirectory(app)

# 可执行程序
add_executable(kcalculator
    main.cpp
    ${CMAKE_SOURCE_DIR}/resources/kcalculator.qrc
)

target_link_libraries(kcalculator PRIVATE
    kcalc_app
    kcalc_ui
    kcalc_core
    kcalc_theme
    kcalc_memory
    kcalc_history
    kcalc_parser
    kcalc_common
    Qt5::Widgets
)
