#ifndef FLAGS
#define FLAGS

typedef const unsigned int Pin; ///alias for int value for pin on board

//Language block:
#define LANG_C //usual c language
//#define LANG_CCPP //c with classes

//Flags for platform chip:
//#define ESP8266
#define ESP32

//Other flags for functionality:
#define BLUETOOTH_CLASSIC ///classic energy bluetooth version
//#define BLUETOOTH_LE ///low energy bluetooth version
#define NETWORK

#define FILESYSTEM ///filesystem depends on chip controller

#ifdef FILESYSTEM
//filesystem flags:
#ifdef ESP32
//#define ESP32_SPIFFS
#define ESP32_LITTLEFS
//#define ESP32_FAT32
#endif

#ifdef ESP8266
//#define ESP8266_SPIFFS
//#define ESP8266_LITTLEFS
//#define ESP8266_FAT32
#endif
#endif

//#define PERIPHERAL ///other peripheral interface controller

#endif
