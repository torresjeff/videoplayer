cmake_minimum_required(VERSION 3.29)
project(videodecoding)

set(CMAKE_CXX_STANDARD 20)

option(ENABLE_SANITIZERS "Enable Clang/GCC sanitizers" ON)

if(ENABLE_SANITIZERS)
    set(SANITIZER_FLAGS "-fsanitize=address,undefined -fno-omit-frame-pointer")

    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${SANITIZER_FLAGS}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${SANITIZER_FLAGS}")
endif()

# SDL2
find_package(SDL2 REQUIRED)

if (SDL2_FOUND)
    message(STATUS "=> SDL2 found 🚀")
    message(STATUS "=> SDL2_LIBRARIES: ${SDL2_LIBRARIES}")
    message(STATUS "=> SDL2_INCLUDE_DIRS: ${SDL2_INCLUDE_DIRS}")
endif ()

# FFmpeg
include(${CMAKE_SOURCE_DIR}/cmake/ffmpeg.cmake)

add_subdirectory(Decoder)
add_subdirectory(UI)
add_subdirectory(VideoPlayer)