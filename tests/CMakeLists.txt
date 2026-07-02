# tests CMake
add_executable(core_tests
    core_tests.cpp
) # tests should be built as executables with a main() to run the tests

target_link_libraries(core_tests
    PRIVATE
        calorie_core
) # only need to link calorie_core for library access for now, unless testing platform-specific features later

target_compile_features(core_tests PRIVATE cxx_std_20) # I know what this does by now

add_executable(pipeline_tests
    pipeline_tests.cpp
)

target_link_libraries(pipeline_tests
    PRIVATE
        calorie_core
        calorie_platform
)

target_compile_features(core_tests PRIVATE cxx_std_20)
target_compile_features(pipeline_tests PRIVATE cxx_std_20)