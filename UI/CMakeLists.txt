set(UI_LIB_NAME ui)

add_library(${UI_LIB_NAME} STATIC
    src/MiniUI/Window.cpp
    src/MiniUI/MiniUI.cpp
    src/MiniUI/UIComponentRegistry.cpp
    src/MiniUI/UIComponent.cpp
    src/MiniUI/VideoRenderer.cpp
    src/MiniUI/Events.cpp
)

target_include_directories(${UI_LIB_NAME} PUBLIC include)
target_link_libraries(${UI_LIB_NAME} PRIVATE SDL2::SDL2 decoder)
