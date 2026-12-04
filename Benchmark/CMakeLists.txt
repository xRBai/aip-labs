cmake_minimum_required(VERSION 3.10)
project(Benchmark LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(BenchmarkCore STATIC src/Benchmark.cpp src/Timer.cpp)
target_include_directories(BenchmarkCore PUBLIC src)

add_executable(Benchmark src/main.cpp)
target_link_libraries(Benchmark PRIVATE BenchmarkCore)

include(CTest)
if(BUILD_TESTING)
    add_executable(BenchmarkUTRunner tests/testMain.cpp)
    target_link_libraries(BenchmarkUTRunner PRIVATE BenchmarkCore)
    add_test(NAME BenchmarkUTRunner COMMAND BenchmarkUTRunner)
endif()
