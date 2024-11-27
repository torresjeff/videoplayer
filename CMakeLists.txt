cmake_minimum_required(VERSION 3.29)
project(videodecoding)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build/$<CONFIG>)

# SDL2
find_package(SDL2 REQUIRED)

if (SDL2_FOUND)
    message(STATUS "=> SDL2 found 🚀")
    message(STATUS "=> SDL2_LIBRARIES: ${SDL2_LIBRARIES}")
    message(STATUS "=> SDL2_INCLUDE_DIRS: ${SDL2_INCLUDE_DIRS}")
endif ()

# FFmpeg
include(${CMAKE_SOURCE_DIR}/cmake/ffmpeg.cmake)

add_compile_options(-Wall -Wextra -Wpedantic)

## Set the compiler flags to enable AddressSanitizer
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -fno-omit-frame-pointer")
#set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fsanitize=address -fno-omit-frame-pointer")
#
## Link the AddressSanitizer runtime library
#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
#set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -fsanitize=address")

add_subdirectory(Decoder)
add_subdirectory(UI)