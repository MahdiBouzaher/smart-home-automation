#pragma once
#include<iostream>
#include "Device.h"
#include "inputValidation.h"
#include "clearScreen.h"


using namespace std;

// Constant to change volume level

class SmartSpeaker : public Device
{
private:
    int volumeLevel;  

    const string CHANGE_VOLUME_MESSAGE = "Enter the volume level (0 - 100).";


public:
    // Constructor: Initializes a SmartSpeaker with ID, name, manufacturer, and volume level
    SmartSpeaker(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int volume);

    // Destructor
    ~SmartSpeaker() override = default;

    // InteractionEvent to simulate adjusting the volume level
    void InteractionEvent();

    // Overrides ViewInfo to display specific details about the smart speaker + general information
    void ViewInfo() const override;

    // Change the Volume Level of the device
    virtual void SetVolumeLevel();

    // Get volume 
    virtual int GetSpeakerVolumeOrBrightnessOrTemperature() const override;


};
