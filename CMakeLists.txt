cmake_minimum_required(VERSION 3.16)
project(dromdp_ils LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dromdp_core
    src/graph.cpp
    src/mtx_parser.cpp
    src/solution.cpp
    src/constructive.cpp
    src/local_search.cpp
    src/ils.cpp
)

target_include_directories(dromdp_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(dromdp_core PRIVATE -O2 -Wall -Wextra -Wpedantic)

add_executable(dromdp_cli src/main.cpp)
target_link_libraries(dromdp_cli PRIVATE dromdp_core)
target_compile_options(dromdp_cli PRIVATE -O2 -Wall -Wextra -Wpedantic)

enable_testing()

add_executable(test_step1 tests/test_step1.cpp)
target_link_libraries(test_step1 PRIVATE dromdp_core)
target_compile_options(test_step1 PRIVATE -O2 -Wall -Wextra -Wpedantic)
add_test(NAME Step1Tests COMMAND test_step1 ${CMAKE_CURRENT_SOURCE_DIR}/../DROMDP/code/instances/HB/bcspwr01.mtx)

add_executable(test_step2 tests/test_step2.cpp)
target_link_libraries(test_step2 PRIVATE dromdp_core)
target_compile_options(test_step2 PRIVATE -O2 -Wall -Wextra -Wpedantic)
add_test(NAME Step2Tests COMMAND test_step2 ${CMAKE_CURRENT_SOURCE_DIR}/../DROMDP/code/instances/HB/bcspwr01.mtx)
