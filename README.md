# RISC-V Simulator and Assembler

This project provides a RISC-V instruction simulator with an optional data
cache and a standalone assembler. The codebase uses C++17 while preserving the
original global CPU model and instruction execution flow.

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Run the interactive simulator:

```sh
./build/riscv_sim
```

Run the assembler (it reads `input.s` from the current directory):

```sh
./build/riscv_asm
```

## Main files

- `simulator.cpp` / `simulator.h`: CPU, memory, decoding, and execution.
- `cache_simulator.cpp` / `cache_simulator.h`: cache configuration and storage.
- `replacement_policy.h`: FIFO, LRU, and random replacement strategies.
- `main.cpp`: interactive simulator command loop.
- `assembler.cpp` / `assembler.hpp`: standalone assembler.
- `tests.cpp`: dependency-free cache and policy tests.

## C++ concepts demonstrated

- RAII with `std::unique_ptr` and `std::make_unique`
- Move-only ownership and move semantics
- Runtime polymorphism with the Strategy pattern
- Scoped enums with `enum class`
- `std::optional`
- Const-correct parameters and methods
- Structured bindings and range-based loops
- STL containers and bit manipulation
