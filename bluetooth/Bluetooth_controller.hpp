#ifndef SPACEOS_BLUETOOTH_CONTROLLER_HPP
#define SPACEOS_BLUETOOTH_CONTROLLER_HPP

#include "../Flags.h"
#include "../Constants.hpp"

#ifdef BLUETOOTH_CLASSIC

#include <BluetoothSerial.h>

#if defined(BLUETOOTH_LE)

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#endif

class Bluetooth_controller final {
public:
    Bluetooth_controller();

    ~Bluetooth_controller();

    void connect_device(void);
};

/**
 * Initialize bluetooth
 */
void Bluetooth_controller::connect_device() {
#ifdef BLUETOOTH_LE
    BLEDevice::init(BLUETOOTH_DEVICE_NAME);
    BLEServer *p_server = BLEDevice::createServer();
    BLEService *p_service = p_server->createService(SERVICE_UUID);
    BLECharacteristic *p_characteristic = p_service->createCharacteristic(
            CHARACTERISTIC_UUID,
            BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
    );

    p_characteristic->setValue("");
    p_service->start();

    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(true);
    pAdvertising->setMinPreferred(0x06);
    pAdvertising->setMinPreferred(0x12);
    BLEDevice::startAdvertising();
#elif defined(BLUETOOTH_CLASSIC)
    //TODO
#endif
}

#endif
#else
#pragma message("No bluetooth controller to implement")

#endif
