set(UI_LIB_NAME ui)

add_library(${UI_LIB_NAME} STATIC
    src/Window.cpp
    src/MiniUI.cpp
    src/UIComponentRegistry.cpp
    src/VideoRenderer.cpp
    src/Events.cpp
    src/AudioRenderer.cpp
)

target_include_directories(${UI_LIB_NAME} PUBLIC include)
target_link_libraries(${UI_LIB_NAME} PRIVATE SDL2::SDL2 decoder)
