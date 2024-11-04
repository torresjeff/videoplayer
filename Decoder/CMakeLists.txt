set(DECODER_LIB_NAME decoder)

add_library(${DECODER_LIB_NAME} STATIC
    src/Decoder.cpp
    src/Utils.cpp
)

target_link_libraries(${DECODER_LIB_NAME} PRIVATE ${FFMPEG_LIBRARIES})
target_include_directories(${DECODER_LIB_NAME}
    PUBLIC include ${FFMPEG_INCLUDE_DIRS}
)

# Tools: Executables for testing
add_subdirectory(tools)
