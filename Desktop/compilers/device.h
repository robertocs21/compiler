#ifndef DEVICE_H
#define DEVICE_H

#include <string>
#include <map>
#include <memory>

class Device {
public:
    std::string name;
    bool state;  // true = on, false = off
    
    Device(const std::string& n) : name(n), state(false) {}
    
    virtual void turnOn() {
        state = true;
    }
    
    virtual void turnOff() {
        state = false;
    }
    
    virtual void toggle() {
        state = !state;
    }
    
    virtual ~Device() = default;
};

class Sensor {
public:
    std::string name;
    int value;
    
    Sensor(const std::string& n, int v = 0) : name(n), value(v) {}
    
    virtual int read() {
        return value;
    }
    
    void setValue(int v) {
        value = v;
    }
    
    virtual ~Sensor() = default;
};

class DeviceManager {
private:
    std::map<std::string, std::unique_ptr<Device>> devices;
    std::map<std::string, std::unique_ptr<Sensor>> sensors;
    
public:
    void addDevice(const std::string& name);
    void addSensor(const std::string& name, int initialValue = 0);
    
    Device* getDevice(const std::string& name);
    Sensor* getSensor(const std::string& name);
    
    void printStatus() const;
};

#endif