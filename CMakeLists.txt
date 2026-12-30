cmake_minimum_required(VERSION 3.16)


project(SIMDLearning LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(HWY_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_CONTRIB OFF CACHE BOOL "" FORCE)
set(HWY_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

add_subdirectory(third_party/highway)

add_executable(simd_test main.cpp simd.cpp)

target_include_directories(simd_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(simd_test PRIVATE hwy)



target_compile_options(simd_test PRIVATE -O3)
