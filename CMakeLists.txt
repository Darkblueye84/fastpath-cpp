cmake_minimum_required(VERSION 3.16)
project(fastpath VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(fastpath SHARED
  src/stats.cpp
  src/rolling.cpp
  src/histogram.cpp
)
target_include_directories(fastpath PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(fastpath PRIVATE -Wall -Wextra -Wpedantic)

add_executable(fastpath_cli src/main.cpp)
target_link_libraries(fastpath_cli PRIVATE fastpath)

add_executable(fastpath_bench benchmarks/bench_stats.cpp)
target_link_libraries(fastpath_bench PRIVATE fastpath)

enable_testing()
add_executable(fastpath_tests tests/test_fastpath.cpp)
target_link_libraries(fastpath_tests PRIVATE fastpath)
add_test(NAME fastpath_unit COMMAND fastpath_tests)

install(TARGETS fastpath fastpath_cli
  LIBRARY DESTINATION lib
  RUNTIME DESTINATION bin)
install(DIRECTORY include/fastpath DESTINATION include)
