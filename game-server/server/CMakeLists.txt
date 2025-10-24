add_library(server STATIC
    src/client_handler.c
    src/client.c
    src/event.c
    src/eventq.c
    src/lobby.c
    src/server.c
    src/socket_util.c
)

target_include_directories(server PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/game/include  # needed for C API headers
)

# Make server library depend on game library
target_link_libraries(server PUBLIC game pthread)
