#include "Flags.h"

#if defined(BLUETOOTH_CLASSIC) || defined(BLUETOOTH_LE)
#pragma message "Using Bluetooth controller"

#include "bluetooth/Bluetooth_controller.hpp"

Bluetooth_controller b_controller;

#endif

#if defined(ESP32) || defined(ESP8266)
#pragma message "Using Filesystem controller"

#include "file_system/File_system.hpp"

File_system file_system;

#endif

#ifdef NETWORK
#pragma message "Using Network controller"

#include "network/Network_controller.hpp"

Network_controller net_controller;

#endif

//Main logic of the program

void setup() {
    //
}

[[noreturn]] void loop() {
    while (true);
}
