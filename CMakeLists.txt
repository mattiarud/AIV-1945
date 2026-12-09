
cmake_minimum_required(VERSION 4.0)

project(AIV_1945 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")

set(RAYLIB_PATH
    "C:/Dev/raylib-6.2_win64_msvc16/raylib-6.2_win64_msvc16"
    CACHE PATH "Raylib installation directory"
)

# AIV COLLECTIONS

add_library(AIV_Collections STATIC
    aiv-collections/src/aiv_vector.c
)

target_include_directories(AIV_Collections PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/aiv-collections/include"
)

# GAME

add_executable(AIV_1945
    src/main.c
    src/player.c
    src/bullet.c
    src/enemy.c
    src/collision.c
    src/explosion.c
    src/level.c
    src/ui.c
    src/audio.c
    src/menu.c
    src/perk.c
)
target_include_directories(AIV_1945 PRIVATE
    "${RAYLIB_PATH}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(AIV_1945 PRIVATE
    AIV_Collections
    "${RAYLIB_PATH}/lib/raylib.lib"
    winmm
    gdi32
    opengl32
    user32
    shell32
)

# ASSETS

add_custom_command(TARGET AIV_1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:AIV_1945>/assets"
)

# UNIT TESTING

enable_testing()

add_executable(AIV_1945_Tests
    tests/src/main.c
    tests/src/vector_test.c
    tests/src/bullet_test.c
    tests/src/player_test.c
    src/bullet.c
    src/player.c
)

target_include_directories(AIV_1945_Tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${RAYLIB_PATH}/include"
)

target_link_libraries(AIV_1945_Tests PRIVATE
    AIV_Collections
    "${RAYLIB_PATH}/lib/raylib.lib"
    winmm
    gdi32
    opengl32
    user32
    shell32
)

set_target_properties(AIV_1945_Tests PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

target_link_options(AIV_1945_Tests PRIVATE
    /INCREMENTAL:NO
    /OPT:NOREF
)

add_test(NAME AIV_1945_UnitTests
    COMMAND AIV_1945_Tests --error-on-test-fail
)
