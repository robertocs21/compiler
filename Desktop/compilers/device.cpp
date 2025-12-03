#include "device.h"
#include <iostream>

void DeviceManager::addDevice(const std::string& name) {
    devices[name] = std::make_unique<Device>(name);
}

void DeviceManager::addSensor(const std::string& name, int initialValue) {
    sensors[name] = std::make_unique<Sensor>(name, initialValue);
}

Device* DeviceManager::getDevice(const std::string& name) {
    auto it = devices.find(name);
    if (it != devices.end()) {
        return it->second.get();
    }
    
    // Crear dispositivo si no existe
    addDevice(name);
    return devices[name].get();
}

Sensor* DeviceManager::getSensor(const std::string& name) {
    auto it = sensors.find(name);
    if (it != sensors.end()) {
        return it->second.get();
    }
    
    // Crear sensor si no existe
    addSensor(name);
    return sensors[name].get();
}

void DeviceManager::printStatus() const {
    std::cout << "\n=== Estado de Dispositivos ===" << std::endl;
    for (const auto& [name, device] : devices) {
        std::cout << name << ": " << (device->state ? "ON" : "OFF") << std::endl;
    }
    
    std::cout << "\n=== Estado de Sensores ===" << std::endl;
    for (const auto& [name, sensor] : sensors) {
        std::cout << name << ": " << sensor->value << std::endl;
    }
    std::cout << std::endl;
}