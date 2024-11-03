function(CreateTool filename)
    get_filename_component(TOOL_EXE_NAME ${filename} NAME_WLE)

    add_executable(${TOOL_EXE_NAME} ${filename})
    target_link_libraries(${TOOL_EXE_NAME} PRIVATE ${FFMPEG_LIBRARIES})
    target_include_directories(${TOOL_EXE_NAME} PRIVATE ${FFMPEG_INCLUDE_DIRS})
endfunction()

CreateTool(framedata.cpp)
CreateTool(transmux.cpp)
