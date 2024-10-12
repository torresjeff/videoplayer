set(UI_HEADERS
#        "include/UI/button.h"
)

set(UI_SRC
        "src/Surface.cpp"
        #        "src/button.cpp"
)
add_library(ui STATIC
    ${UI_HEADERS}
    ${UI_SRC}
)

target_link_libraries(ui PRIVATE
    decoder
    ${DECODING_LIBRARIES}
    ${SDL2_LIBRARIES}
)
target_include_directories(ui PUBLIC
        include
        PRIVATE
        ${DECODER_INCLUDE_DIRS}
        ${SDL2_INCLUDE_DIRS}
)

set(UI_LIBRARIES
    ui
    ${SDL2_LIBRARIES}
)

set_target_properties(ui PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin"
)

### PLAYGROUND TO TEST OUT STUFF RELATED TO UI ###
add_executable(playground
        src/playground.cpp
)

target_link_libraries(playground PUBLIC
    decoder
)