#ifndef SPACEOS_PERIPHERAL_CONTROLLER_HPP
#define SPACEOS_PERIPHERAL_CONTROLLER_HPP

#include "../Flags.h"

#ifdef PERIPHERAL

#ifdef LANG_C
void init_peripheral(void) {
	//
}

typedef struct {
	void (*init_peripheral)(void);
} Peripheral_controller;

//Create and initialize perepheral controller
Peripheral_controller* create_per_controller() {
	Peripheral_controller* per_controller = (*Peripheral_controller) malloc(sizeof(Peripheral_controller));
	per_controller->init_peripheral = init_peripheral;
	return per_controller;
}

#endif

#ifdef LANG_CPP

class Peripheral_controller final {
    void init_peripheral();
};
#endif
#endif

#endif
