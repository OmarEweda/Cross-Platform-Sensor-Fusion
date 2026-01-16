cmake_minimum_required(VERSION 3.14)
project(Cross-Platform_Embedded_Sensor_Fusion_Service)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Global Compiler Flags
add_compile_options(-Wall -Wextra -Wpedantic -Werror)

# Dependencies
find_package(Threads REQUIRED)

# Core Library
add_library(fusion_core STATIC
    src/drivers/sensor_sim.cpp
    src/fusion/data_fusion.cpp
)

# Platform-Specific Settings
if(CMAKE_SYSTEM_NAME STREQUAL "QNX")
    message(STATUS "Configuring for QNX Neutrino RTOS")
    target_compile_definitions(fusion_core PUBLIC PLATFORM_QNX)
    set(OS_LIBS socket m) 
else() # Default to Linux
    message(STATUS "Configuring for Linux")
    target_compile_definitions(fusion_core PUBLIC PLATFORM_LINUX)
    set(OS_LIBS rt)
endif()

# Configure fusion_core
target_include_directories(fusion_core PUBLIC include src)
target_link_libraries(fusion_core PUBLIC Threads::Threads ${OS_LIBS})

# Main Executable
add_executable(embedded_service src/main.cpp)
target_link_libraries(embedded_service PRIVATE fusion_core)

# Unit Tests
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    enable_testing()
    find_package(GTest REQUIRED)

    add_executable(unit_tests tests/test_fusion.cpp)
    target_link_libraries(unit_tests 
        PRIVATE 
        fusion_core
        GTest::GTest 
        GTest::Main 
        GTest::gmock
    )
    add_test(NAME FusionLogicTest COMMAND unit_tests)
else()
    message(STATUS "Skipping Unit Tests for QNX Build (Targeting Hardware)")
endif()