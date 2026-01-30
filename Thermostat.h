#pragma once
#include <iostream>
#include "Device.h"
#include "inputValidation.h"
#include "clearScreen.h"

using namespace std;

// Constant to change or set the target temperature
class Thermostat : public Device
{
private:
    int targetTemperature;  

    unique_ptr<const string> CHANGE_TEMPERATURE_MESSAGE = make_unique<const string>("Enter the target temperature (16 - 28):");
    unique_ptr<const string> NEW_TARGET_TEMPERATURE_MESSAGE = make_unique<const string>("Target Temperature (16-30): ");


public:
    // Constructor: Initializes a Thermostat with ID, name, manufacturer, and target temperature
    Thermostat(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int targetTemp);

    ~Thermostat() override = default;

    // InteractionEvent to simulate setting the target temperature
    void InteractionEvent();

    // Overrides ViewInfo to display specific details about the thermostat
    void ViewInfo() const override;

    // Change the Target Temperature of the device
    virtual void SetTargetTemperature();

    // Get target temperature
    virtual int GetSpeakerVolumeOrBrightnessOrTemperature() const override;

};
