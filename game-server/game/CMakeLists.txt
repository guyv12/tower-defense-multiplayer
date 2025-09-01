target_compile_definitions(game PUBLIC
    DEFAULT_MAP_PATH="${CMAKE_SOURCE_DIR}/utils/game.map"
)


# Build game logic as a static library
add_library(game STATIC
    src/game_data.cpp
    src/game_map.cpp
    src/game_object.cpp
    src/game_vector.cpp
)

# Include paths for game headers
target_include_directories(game PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Ensure C++17 (or higher) for vectors etc.
target_compile_features(game PUBLIC cxx_std_17)
