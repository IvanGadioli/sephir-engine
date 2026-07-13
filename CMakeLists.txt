cmake_minimum_required(VERSION 3.16)
project(sephir-engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Viewer is off by default — enable with: cmake -DBUILD_VIEWER=ON ..
# Requires raylib:  sudo pacman -S raylib
option(BUILD_VIEWER "Build the raylib viewer" OFF)

# ── nbody domain library (no external dependencies) ──────────────────────────
add_library(nbody STATIC
    src/nbody/velocity_verlet.cpp
    src/nbody/simulation.cpp
)
target_include_directories(nbody PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ── tests ─────────────────────────────────────────────────────────────────────
enable_testing()

add_executable(test_energy_conservation tests/test_energy_conservation.cpp)
target_link_libraries(test_energy_conservation PRIVATE nbody)
add_test(NAME energy_conservation COMMAND test_energy_conservation)

# ── viewer (optional) ─────────────────────────────────────────────────────────
if(BUILD_VIEWER)
    find_package(raylib REQUIRED)
    # TODO: add viz/raylib_viewer target (ADR-001 post-decision)
    message(STATUS "Viewer: raylib found — target not yet implemented")
endif()
