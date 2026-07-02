# platform/CMakeLists.txt

add_subdirectory(linux)

add_library(calorie_platform
    CameraFactory.cpp
    BarcodeScannerFactory.cpp

    common/BarcodeConfidenceFilter.cpp
    common/BarcodePipeline.cpp
)

target_link_libraries(calorie_platform
    PUBLIC
        calorie_core
        calorie_platform_linux
)

target_include_directories(calorie_platform
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(calorie_platform PUBLIC cxx_std_20)
