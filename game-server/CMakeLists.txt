cmake_minimum_required(VERSION 3.20)
project(bomberman-server)

# Force Debug symbols if no build type is specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Protobuf
find_package(Protobuf REQUIRED)

# 1. Generate Proto Sources
# We put them in a dedicated 'generated' folder in the build directory
set(PROTO_FILE "${CMAKE_CURRENT_SOURCE_DIR}/shared/proto/bomberman.proto")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")

protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS ${PROTO_FILE})

# 2. Create the Proto Library
# This allows us to link against the generated code easily
add_library(proto_gen STATIC ${PROTO_SRCS} ${PROTO_HDRS})
target_link_libraries(proto_gen PUBLIC protobuf::libprotobuf)
target_include_directories(proto_gen PUBLIC ${CMAKE_CURRENT_BINARY_DIR})

# 3. Add Subdirectories
add_subdirectory(network)
# add_subdirectory(game) # Add this once game/CMakeLists.txt exists

# 4. Main Executable
add_executable(bomberman-server main.cpp)

# Link everything together
target_link_libraries(bomberman-server PRIVATE 
    network 
    proto_gen
)

# Ensure debug info is maximized for GCC/Clang
target_compile_options(bomberman-server PRIVATE $<$<CONFIG:Debug>:-g3 -O0>)