#ifndef SPACEOS_FILE_SYSTEM_HPP
#define SPACEOS_FILE_SYSTEM_HPP

#include "../flags.h"

#if defined(ESP32) && defined(FILESYSTEM)

#include <SPIFFS.h>

#elif defined(ESP8266) && defined(FILESYSTEM)

#include <LittleFS.h>

/**
 * Unified filesystem for esp 8266 or esp 32
 */
class File_system {
public:
    void check_fs(void); ///check for filesystem existence

    void init_fs(void); ///initialize filesystem if not exist

    void clear_fs(void); ///delete all filesystem

    void create_file(void);

    void delete_file(void);
};

#else
#message "No filesystem to implement"
#endif
#endif
