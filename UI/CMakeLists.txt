find_package(SDL2 REQUIRED)

set(UI_HEADERS
        include/UI/Window.h
)

set(UI_SRC
        src/Window.cpp
)

add_library(ui STATIC
        ${UI_HEADERS}
        ${UI_SRC}
)

target_link_libraries(ui PUBLIC
        decoder
        SDL2::SDL2
)
target_include_directories(ui PUBLIC
        include
        ${SDL2_INCLUDE_DIRS}
)

set(UI_LIBRARIES
        ui
        SDL2::SDL2
)


### PLAYGROUND TO TEST OUT STUFF RELATED TO UI ###
add_executable(playground
        src/playground.cpp
)
target_include_directories(playground PUBLIC
        include
        ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(playground PUBLIC
        ui
        decoder
        SDL2::SDL2
)

set_target_properties(playground PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin"
)

