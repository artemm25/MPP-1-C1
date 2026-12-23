cmake_minimum_required(VERSION 3.16)
project(workshop LANGUAGES CXX)

add_executable(workshop main.cpp)
set_target_properties(workshop PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

include(CTest)
if(BUILD_TESTING)
    foreach(sample IN ITEMS five empty blank no_final_lf crlf)
        add_test(NAME ${sample} COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAM=$<TARGET_FILE:workshop>"
            "-DSAMPLE=${sample}"
            "-DPREFIX=INPUT"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check.cmake")
    endforeach()
endif()
