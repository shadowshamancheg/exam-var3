# Зачёт по языку программирования С
# Собираем все .c, .cpp, .h, .hpp файлы в директории
file(GLOB_RECURSE SOURCES "*.cpp" "*.hpp" "*.h" "*.c")
message(STATUS "c_credit_hw SOURCES: ${SOURCES}")

add_executable(c_credit_hw_1 ${SOURCES})
gtest_discover_tests(c_credit_hw_1)
target_link_libraries(c_credit_hw_1 gtest_main)
