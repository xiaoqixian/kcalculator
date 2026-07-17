add_library(kcalc_parser STATIC
    Token.h
    TokenType.h
    ParseError.h
    ExpressionParser.h
    ExpressionParser.cpp
    ExpressionEvaluator.h
    ExpressionEvaluator.cpp
)
target_include_directories(kcalc_parser PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(kcalc_parser PUBLIC kcalc_common Qt5::Core)
