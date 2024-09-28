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


##### EXECUTABLE FOR TESTING #####
add_executable(decoder_test
    src/main.cpp
)
target_link_libraries(decoder_test PRIVATE
    decoder
    PkgConfig::FFMPEG
)
set_target_properties(decoder_test PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin"
)