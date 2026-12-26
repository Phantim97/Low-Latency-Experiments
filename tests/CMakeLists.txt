# Tests, built on their own so the main build is unchanged:
#   cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.14)
project(LowLatencyTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release) # the speed test needs an optimized build
endif()

enable_testing()
find_package(OpenMP)

set(ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

add_executable(test_tiles test_tiles.cpp)
target_include_directories(test_tiles PRIVATE ${ROOT}/Tiles ${ROOT}/ScopedTimer)

add_executable(test_percentile test_percentile.cpp)
target_include_directories(test_percentile PRIVATE "${ROOT}/Percentile Search" ${ROOT}/ScopedTimer)

foreach(t test_tiles test_percentile)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(${t} PRIVATE OpenMP::OpenMP_CXX)
    endif()
    add_test(NAME ${t} COMMAND ${t})
endforeach()
