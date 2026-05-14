cmake_minimum_required(VERSION 3.28)
project(Smart_Campus_Project)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.11.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Smart_Campus_Project
        main.cpp
        src/Modules/Resource.cpp
        src/Modules/Hardware.cpp
        src/Modules/Food.cpp
        src/Modules/Media.cpp
        src/Modules/Order.cpp
)

target_link_libraries(Smart_Campus_Project PRIVATE Qt6::Widgets)