cmake_minimum_required(VERSION 3.11)
project(game LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

set(BUILD_EXAMPLES FALSE)
set(BUILD_GAMES FALSE)
set(GLFW_BUILD_WAYLAND TRUE)
set(GLFW_BUILD_X11 FALSE)
set(GAME_PATH ${CMAKE_CURRENT_SOURCE_DIRECTORY})

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS src/*.cpp)
set(INC src/)

add_subdirectory(vendor/raylib)
add_subdirectory(vendor/entt)

add_executable(${PROJECT_NAME} ${SRC})
target_include_directories(${PROJECT_NAME} PRIVATE ${INC})
target_link_libraries(${PROJECT_NAME} PRIVATE raylib EnTT::EnTT)

