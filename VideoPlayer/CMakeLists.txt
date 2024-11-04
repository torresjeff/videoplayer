set(VIDEO_PLAYER_EXE_NAME VideoPlayer)

# CMake generates a folder with the name "VideoPlayer" where it holds all the Make/Ninja files for this project, so if we don't set the output
# name of the binary to something different than "VideoPlayer" it will conflict at the moment of linking. See: https://stackoverflow.com/a/75474627
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(${VIDEO_PLAYER_EXE_NAME}
    src/main.cpp
    src/VideoPlayerApp.cpp
    src/App.cpp
)

target_link_libraries(${VIDEO_PLAYER_EXE_NAME} PRIVATE SDL2::SDL2 ui decoder)

# TODO: Switch/merge this with a proper build + packager in the future.
# Apple specificities
if(${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    # Info.plist file must be located where the binary is located for it to be picked up.
    set(INFO_PLIST_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/apple/Info.plist")

    add_custom_command(
        TARGET ${VIDEO_PLAYER_EXE_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${INFO_PLIST_SOURCE}
        $<TARGET_FILE_DIR:${VIDEO_PLAYER_EXE_NAME}>/Info.plist
        COMMENT "Copying Info.plist to executable directory"
    )
endif()
