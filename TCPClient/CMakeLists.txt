cmake_minimum_required(VERSION 3.16)
project(TCPClient LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

add_executable(TCPClient
    main.cpp
    mainwindow.cpp
    mainwindow.h
    common.h
)

target_link_libraries(TCPClient PRIVATE Qt6::Widgets Qt6::Network)
