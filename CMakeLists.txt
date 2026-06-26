cmake_minimum_required(VERSION 3.10)
project(AStarVisualizer LANGUAGES CXX)

# Require C++17 for std::shuffle and other modern features
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(astar_visualizer
    main.cpp
    grid.cpp
    pathfinder.cpp
)
