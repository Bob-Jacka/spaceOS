#ifndef SPACEOS_NETWORK_CONTROLLER_HPP
#define SPACEOS_NETWORK_CONTROLLER_HPP

#include "../flags.h"

#ifdef NETWORK
// Import required libraries
#include <ESP8266WiFi.h>
#include <Hash.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_Sensor.h>

const char *ssid = "ESP-Access-Point";
const char *password = "123456789";

class Network_controller {
    void init_server(void);
};

/**
 * Initialize network server
 */
void Network_controller::init_server() {
    AsyncWebServer server(80);
    WiFi.softAP(ssid, password);
    IPAddress IP = WiFi.softAPIP();
    server.begin();
}

#endif
#else
#message "No Network controller to implement"

#endif
