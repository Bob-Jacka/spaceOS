#ifndef SPACEOS_FILE_SYSTEM_HPP
#define SPACEOS_FILE_SYSTEM_HPP

#include "../Flags.h"

#if defined(ESP32) && defined(FILESYSTEM)

#include <SPIFFS.h>

#elif defined(ESP8266) && defined(FILESYSTEM)

#include <LittleFS.h>

#else
#pragma message("No filesystem to implement")
#endif

/**
 * Unified filesystem for esp 8266 or esp 32
 */
class File_system final {
public:
    File_system();

    ~File_system();

    void check_fs(void); ///check for filesystem existence

    void init_fs(void); ///initialize filesystem if not exist

    void clear_fs(void); ///delete all filesystem

    void create_file(void);

    void delete_file(void);
};

void File_system::check_fs(void) {
    //
}

void File_system::init_fs(void) {
    //
}

void File_system::clear_fs(void) {
    //
}

void File_system::create_file(void) {
    //
}

void File_system::delete_file(void) {
    //
}

File_system::File_system() {
    //
}

File_system::~File_system() {
    //
}

#endif
