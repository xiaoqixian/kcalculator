add_library(kcalc_history STATIC
    HistoryEntry.h
    HistoryManager.h
    HistoryManager.cpp
)
target_include_directories(kcalc_history PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_history PUBLIC kcalc_common Qt5::Core)
