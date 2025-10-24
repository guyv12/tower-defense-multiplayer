cmake_minimum_required(VERSION 3.16)
project(TowerDefense LANGUAGES C CXX)

add_subdirectory(game)
add_subdirectory(server)

add_executable(TowerDefenseServer main.cpp)

target_include_directories(TowerDefenseServer PRIVATE
    game/include
    server/include
)

target_link_libraries(TowerDefenseServer PRIVATE server game pthread)
set_target_properties(TowerDefenseServer PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES)
