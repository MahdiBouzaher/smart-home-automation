#pragma once
#include <iostream>
#include <string>
#include "EnumConnectionStatus.h"
#include "EnumDeviceType.h"
#include "EnumCameraQuality.h"
#include "EnumPowerType.h"
#include "EnumColourType.h"
#include "inputValidation.h"
#include "StringInputValidation.h"
#include "ClearScreen.h"

using namespace std;

// Base class representing a generic smart home device
class Device
{
private:
    const string UPDATE_ID_NAME = "Enter an update to the device name: ";
    const string UPDATE_ID_MESSAGE = "Enter an update to the device ID: ";
    const string UPDATE_MANUFACTURER_MESSAGE = "Enter an update to the manufacturer: ";
protected:
    int id;                   
    string name;              
    string manufacturer;      
    bool status;              
    ConnectionStatus devConnectionStatus; 
    string room;              
    DeviceType typeOfTheDevice; // Type of the device

public:
    // Constructor: Initializes a device with an ID, name, manufacturer, and room
    Device(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName);

    // Virtual destructor for proper cleanup of derived classes
    virtual ~Device() = default;

    // Displays comprehensive device information
    // This method is intended to be overridden by derived classes
    virtual void ViewInfo() const;

    // Handles device specific interaction behavior
    virtual void InteractionEvent();

    // Returns the camera quality (if applicable)
    // This method is intended to be overridden by derived classes
    virtual CameraQuality GetCameraQuality() const;

    // Returns the color type (if applicable)
    // This method is intended to be overridden by derived classes
    virtual ColorType GetColorType() const;

    // Returns the power type of the camera (if applicable)
    // This method is intended to be overridden by derived classes
    virtual PowerType GetCameraPowerType() const;

    // Returns the volume, brightness, or temperature (depending on the device type)
    // This method is intended to be overridden by derived classes
    virtual int GetSpeakerVolumeOrBrightnessOrTemperature() const;

    // Displays general device information: ID, name, manufacturer, and status
    void viewGeneralInfo() const;

    // Returns the device name
    string GetName() const;

    // Returns the device manufacturer
    string GetManufacturer() const;

    // Activates the device (sets status to true)
    void Activate();

    // Deactivates the device (sets status to false)
    void Deactivate();

    // Returns the connection status of the device
    ConnectionStatus CheckConnection() const;

    // Returns the device ID
    int GetId() const;

    // Returns the device type
    DeviceType GetType() const;

    // Returns the room where the device is located
    string GetRoom() const;

    // Changes the ID of the device
    void SetId();

    // Changes the name of the device
    void SetName();

    // Changes the manufacturer of the device
    void SetManufacturer();

    // Changes the connection status of the device
    void SetConnectionStatus(ConnectionStatus newConnectionStatus);
};
