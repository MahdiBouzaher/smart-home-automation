#pragma once
#include <iostream>
#include <memory>
#include "Device.h"
#include "EnumDeviceType.h"
#include "SecurityCamera.h"
#include "Thermostat.h"
#include "SmartSpeaker.h"
#include "SmartLight.h"
#include "CollectCommonInfos.h"
#include "DeviceParameters.h"

// Class definition for AddDeviceFactory
class AddDeviceFactory
{
private:
    // Constants for device attributes
    const vector<string> POWER_TYPES = { "Mains Powered", "Battery", "Battery + Solar" };
    const vector<string> CAMERA_QUALITIES = { "HD 720p", "Full HD 1080p", "Ultra HD 4K" };
    const vector<string> COLOR_TYPES = { "Warm White", "Cool White", "RGB" };

    // Type of the device to be added
    DeviceType TypeOfTheDevice;

    // Reference to the vector that stores unique pointers to devices
    vector<unique_ptr<Device>>& devicesVector;

public:
    // Constructor that initializes the device type and the devices vector
    AddDeviceFactory(DeviceType TypeOfDevice, vector<unique_ptr<Device>>& devices) : TypeOfTheDevice(TypeOfDevice), devicesVector(devices) {};

    // Method to add a device to the devices vector
    unique_ptr<Device> AddDevice();
};
