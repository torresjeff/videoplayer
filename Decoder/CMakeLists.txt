set(DECODER_HEADERS
    "include/Decoder/decoder.h"
)

set(DECODER_SRC
    "src/decoder.cpp"
)

add_library(decoder STATIC
    ${DECODER_HEADERS}
    ${DECODER_SRC}
)
target_link_libraries(decoder PRIVATE
    PkgConfig::FFMPEG
)
target_include_directories(decoder PUBLIC
    include
    PRIVATE
    ${FFMPEG_INCLUDE_DIRS}
)

set(DECODING_LIBRARIES
    decoder
    PkgConfig::FFMPEG
)

##### EXECUTABLE FOR TESTING #####

### PRINT FRAME METADATA ###
add_executable(framedata
    src/framedata/main.cpp
)
target_link_libraries(framedata PRIVATE
    ${DECODING_LIBRARIES}
)

set(OUTPUT_BIN_DIR "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin")
set_target_properties(framedata PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
)

### TRANSCODE VIDEO ###
add_executable(transmux
        src/transmux/main.cpp
)
target_link_libraries(transmux PRIVATE
    ${DECODING_LIBRARIES}
)
set_target_properties(transmux PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
)