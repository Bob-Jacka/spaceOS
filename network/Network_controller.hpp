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

#ifdef LANG_C

void init_server() {
    AsyncWebServer server(80);
    WiFi.softAP(SSID, PASSWORD);
    IPAddress IP = WiFi.softAPIP();
    server.begin();
}

typedef struct {
	//methods:
	void (*init_server)(void);
} Network_controller;

//Create and initialize network controller
Network_controller * create_net_controller() {
	Network_controller *net_controller = (Network_controller*) malloc(sizeof(Network_controller)); //object like structure for network
	net_controller->init_server = init_server;
	return net_controller;
}

#endif //end of c style net controller

#ifdef LANG_CPP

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

#endif
#else
#pragma message("No Network controller to implement")

#endif
