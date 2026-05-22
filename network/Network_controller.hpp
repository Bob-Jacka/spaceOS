#ifndef SPACEOS_NETWORK_CONTROLLER_HPP
#define SPACEOS_NETWORK_CONTROLLER_HPP

#include "../Flags.h"
#include "../Constants.hpp"

#ifdef NETWORK

#include <ESP8266WiFi.h>
#include <Hash.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_Sensor.h>

class Network_controller final {
public:
    Network_controller();

    ~Network_controller();

    void init_server(void);
};

/**
 * Initialize network server with hardcoded ssid and password
 */
void Network_controller::init_server() {
    AsyncWebServer server(80);
    WiFi.softAP(SSID, PASSWORD);
    IPAddress IP = WiFi.softAPIP();
    server.begin();
}

Network_controller::Network_controller() {
    //
}

Network_controller::~Network_controller() {
    //
}

#endif
#else
#pragma message("No Network controller to implement")

#endif
