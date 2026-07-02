# core cmake
add_library(calorie_core STATIC # static correct choice here since calorie core is a pure logic and engine layer
    src/ImagePreprocess.cpp # static means that the generated object files will be bundled together into the final binary
    src/FoodLookup.cpp
    src/NutritionModel.cpp
    src/BarcodeNormalization.cpp
    src/BarcodeValidation.cpp
)

target_include_directories(calorie_core # where should the compiler look for headers, tells cmake to add directories to compiler's -I include path
    PUBLIC # who should be allowed to see those headers
        ${CMAKE_CURRENT_SOURCE_DIR}/include # {CMAKE_CURRENT_SOURCE_DIR} = current dir where this CMakeLists.txt is, /include = where the headers are (the .h files)
) # if you link to this target (anything in calorie_core), the headers inside the include dir are part of its API

target_compile_features(calorie_core PUBLIC cxx_std_20) # set per target standard