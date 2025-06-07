set(DECODER_LIB_NAME decoder)

add_library(${DECODER_LIB_NAME} STATIC
    src/DecoderImpl.cpp
    src/Utils.cpp
    src/Video.cpp
    src/Audio.cpp
)

target_link_libraries(${DECODER_LIB_NAME} PRIVATE ${FFMPEG_LIBRARIES})
target_include_directories(${DECODER_LIB_NAME}
    PUBLIC include
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)

if(ENABLE_SANITIZERS)
    target_compile_options(${DECODER_LIB_NAME} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${DECODER_LIB_NAME} PRIVATE -fsanitize=address,undefined)

    message(STATUS "Enabled AddressSanitizer in Decoder")
endif()

# Tools: Executables for testing
add_subdirectory(tools)
