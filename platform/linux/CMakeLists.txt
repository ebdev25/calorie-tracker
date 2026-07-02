# platform/linux CMake

find_package(OpenCV REQUIRED) # locates an installed openCV instance on the system, loads metadata and makes it available to the build
# if not found, then a config error is thrown (thanks to REQUIRED keyword)

add_library(calorie_platform_linux STATIC
    CameraV4L2.cpp # naming convention, but we will be using Video4Linux2, V4L2, a linux-only kernel API, basically just a way to get frames on linux
    OpenCVCamera.cpp # beyond stub territory into useable camera now
    OpenCVBarcodeScanner.cpp # usable scanner too
)

target_include_directories(calorie_platform_linux # This line allows the linux camera to be included and properly linked into the CLI's main
    PUBLIC # expose the include directory + make visible to other users of the library like the CLI
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(calorie_platform_linux
    PRIVATE # use private here instead of public, so CameraV4L2.cpp can include calorie/... headers, platform layer shouldn't expose core as part of its API
        calorie_core
        opencv_videoio
        opencv_imgproc # finds openCV headers, CLI and core don't see openCV thanks to the PRIVATE nesting
        opencv_barcode
        opencv_highgui
) # allow CameraV4L2.cpp/h to find calorie core headers

target_compile_features(calorie_platform_linux PRIVATE cxx_std_20) # set standard at target