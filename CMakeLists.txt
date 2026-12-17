cmake_minimum_required(VERSION 3.16)
project(smart_load_shedding_planner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_ASAN "Enable AddressSanitizer on supported compilers" OFF)

add_library(grid_lib
    src/grid/dsu.cpp
    src/grid/grid.cpp
)
target_include_directories(grid_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

if (MSVC)
    target_compile_options(grid_lib PRIVATE /W4)
else()
    target_compile_options(grid_lib PRIVATE -Wall -Wextra)
    if (ENABLE_ASAN)
        target_compile_options(grid_lib PRIVATE -fsanitize=address -fno-omit-frame-pointer)
        target_link_options(grid_lib PRIVATE -fsanitize=address)
    endif()
endif()

enable_testing()

add_executable(test_dsu tests/test_dsu.cpp)
target_link_libraries(test_dsu PRIVATE grid_lib)
if (MSVC)
    target_compile_options(test_dsu PRIVATE /W4)
else()
    target_compile_options(test_dsu PRIVATE -Wall -Wextra)
    if (ENABLE_ASAN)
        target_compile_options(test_dsu PRIVATE -fsanitize=address -fno-omit-frame-pointer)
        target_link_options(test_dsu PRIVATE -fsanitize=address)
    endif()
endif()
add_test(NAME test_dsu COMMAND test_dsu)

add_executable(test_grid tests/test_grid.cpp)
target_link_libraries(test_grid PRIVATE grid_lib)
if (MSVC)
    target_compile_options(test_grid PRIVATE /W4)
else()
    target_compile_options(test_grid PRIVATE -Wall -Wextra)
    if (ENABLE_ASAN)
        target_compile_options(test_grid PRIVATE -fsanitize=address -fno-omit-frame-pointer)
        target_link_options(test_grid PRIVATE -fsanitize=address)
    endif()
endif()
add_test(NAME test_grid COMMAND test_grid)
