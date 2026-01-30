#include "SmartSpeaker.h"

// Constructor: Initializes a SmartSpeaker with ID, name, manufacturer, and volume level.
SmartSpeaker::SmartSpeaker(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int volume) : Device(deviceId, deviceName, deviceManufacturer, roomName)
{
    volumeLevel = volume;  // Set the initial volume level
    typeOfTheDevice = DeviceType::SmartSpeaker;
}

// Simulates interaction with the smart speaker to adjust the volume level.
void SmartSpeaker::InteractionEvent()
{
    // Check if the smart speaker is active
    if (status == true)
    {
        inputValidation(volumeLevel, 0, 100, CHANGE_VOLUME_MESSAGE);
    }
    else
    {
        cout << name << " is not active." << endl; 
    }

    system("pause");  
    ClearScreen();
}

// Displays the general information of the smart speaker, including the volume level.
void SmartSpeaker::ViewInfo() const
{
    Device::ViewInfo();  // Call base class method to display general device info
    cout << "Volume Level: " << volumeLevel << endl;  
}

// Change the Volume Level of the device
void SmartSpeaker::SetVolumeLevel()
{
    inputValidation(volumeLevel, 1, 100, CHANGE_VOLUME_MESSAGE);
    cout << "Volume level updated to: " << volumeLevel << endl;
    system("pause");
    ClearScreen();
}

int SmartSpeaker::GetSpeakerVolumeOrBrightnessOrTemperature() const
{
    return volumeLevel;
}

