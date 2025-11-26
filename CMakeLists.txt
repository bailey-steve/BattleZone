cmake_minimum_required(VERSION 3.16)
project(BattleZone)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(SDL2 REQUIRED)
find_package(OpenGL REQUIRED)

# Include directories
include_directories(
    ${SDL2_INCLUDE_DIRS}
    ${OPENGL_INCLUDE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

# Source files
set(SOURCES
    main.cpp
    src/core/Window.cpp
    src/core/Camera.cpp
    src/core/Input.cpp
    src/renderer/Renderer.cpp
    src/game/Player.cpp
    src/game/Level.cpp
    src/game/Enemy.cpp
    src/game/Projectile.cpp
    src/game/GameState.cpp
)

# Main executable
add_executable(BattleZone ${SOURCES})

# Link libraries
target_link_libraries(BattleZone
    ${SDL2_LIBRARIES}
    ${OPENGL_LIBRARIES}
    GL
    dl
)

# Enable testing
enable_testing()

# Integration tests executable
add_executable(integration_tests
    tests/integration/test_rendering.cpp
    src/core/Window.cpp
    src/core/Camera.cpp
    src/renderer/Renderer.cpp
)

target_link_libraries(integration_tests
    ${SDL2_LIBRARIES}
    ${OPENGL_LIBRARIES}
    GL
    dl
)

add_test(NAME RenderingTests COMMAND integration_tests)

# 3D rendering tests
add_executable(test_3d_rendering
    tests/integration/test_3d_rendering.cpp
    src/core/Window.cpp
    src/core/Camera.cpp
    src/renderer/Renderer.cpp
)

target_link_libraries(test_3d_rendering
    ${SDL2_LIBRARIES}
    ${OPENGL_LIBRARIES}
    GL
    dl
)

add_test(NAME 3DRenderingTests COMMAND test_3d_rendering)
