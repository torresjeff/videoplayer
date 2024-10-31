set(DECODER_HEADERS
        include/Decoder/Decoder.h
        include/Decoder/IPlaybackCallbacks.h
        include/Decoder/Video.h
        include/Decoder/Audio.h
        src/Utils.h
)

set(DECODER_SRC
        src/Decoder.cpp
        src/Utils.cpp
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

set(DECODER_LIBRARIES
    decoder
    PkgConfig::FFMPEG
)

set(DECODER_INCLUDE_DIRS
    "include/"
)

##### EXECUTABLES FOR TESTING #####

### PRINT FRAME METADATA ###
add_executable(framedata
        src/bin/framedata.cpp
)
target_link_libraries(framedata PRIVATE
    ${DECODER_LIBRARIES}
)

set(OUTPUT_BIN_DIR "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin")
set_target_properties(framedata PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
)

### TRANSCODE VIDEO ###
add_executable(transmux
        src/bin/transmux.cpp
)
target_link_libraries(transmux PRIVATE
    ${DECODER_LIBRARIES}
)
set_target_properties(transmux PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
)