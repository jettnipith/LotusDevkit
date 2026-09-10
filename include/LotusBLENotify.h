#ifndef LOTUS_BLE_NOTIFY_H
#define LOTUS_BLE_NOTIFY_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <atomic>

namespace LotusBLENotify {
static BLEServer *server = nullptr;
static BLECharacteristic *characteristic = nullptr;
static BLE2902 *subscription = nullptr;
static std::atomic<bool> connected(false);

class ServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *) override {
    connected.store(true);
  }

  void onDisconnect(BLEServer *bleServer) override {
    connected.store(false);
    subscription->setNotifications(false);
    bleServer->startAdvertising();
  }
};

inline void begin(const String &name) {
  if (server != nullptr) return;
  BLEDevice::init(name.c_str());
  server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());
  BLEService *service = server->createService("4fafc201-1fb5-459e-8fcc-c5c9c331914b");
  characteristic = service->createCharacteristic(
    "beb5483e-36e1-4688-b7f5-ea07361b26a8",
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  subscription = new BLE2902();
  characteristic->addDescriptor(subscription);
  service->start();
  BLEAdvertising *advertising = server->getAdvertising();
  advertising->addServiceUUID(service->getUUID());
  advertising->setScanResponse(true);
  advertising->start();
}

inline bool isConnected() {
  return connected.load();
}

// Send a byte stream in packets compatible with the default ATT MTU (23).
// The receiver must reassemble packets before decoding UTF-8 text.
inline void notify(const String &data) {
  if (!characteristic || !isConnected() || !subscription->getNotifications()) return;
  for (size_t offset = 0; offset < data.length(); offset += 20) {
    if (!isConnected() || !subscription->getNotifications()) return;
    size_t length = data.length() - offset;
    if (length > 20) length = 20;
    uint8_t packet[20];
    memcpy(packet, data.c_str() + offset, length);
    characteristic->setValue(packet, length);
    characteristic->notify();
    delay(10);
  }
}
}

#endif
