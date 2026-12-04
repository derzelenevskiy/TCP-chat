cmake_minimum_required(VERSION 3.28.3)
project(TCP_chat)

set(CMAKE_CXX_STANDARD 20)

find_package(Threads REQUIRED)

add_executable(server server.cpp
        src/send_all.cpp
        include/send_all.h
        src/recv_all.cpp
        include/recv_all.h
        src/send_frame.cpp
        include/send_frame.h
        include/protocol.h
        src/protocol.cpp
        include/blockingQueue.h
        include/history.h
        src/history.cpp
)
add_executable(client client.cpp
        src/send_all.cpp
        include/send_all.h
        src/recv_all.cpp
        include/recv_all.h
        src/send_frame.cpp
        include/send_frame.h
        src/recv_frame.cpp
        include/recv_frame.h
        include/protocol.h
        src/protocol.cpp
        include/blockingQueue.h
)

target_include_directories(server PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(server PRIVATE Threads::Threads)

target_include_directories(client PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(client PRIVATE Threads::Threads)