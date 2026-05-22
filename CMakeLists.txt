cmake_minimum_required(VERSION 3.31)
project(spaceOS)

set(CMAKE_CXX_STANDARD 20)

add_executable(spaceOS
        main.cpp
        Task.hpp
        Scheduler.hpp
        Mutex.hpp
        Timer.hpp
        network/Network_controller.hpp
        file_system/File_system.hpp
        bluetooth/Bluetooth_controller.hpp
        Constants.hpp
        peripherals/Peripheral_controller.hpp
)
