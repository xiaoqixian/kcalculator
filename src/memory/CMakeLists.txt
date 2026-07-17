add_library(kcalc_memory STATIC
    MemoryManager.h
    MemoryManager.cpp
)
target_include_directories(kcalc_memory PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_memory PUBLIC kcalc_common Qt5::Core)
