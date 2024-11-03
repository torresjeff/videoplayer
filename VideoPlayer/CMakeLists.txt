set(VIDEO_PLAYER_EXE_NAME VideoPlayer)

add_executable(${VIDEO_PLAYER_EXE_NAME}
    src/main.cpp
    src/VideoPlayerApp.cpp
    src/App.hpp
)

target_link_libraries(${VIDEO_PLAYER_EXE_NAME} PRIVATE ui)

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
