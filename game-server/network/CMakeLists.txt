file(GLOB_RECURSE NETWORK_SOURCES "src/*.cpp")

add_library(network STATIC ${NETWORK_SOURCES})

target_include_directories(network PUBLIC 
    include 
    ${CMAKE_CURRENT_BINARY_DIR}/.. # Allows finding bomberman.pb.h
)

# network needs the proto headers and types
target_link_libraries(network PUBLIC proto_gen)