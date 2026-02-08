cmake_minimum_required(VERSION 3.16)
project(a3_hll LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(a3_hll
    src/experiment.cpp
    src/random_stream_gen.cpp
    src/hash_func_gen.cpp
    src/hyperloglog.cpp
    src/hyperloglogpp.cpp
)

if (MSVC)
  target_compile_options(a3_hll PRIVATE /O2)
else()
  target_compile_options(a3_hll PRIVATE -O3 -march=native)
endif()
