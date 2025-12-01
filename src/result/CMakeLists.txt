add_library(result-lib INTERFACE)
add_library(result::result ALIAS result-lib)

target_include_directories(result-lib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_test(./exception_test.cpp result::result)

add_test(./pipe/discard_test.cpp result::result)
add_test(./pipe/expect_test.cpp result::result)
add_test(./pipe/with_test.cpp result::result)

add_test(./syntax/coroutine_test.cpp result::result)
