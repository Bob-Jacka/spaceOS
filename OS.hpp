#ifndef SPACEOS_OS_HPP
#define SPACEOS_OS_HPP

#include "Scheduler.hpp"
#include "Constants.hpp" //os flags and constants

#if defined(BLUETOOTH_CLASSIC) || defined(BLUETOOTH_LE)
#pragma message "Using Bluetooth controller"

#include "bluetooth/Bluetooth_controller.hpp"

Bluetooth_controller* b_controller;

#endif

#if defined(ESP32) || defined(ESP8266)
#pragma message "Using Filesystem controller"

#include "file_system/File_system.hpp"

File_system_controller* file_system_controller;

#endif

#ifdef NETWORK
#pragma message "Using Network controller"

#include "network/Network_controller.hpp"

Network_controller* net_controller;

#endif

//TODO refactor method
void os_init() {
    digitalWrite(LED_PIN, HIGH); //add sign to user
#ifdef NETWORK
    net_controller->init_server();
#endif
#if defined(BLUETOOTH_CLASSIC) || defined(BLUETOOTH_LE)
    b_controller->connect_device();
#endif
#if defined(ESP32) || defined(ESP8266)
    file_system_controller->init_fs();
#endif
    digitalWrite(LED_PIN, LOW); //add sign to user
}

#endif
