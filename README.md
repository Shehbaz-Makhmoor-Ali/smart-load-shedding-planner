# Smart Load-Shedding Planner (Member A: Grid Module)

C++17 implementation of the **Grid** module for the Smart Load-Shedding Planner:

- `include/types.h` — Shared `Priority`, `Area`, and `Line` definitions
- `include/grid.h` — Public `DSU` and `Grid` interfaces
- `src/grid/dsu.cpp` — Disjoint Set Union with path compression and union by size
- `src/grid/grid.cpp` — Adjacency-list `Grid`, iterative BFS (`computeReachable`), manual merge sort, and Kruskal's algorithm (`cheapestPlan`)
- `tests/test_dsu.cpp`, `tests/test_grid.cpp` — Standalone `assert`-based unit tests

## Build & Run Tests (CMake)

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

With AddressSanitizer on supported toolchains (GCC 7+/Clang on Linux, macOS, or MSYS2/MinGW-w64):

```sh
cmake -S . -B build-asan -DENABLE_ASAN=ON
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## Direct `g++` Build

```sh
g++ -std=c++17 -Wall -Wextra -fsanitize=address -Iinclude src/grid/dsu.cpp tests/test_dsu.cpp -o test_dsu
./test_dsu

g++ -std=c++17 -Wall -Wextra -fsanitize=address -Iinclude src/grid/dsu.cpp src/grid/grid.cpp tests/test_grid.cpp -o test_grid
./test_grid
```

*(Note: Legacy MinGW.org GCC 6.x uses `-std=c++1z` and does not support `-fsanitize=address` on Windows; omit `-fsanitize=address` or use MSYS2/WSL/Linux for ASan verification.)*
