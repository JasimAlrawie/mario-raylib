cmake_minimum_required(VERSION 3.20)
project(SuperMarioRaylib LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# Fetch raylib 5.5
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

# Fetch nlohmann/json
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib nlohmann_json)

set(SOURCES
    src/main.cpp
    src/classes/Animation.cpp
    src/classes/Camera.cpp
    src/classes/Collider.cpp
    src/classes/Dashboard.cpp
    src/classes/EntityCollider.cpp
    src/classes/Font.cpp
    src/classes/GaussianBlur.cpp
    src/classes/Input.cpp
    src/classes/Level.cpp
    src/classes/Menu.cpp
    src/classes/Pause.cpp
    src/classes/Sound.cpp
    src/classes/Sprite.cpp
    src/classes/Sprites.cpp
    src/classes/Spritesheet.cpp
    src/classes/Tile.cpp
    src/entities/Coin.cpp
    src/entities/CoinBox.cpp
    src/entities/CoinBrick.cpp
    src/entities/EntityBase.cpp
    src/entities/Goomba.cpp
    src/entities/Item.cpp
    src/entities/Koopa.cpp
    src/entities/Mario.cpp
    src/entities/Mushroom.cpp
    src/entities/RandomBox.cpp
    src/traits/BounceTrait.cpp
    src/traits/GoTrait.cpp
    src/traits/JumpTrait.cpp
    src/traits/LeftRightWalkTrait.cpp
)

add_executable(SuperMarioRaylib ${SOURCES})

target_include_directories(SuperMarioRaylib PRIVATE src)

target_link_libraries(SuperMarioRaylib PRIVATE raylib nlohmann_json::nlohmann_json)

if(WIN32)
    target_link_libraries(SuperMarioRaylib PRIVATE winmm gdi32 opengl32)
    # Hide console window on Release builds if desired (comment out to keep console logs)
    if(MSVC)
        set_property(TARGET SuperMarioRaylib PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
        target_compile_options(SuperMarioRaylib PRIVATE /W3 /O2 /utf-8)
    endif()
endif()

# Copy asset folders next to the compiled executable
foreach(ASSET_DIR levels sprites img sfx)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${ASSET_DIR}")
        add_custom_command(TARGET SuperMarioRaylib POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/${ASSET_DIR}"
                "$<TARGET_FILE_DIR:SuperMarioRaylib>/${ASSET_DIR}"
            COMMENT "Copying ${ASSET_DIR}/ to output directory"
        )
    endif()
endforeach()
