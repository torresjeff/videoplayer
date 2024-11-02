set(EXECUTABLE_NAME VideoPlayer)

add_executable(${EXECUTABLE_NAME}
    src/main.cpp
    src/App.cpp
    src/VideoPlayerApp.cpp
    src/VideoRenderer.cpp
    src/Window.cpp
    src/Events.cpp
)

target_link_libraries(${EXECUTABLE_NAME} PRIVATE SDL2::SDL2 decoder)

# Apple specificities
if(${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    # Info.plist file must be located where the binary is located for it to be picked up.
    set(INFO_PLIST_SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/apple/Info.plist")

    add_custom_command(
        TARGET ${EXECUTABLE_NAME}
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        ${INFO_PLIST_SOURCE}
        $<TARGET_FILE_DIR:${EXECUTABLE_NAME}>/Info.plist
        COMMENT "Copying Info.plist to executable directory"
    )
endif()

# ivanyeo: I'm not very clear on what the intention of the UI library is meant to deliver externally;
# Seems like you can keep it purely internal which is what I'll be doing for now.
#
# UI library
#set(UI_LIB_NAME ui)
#add_library(${UI_LIB_NAME} STATIC)
#target_include_directories(${UI_LIB_NAME} PUBLIC include)
