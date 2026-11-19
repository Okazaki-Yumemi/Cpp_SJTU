cmake_minimum_required(VERSION 3.16)

project(kfc_order LANGUAGES CXX)

# Default to Debug when using a single-configuration generator.
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        Debug Release RelWithDebInfo MinSizeRel)
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(main
    main.cpp
    tools.cpp
    alloc-monitor.cpp
    tools.h
    alloc-monitor.h
)

set_target_properties(main PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
    OUTPUT_NAME main
    SUFFIX ".exe"
)

if(MSVC)
    target_compile_options(main PRIVATE /W3 /utf-8)
else()
    target_compile_options(main PRIVATE -Wall "$<$<CONFIG:Debug>:-O0>")
endif()

add_custom_target(run
    COMMAND "${CMAKE_COMMAND}" -E echo "... Here comes your program ..."
    COMMAND "$<TARGET_FILE:main>"
    DEPENDS main
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    USES_TERMINAL
    VERBATIM
)
