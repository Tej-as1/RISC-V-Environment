cmake_minimum_required(VERSION 3.14)
project(RiscvSim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(riscv_core STATIC
    simulator.cpp
    cache_simulator.cpp
)
target_include_directories(riscv_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(riscv_sim main.cpp)
target_link_libraries(riscv_sim PRIVATE riscv_core)

add_executable(riscv_asm assembler.cpp assembler_main.cpp)
target_include_directories(riscv_asm PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

enable_testing()
add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE riscv_core)
add_test(NAME unit_tests COMMAND tests)
