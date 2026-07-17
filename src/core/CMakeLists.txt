add_library(kcalc_core STATIC
    InputAction.h
    InputContext.h
    InputValidator.h
    InputValidator.cpp
    CalculatorEngine.h
    CalculatorEngine.cpp
)
target_include_directories(kcalc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_core PUBLIC kcalc_common kcalc_parser kcalc_memory kcalc_history Qt5::Core)
