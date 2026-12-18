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

# ---- Member B: Scheduler ----
function(scheduler_flags target)
    if (MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
        if (ENABLE_ASAN)
            target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address)
        endif()
    endif()
endfunction()

set(SCHEDULER_SOURCES
    src/scheduler/heap.cpp
    src/scheduler/queue.cpp
    src/scheduler/scheduler.cpp
)

add_library(scheduler_lib ${SCHEDULER_SOURCES})
target_include_directories(scheduler_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
scheduler_flags(scheduler_lib)

foreach(t test_heap test_queue test_scheduler)
    add_executable(${t} tests/${t}.cpp)
    target_link_libraries(${t} PRIVATE scheduler_lib)
    scheduler_flags(${t})
    add_test(NAME ${t} COMMAND ${t})
endforeach()

add_executable(test_scheduler_stop tests/test_scheduler.cpp ${SCHEDULER_SOURCES})
target_include_directories(test_scheduler_stop PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(test_scheduler_stop PRIVATE SCHED_STOP_RULE)
scheduler_flags(test_scheduler_stop)
add_test(NAME test_scheduler_stop COMMAND test_scheduler_stop)
