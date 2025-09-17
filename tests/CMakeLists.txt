add_executable(test_echo test_echo.cpp)
add_executable(test_parser test_parser.cpp)
add_executable(test_matcher test_matcher.cpp)

add_test(NAME EchoTest COMMAND test_echo)
add_test(NAME ParserTest COMMAND test_parser)
add_test(NAME MatcherTest COMMAND test_matcher)
