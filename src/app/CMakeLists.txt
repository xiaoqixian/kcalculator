add_library(kcalc_app STATIC
    Application.h
    Application.cpp
)
target_include_directories(kcalc_app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_app PUBLIC kcalc_ui kcalc_core kcalc_theme kcalc_memory kcalc_history kcalc_parser kcalc_common Qt5::Widgets)
