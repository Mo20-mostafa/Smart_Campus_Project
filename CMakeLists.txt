cmake_minimum_required(VERSION 3.28)
project(Smart_Campus_Project)

set(CMAKE_CXX_STANDARD 17)

add_executable(Smart_Campus_Project
        main.cpp
        src/Modules/Resource.cpp
        src/Modules/Hardware.cpp
        src/Modules/Hardware.h
        src/Modules/Food.cpp
        src/Modules/Food.h
        src/Modules/Media.cpp
        src/Modules/Media.h
        src/Modules/User.h
        src/Modules/Staff.h
        src/Modules/Student.h
        src/Modules/OrderItem.h
        src/Modules/Order.h
        src/Modules/Order.cpp
        src/Modules/Payment.h
)