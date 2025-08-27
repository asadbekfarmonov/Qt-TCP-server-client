cmake_minimum_required(VERSION 3.16)
project(TCPServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(TCPServer
    main.cpp
    mainwindow.cpp
    mainwindow.h
    common.h
)

target_link_libraries(TCPServer PRIVATE Qt6::Widgets Qt6::Network)
