add_executable(ui
    src/main.cpp
)

target_link_libraries(ui PRIVATE
    decoder
)
set_target_properties(ui PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin"
)