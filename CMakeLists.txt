cmake_minimum_required(VERSION 3.12)
project(PixelTransformers VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(pixel_transformers_demo
    src/reachability.cpp
    src/brute_genius.cpp
    src/camera_envelope.cpp
    src/main.cpp
)

target_include_directories(pixel_transformers_demo PRIVATE include)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(pixel_transformers_demo PRIVATE -Wall -Wextra -O2)
endif()
