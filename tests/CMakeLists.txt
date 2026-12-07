# Tests
add_executable(test_level_analyzer unit/test_level_analyzer.cpp)
target_link_libraries(test_level_analyzer PRIVATE gdo_core)
add_test(NAME test_level_analyzer COMMAND test_level_analyzer)

add_executable(test_optimizer unit/test_optimizer.cpp)
target_link_libraries(test_optimizer PRIVATE gdo_core)
add_test(NAME test_optimizer COMMAND test_optimizer)

add_executable(test_math unit/test_math.cpp)
target_link_libraries(test_math PRIVATE gdo_core)
add_test(NAME test_math COMMAND test_math)
