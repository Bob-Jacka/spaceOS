#ifndef FLAGS
#define FLAGS

typedef const unsigned int Pin; ///alias for int value for pin on board

//Flags for platform chip:
//#define ESP8266
#define ESP32

//Other flags for functionality:
#define BLUETOOTH_CLASSIC ///classic energy bluetooth version
//#define BLUETOOTH_LE ///low energy bluetooth version
#define NETWORK
#define FILESYSTEM ///filesystem depends on chip controller
//#define PERIPHERAL ///other peripheral interface controller

#endif