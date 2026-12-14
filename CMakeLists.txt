cmake_minimum_required(VERSION 3.21)

project(GameProgrammingFinalProject
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(yaml-cpp CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(SDL2 CONFIG REQUIRED)
find_package(sdl2-image CONFIG REQUIRED)
find_package(sdl2-mixer CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)

add_executable(yaml_demo
    src/main.cpp
    src/BodyComponent.cpp
    src/SpriteComponent.cpp
    src/ControllerComponent.cpp
    src/BehaviorComponent.cpp
    src/Library.cpp
    src/Engine.cpp
    src/AssetManager.cpp
    src/View.cpp
    src/IngredientComponent.cpp
    src/SaveManager.cpp
    src/LevelManager.cpp
    src/UIManager.cpp
    src/Pathfinding.cpp
)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})

target_include_directories(yaml_demo PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(yaml_demo PRIVATE
    yaml-cpp
    SDL2::SDL2
    SDL2::SDL2_image
    nlohmann_json::nlohmann_json
    box2d::box2d
    SDL2::SDL2_mixer
    SDL2::SDL2main
)