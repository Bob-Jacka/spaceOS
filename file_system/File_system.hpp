#ifndef SPACEOS_FILE_SYSTEM_HPP
#define SPACEOS_FILE_SYSTEM_HPP

#include "../Flags.h"

#if (defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)) && defined(FILESYSTEM)

#include <SPIFFS.h>

#elif (defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)) && defined(FILESYSTEM)

#include <LittleFS.h>

#elif (defined(ESP32_FAT32) || defined(ESP8266_FAT32)) && defined(FILESYSTEM)

#include <fatfs/vfs/esp_vfs_fat.h>

#else
#pragma message("No filesystem controller to implement")
#endif

#ifdef LANG_C

#include <stdlib.h>

void check_fs(void) {
    //
}

/*
 * Initialize microcontroller filesystem and mount it 
 */
void init_fs(void) {
    #if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
    SPIFFS.begin();
    esp_err_t register_res = esp_vfs_spiffs_register();
    if (register_res == ESP_ERR_NO_MEM) {
		//TODO signalize about no memory
	} else if (register_res == ESP_ERR_INVALID_STATE) {
		//TODO signalize about wrong state
	} else if (register_res == ESP_ERR_NOT_FOUND) {
		//TODO signalize about partition for SPIFFS was not found
	} else if (register_res == ESP_FAIL) {
		//TODo signalize about mount or format fails
	}
    #endif
    
    #if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
    LittleFS.begin();
    #endif
    
    #if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

///fully cleans filesystem
void clear_fs(void) {
    #if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
    LittleFS.format();
    #endif
    
    #if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
    esp_err_t result = esp_spiffs_format();
    if (result == ESP_FAIL) {
		//TODO make extern function to signalize an error on controller with led help
	}
	esp_err_t unreg_res = esp_vfs_spiffs_unregister();
	if (unreg_res == ESP_ERR_INVALID_STATE) {
		//TODO signalize
	}
    #endif
    
    #if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

void create_file(const char* filename) {
    if (!exists_file(filename)) {
		#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
		LITTLEFS.open(filename, "w");
		#endif
		
		#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
		#endif
		
		#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
		#endif
	}
}

void delete_file(const char* path_to_file) {
    if (exists_file(path_to_file)) {
		#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
		LITTLEFS.remove(path);
		#endif
		
		#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
		#endif
		
		#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
		#endif
	}
}

bool exists_file(const char* path_to_file) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	return LITTLEFS.exists(path_to_file);
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	return false; //TODO in case mc not support this operation return false
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

void read_file(const char* path_to_file) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	LITTLEFS.open(filename, "r");
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	//
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

void write_file(const char* data) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	//
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	SPIFFS.write(data);
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

///make directory in filesystem
void mkdir(const char* path_to_dir) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	if(!exists_file(path_to_file) {
		LITTLEFS.mkdir(path_to_dir);
	} else {
		//
	}
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

///remove directory from filesystem
void rmdir(const char* path_to_dir) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	if(exists_file(path_to_file) {
		LITTLEFS.rmdir(path_to_dir);
	} else {
		//
	}
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

void rename_file(const char* from, const char* to) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	LITTLEFS.rename(from, to);
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

void list_dir_files(const char* dir_name) {
	#if defined(ESP32_LITTLEFS) || defined(ESP8266_LITTLEFS)
	#endif
	
	#if defined(ESP32_SPIFFS) || defined(ESP8266_SPIFFS)
	#endif
	
	#if defined(ESP32_FAT32) || defined(ESP8266_FAT32)
    #endif
}

//C style filesystem for microcontrollers
typedef struct {
	void (*check_fs)(void);
	void (*init_fs)(void); //initialize and mount filesystem
	void (*clear_fs)(void);
	
	void (*create_file)(const char*);
	void (*delete_file)(const char*); //delete file from filesystem
	void (*read_file)(const char*);
	void (*write_file)(const char*); //write to file
	
	bool (*exists_file)(const char*); //check for file existance
	void (*rename_file)(const char*, const char*);
	
	//directory functionality
	void (*mkdir)(const char*);
	void (*rmdir)(const char*);
	void (*list_dir_files)(const char*);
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
		fs->exists_file = exists_file;
		fs->rmdir = rmdir;
		fs->mkdir = mkdir;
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

void File_system_controller::check_fs(void) const {
    //
}

void File_system_controller::init_fs(void) const {
    //
}

void File_system_controller::clear_fs(void) const {
    //
}

void File_system_controller::create_file(void) const {
    //
}

void File_system_controller::delete_file(void) const {
    //
}

File_system_controller::File_system_controller() const {
    //
}

File_system_controller::~File_system_controller() const {
	
    //
}

void list_dir(fs::FS &fs, const char *dirname, uint8_t levels) const {
  Serial.printf("Folder entrance \"%s\":\n", dirname);
 
  File root = fs.open(dirname);
  if (!root) {
    Serial.println("\t- cannot open folder");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("\t- is not a folder");
    return;
  }
 
  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.print("\tFolder: ");
      Serial.println(file.name());
      if (levels) {
        listDir(fs, file.path(), levels - 1);
      }
    } else {
      Serial.print("\tFile: ");
      Serial.print(file.name());
      Serial.print("\tSize: ");
      Serial.println(file.size());
    }
    file = root.openNextFile();
  }
}
 
void create_dir(fs::FS &fs, const char *path) const {
  Serial.printf("Создание папки \"%s\"\n", path);
  if (fs.mkdir(path)) {
    Serial.println("\t- Folder created");
  } else {
    Serial.println("\t- Cannot create folder");
  }
}
 
void remove_dir(fs::FS &fs, const char *path) const {
  Serial.printf("Folder deletion \"%s\"\n", path);
  if (fs.rmdir(path)) {
    Serial.println("\t- Folder deleted");
  } else {
    Serial.println("\t- cannot open folder for read");
  }
}
 
void read_file(fs::FS &fs, const char *path) const {
  Serial.printf("File read \"%s\":\n", path);
 
  File file = fs.open(path);
  if (!file || file.isDirectory()) {
    Serial.println("\t- cannot open file for read (directory)");
    return;
  }
 
  Serial.println("\t- file entrance:");
  while (file.available()) {
    Serial.write(file.read());
  }
  file.close();
}
 
void write_file(fs::FS &fs, const char *path, const char *message) const {
  Serial.printf("Write file \"%s\":\n", path);
 
  File file = fs.open(path, FILE_WRITE);
  if (!file) {
    Serial.println("\t- cannot open file for write");
    return;
  }
  if (file.print(message)) {
    Serial.println("\t- file written");
  } else {
    Serial.println("\t- write failed");
  }
  file.close();
}

void rename_file(fs::FS &fs, const char *path1, const char *path2) const {
  Serial.printf("File renaming \"%s\" в \"%s\":\n", path1, path2);
  if (fs.rename(path1, path2)) {
    Serial.println("\t- File renamed");
  } else {
    Serial.println("\t- operation failed");
  }
}
 
void delete_file(fs::FS &fs, const char *path) const {
  Serial.printf("File delete \"%s\":\n", path);
  if (fs.remove(path)) {
    Serial.println("\t- file deleted");
  } else {
    Serial.println("\t- deletion failed");
  }
}

#endif
#endif
