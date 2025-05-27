set(VIDEO_PLAYER_EXE_NAME VideoPlayer)

add_executable(${VIDEO_PLAYER_EXE_NAME}
    src/main.cpp
    src/VideoPlayerApp.cpp
    src/App.cpp
)

target_link_libraries(${VIDEO_PLAYER_EXE_NAME} PRIVATE SDL2::SDL2 ui decoder)

add_executable(NewUITest
    src/NewUITest.cpp
)
target_link_libraries(NewUITest PRIVATE SDL2::SDL2 ui decoder)
target_link_options(NewUITest PRIVATE -fsanitize=address,undefined)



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
