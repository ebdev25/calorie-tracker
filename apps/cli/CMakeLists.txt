add_executable(calorie_cli # composition point for app, telling cmake that the target has a main() and produces a binary to run, gives cmake a build graph node
    main.cpp # all libraries link into here
)

target_link_libraries(calorie_cli # this means calorie_cli gets the object code from calorie_core and calorie_platform_linux
    PRIVATE # the cli is linked to the libraries, not the headers, the headers themselves are made visible only if the libraries expose them via PUBLIC/INTERFACE
        calorie_core
        calorie_platform_linux
) # e.g. calorie_core is linked here: calorie_cli -> calorie_core, thus cmake auto adds -Icore/include to the cli compilation command
# thus, #include <calorie/Camera.h> would work in calorie_cli's main.cpp

target_compile_features(calorie_cli PRIVATE cxx_std_20) # set standard at target