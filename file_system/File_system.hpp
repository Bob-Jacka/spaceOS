#ifndef SPACEOS_FILE_SYSTEM_HPP
#define SPACEOS_FILE_SYSTEM_HPP

#include "../Flags.h"

#if defined(ESP32) && defined(FILESYSTEM)

#include <SPIFFS.h>

#elif defined(ESP8266) && defined(FILESYSTEM)

#include <LittleFS.h>

#else
#pragma message("No filesystem controller to implement")
#endif

#ifdef LANG_C

#include <stdlib.h>

void check_fs(void) {
    //
}

void init_fs(void) {
    //
}

void clear_fs(void) {
    //
}

void create_file(void) {
    //
}

void delete_file(void) {
    //
}

void read_file(void) {
	//
}

//C style filesystem
typedef struct {
	void (*check_fs)(void);
	void (*init_fs)(void);
	void (*clear_fs)(void);
	
	void (*create_file)(void);
	void (*delete_file)(void);
	void (*ready_file)(void);
} File_system_controller;

//Create and initialize file system controller
File_system_controller* create_fs_controller() {
		File_system_controller* fs = (File_system_controller*) malloc(sizeof(File_system_controller));
		fs->check_fs = check_fs;
		fs->clear_fs = clear_fs;
		fs->create_file = create_file;
		fs->delete_file = delete_file;
		fs->read_file = read_file;
		fs->init_fs = init_fs;
		return fs;
}

#endif

//C++ style filesystem implementation
#ifdef LANG_CCPP
/**
 * Unified filesystem for esp 8266 or esp 32
 */
class File_system_controller final {
public:
    File_system_controller();

    ~File_system_controller();

    void check_fs(void); ///check for filesystem existence

    void init_fs(void); ///initialize filesystem if not exist

    void clear_fs(void); ///delete all filesystem

    void create_file(void);

    void delete_file(void);
    
    void read_file(void);
};

void File_system_controller::check_fs(void) {
    //
}

void File_system_controller::init_fs(void) {
    //
}

void File_system_controller::clear_fs(void) {
    //
}

void File_system_controller::create_file(void) {
    //
}

void File_system_controller::delete_file(void) {
    //
}

File_system_controller::File_system_controller() {
    //
}

File_system_controller::~File_system_controller() {
    //
}
#endif
#endif
