cmake_minimum_required(VERSION 3.10)
project(CPUSchedulerTests CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include the header file from parent directory
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/..)

# ============================================================================
# UNIT TESTS TARGET
# ============================================================================

# Source files
set(SOURCES
    unit_tests.cpp
    ../cpu_scheduler.cpp
)

# Create executable
add_executable(unit_tests ${SOURCES})

# ============================================================================
# TESTING CONFIGURATION
# ============================================================================

enable_testing()

# Add unit tests
add_test(NAME UnitTests COMMAND unit_tests)

# ============================================================================
# CUSTOM BUILD TARGETS
# ============================================================================

# Target to run unit tests
add_custom_target(run_unit_tests
    COMMAND unit_tests
    DEPENDS unit_tests
)

# ============================================================================
# COMPILER FLAGS
# ============================================================================

if(MSVC)
    target_compile_options(unit_tests PRIVATE /W4)
else()
    target_compile_options(unit_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ============================================================================
# MESSAGE SUMMARY
# ============================================================================

message(STATUS "========================================")
message(STATUS "CPU Scheduler Unit Testing Framework")
message(STATUS "========================================")
message(STATUS "Unit Tests: unit_tests")
message(STATUS "Framework: Custom (No External Dependencies)")
message(STATUS "C++ Standard: C++14")
message(STATUS "")
message(STATUS "To build and run tests:")
message(STATUS "  cmake -B build")
message(STATUS "  cmake --build build")
message(STATUS "  ctest --test-dir build --verbose")
message(STATUS "")
message(STATUS "Or use custom target:")
message(STATUS "  cmake --build build --target run_unit_tests")
message(STATUS "")
message(STATUS "Direct execution:")
message(STATUS "  ./build/unit_tests (Linux/macOS)")
message(STATUS "  .\\build\\Debug\\unit_tests.exe (Windows)")
message(STATUS "========================================")

