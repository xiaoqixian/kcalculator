add_library(kcalc_theme STATIC
    ThemeConfig.h
    ThemeManager.h
    ThemeManager.cpp
)
target_include_directories(kcalc_theme PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_theme PUBLIC kcalc_common Qt5::Core Qt5::Gui)
