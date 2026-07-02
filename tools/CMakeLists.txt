# tools CMake
find_package(OpenCV REQUIRED)

add_executable(debug_video
    debug_video.cpp
)

target_link_libraries(debug_video
    PRIVATE
        opencv_core
        opencv_videoio
        opencv_imgproc
        opencv_highgui
        opencv_barcode
)

target_compile_features(debug_video PRIVATE cxx_std_20)
