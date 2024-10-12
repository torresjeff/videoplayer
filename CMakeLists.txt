cmake_minimum_required(VERSION 3.29)
project(videodecoding)

set(CMAKE_CXX_STANDARD 20)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/$<CONFIG>)

# Find FFmpeg packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavcodec
    libavformat
    libavutil
    libswscale
)

pkg_check_modules(SDL2 REQUIRED
    sdl2
)

add_subdirectory(Decoder)
add_subdirectory(UI)