# Search for FFmpeg dynamically:
#     /opt/homebrew/Cellar/ffmpeg - Where homebrew stores the macOS M1 and above (Apple Silicon machines)
#     /usr/local/Cellar/ffmpeg    - Where homebrew stores in the older Intel based macOS

find_library(
    FFMPEG_AVFORMAT_LIB_FILE_PATH
        avformat
    PATHS
        /opt/homebrew/Cellar/ffmpeg
        /usr/local/Cellar/ffmpeg
        /home/linuxbrew/.linuxbrew/Cellar/ffmpeg/7.0_1/lib
)

if (FFMPEG_AVFORMAT_LIB_FILE_PATH)
    message(STATUS "✅ => FFMPEG_AVFORMAT_LIB_FILE_PATH: ${FFMPEG_AVFORMAT_LIB_FILE_PATH}")
else ()
    message(STATUS "🛑 => ${FFMPEG_AVFORMAT_LIB_FILE_PATH}")
endif ()

get_filename_component(FFMPEG_AVFORMAT_LIB_DIR ${FFMPEG_AVFORMAT_LIB_FILE_PATH} REALPATH)
cmake_path(GET FFMPEG_AVFORMAT_LIB_DIR PARENT_PATH FFMPEG_AVFORMAT_LIB_DIR)
cmake_path(GET FFMPEG_AVFORMAT_LIB_DIR PARENT_PATH FFMPEG_LOCAL_PATH)

set(FFMPEG_LIBDIR "${FFMPEG_LOCAL_PATH}/lib")
set(FFMPEG_INCLUDE_DIRS "${FFMPEG_LOCAL_PATH}/include")
set(FFMPEG_LIBRARIES "-L${FFMPEG_LIBDIR} -lavcodec -lavformat -lpostproc -lavdevice -lswresample -lswscale -lavfilter -lavutil")

string(STRIP "${FFMPEG_LIBRARIES}" FFMPEG_LIBRARIES)
