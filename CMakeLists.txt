cmake_minimum_required(VERSION 3.16)
project(tcp_chat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_library(chat_common STATIC
        src/protocol.cpp
        src/recv_all.cpp
        src/recv_frame.cpp
        src/send_all.cpp
        src/send_frame.cpp
)
target_include_directories(chat_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(server
        src/server.cpp
        src/server_session.cpp
        src/history.cpp
)
target_link_libraries(server PRIVATE chat_common Threads::Threads)

add_executable(client
        src/client.cpp
        src/client_session.cpp
)
target_link_libraries(client PRIVATE chat_common Threads::Threads)