cmake_minimum_required(VERSION 3.10)

project(NetworkRoutingSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(network
    main.cpp
    Node.cpp
    Graph.cpp
    Router.cpp
)

target_compile_options(network PRIVATE
    -Wall
    -Wextra
)
