add_library(kcalc_common STATIC
    CalcError.h
    ErrorCode.h
    Constants.h
)

target_include_directories(kcalc_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_common PUBLIC Qt5::Core)
