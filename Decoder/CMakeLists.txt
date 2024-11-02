set(DECODER_LIB_NAME decoder)

add_library(${DECODER_LIB_NAME} STATIC
    src/Decoder.cpp
    src/Utils.cpp
)

target_link_libraries(${DECODER_LIB_NAME} PRIVATE ${FFMPEG_LIBRARIES})
target_include_directories(${DECODER_LIB_NAME}
    PUBLIC include
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)


# ivanyeo: I'm leaving these out for now; But we might want to put this in a tools folder for clarity;
# I'm assuming the 'bin' folder is a tools folder for now.

##### EXECUTABLES FOR TESTING #####

### PRINT FRAME METADATA ###
#add_executable(framedata
#    src/bin/framedata.cpp
#)
#target_link_libraries(framedata PRIVATE
#    ${DECODER_LIBRARIES}
#)
#
#set(OUTPUT_BIN_DIR "${CMAKE_SOURCE_DIR}/build/$<CONFIG>/bin")
#set_target_properties(framedata PROPERTIES
#    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
#)

### TRANSCODE VIDEO ###
#add_executable(transmux
#    src/bin/transmux.cpp
#)
#target_link_libraries(transmux PRIVATE
#    ${DECODER_LIBRARIES}
#)
#set_target_properties(transmux PROPERTIES
#    RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_BIN_DIR}
#)
