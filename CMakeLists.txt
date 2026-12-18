cmake_minimum_required(VERSION 3.16)

project(Smart_LoadShedding_Planner LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# GLFW
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

# Dear ImGui
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/imgui")

set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# Shared backend
set(BACKEND_SOURCES
    src/ui/fake_simulation.cpp
    src/ui/action_stack.cpp
    src/grid/grid.cpp
    src/grid/dsu.cpp
    src/scheduler/heap.cpp
    src/scheduler/queue.cpp
    src/scheduler/scheduler.cpp
    src/records/avl_tree.cpp
    src/records/csv_loader.cpp
    src/records/hash_table.cpp
    src/records/merge_sort.cpp
    src/records/records.cpp
)

# Main dashboard
add_executable(SmartLoadSheddingGUI
    src/ui/imgui_dashboard.cpp
    ${BACKEND_SOURCES}
    ${IMGUI_SOURCES}
)

target_include_directories(SmartLoadSheddingGUI PRIVATE
    include
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    external/glfw/include
)

target_link_libraries(SmartLoadSheddingGUI PRIVATE glfw opengl32)

# Member D tests
add_executable(ActionStackTests
    tests/test_action_stack.cpp
    src/ui/action_stack.cpp
)
target_include_directories(ActionStackTests PRIVATE include)

add_executable(SimulationTests
    tests/test_simulation.cpp
    ${BACKEND_SOURCES}
)
target_include_directories(SimulationTests PRIVATE include)

# Original team tests: Grid and DSU
add_executable(DSUTests
    tests/test_dsu.cpp
    src/grid/dsu.cpp
)
target_include_directories(DSUTests PRIVATE include)

add_executable(GridTests
    tests/test_grid.cpp
    src/grid/grid.cpp
    src/grid/dsu.cpp
)
target_include_directories(GridTests PRIVATE include)

# Original team tests: Scheduler
add_executable(HeapTests
    tests/test_heap.cpp
    src/scheduler/heap.cpp
)
target_include_directories(HeapTests PRIVATE include)

add_executable(QueueTests
    tests/test_queue.cpp
    src/scheduler/queue.cpp
)
target_include_directories(QueueTests PRIVATE include)

add_executable(SchedulerTests
    tests/test_scheduler.cpp
    src/scheduler/scheduler.cpp
    src/scheduler/heap.cpp
)
target_include_directories(SchedulerTests PRIVATE include)

# Original team tests: Records
add_executable(AVLTreeTests
    tests/test_avl_tree.cpp
    src/records/avl_tree.cpp
)
target_include_directories(AVLTreeTests PRIVATE include)

add_executable(CSVLoaderTests
    tests/test_csv_loader.cpp
    src/records/csv_loader.cpp
    src/records/hash_table.cpp
)
target_include_directories(CSVLoaderTests PRIVATE include)

add_executable(HashTableTests
    tests/test_hash_table.cpp
    src/records/hash_table.cpp
)
target_include_directories(HashTableTests PRIVATE include)

add_executable(MergeSortTests
    tests/test_merge_sort.cpp
    src/records/merge_sort.cpp
)
target_include_directories(MergeSortTests PRIVATE include)

add_executable(RecordsTests
    tests/test_records.cpp
    src/records/records.cpp
    src/records/csv_loader.cpp
    src/records/hash_table.cpp
    src/records/avl_tree.cpp
    src/records/merge_sort.cpp
)
target_include_directories(RecordsTests PRIVATE include)

# Register every test
enable_testing()

add_test(NAME ActionStackTests COMMAND ActionStackTests)
add_test(NAME SimulationTests COMMAND SimulationTests)
add_test(NAME DSUTests COMMAND DSUTests)
add_test(NAME GridTests COMMAND GridTests)
add_test(NAME HeapTests COMMAND HeapTests)
add_test(NAME QueueTests COMMAND QueueTests)
add_test(NAME SchedulerTests COMMAND SchedulerTests)
add_test(NAME AVLTreeTests COMMAND AVLTreeTests)
add_test(NAME CSVLoaderTests COMMAND CSVLoaderTests)
add_test(NAME HashTableTests COMMAND HashTableTests)
add_test(NAME MergeSortTests COMMAND MergeSortTests)
add_test(NAME RecordsTests COMMAND RecordsTests)

set(ALL_TESTS
    ActionStackTests
    SimulationTests
    DSUTests
    GridTests
    HeapTests
    QueueTests
    SchedulerTests
    AVLTreeTests
    CSVLoaderTests
    HashTableTests
    MergeSortTests
    RecordsTests
)

set_tests_properties(${ALL_TESTS} PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
