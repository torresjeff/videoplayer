find_package(SDL2 REQUIRED)

set(UI_HEADERS
        include/UI/Window.h
        include/UI/VideoRenderer.h
        include/UI/App.h
)

set(UI_SRC
        src/Window.cpp
        src/VideoRenderer.cpp
        src/App.cpp
        src/Events.cpp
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
add_executable(play
        src/bin/play/main.cpp
        src/bin/play/VideoPlayerApp.cpp
)
target_include_directories(play PUBLIC
        include
        ${SDL2_INCLUDE_DIRS}
)

target_link_libraries(play PUBLIC
        ui
        decoder
        SDL2::SDL2
)

set_target_properties(play PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin"
)

# Info.plist file must be located where the binary is located for it to be picked up.
set(INFO_PLIST_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist")

add_custom_command(
        TARGET play POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${INFO_PLIST_SOURCE}
        $<TARGET_FILE_DIR:play>/Info.plist
        COMMENT "Copying Info.plist to executable directory"
)