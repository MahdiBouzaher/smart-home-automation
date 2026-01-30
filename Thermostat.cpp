#include "Thermostat.h"

// Constructor: Initializes a Thermostat with ID, name, manufacturer, and target temperature.
Thermostat::Thermostat(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int targetTemp) : Device(deviceId, deviceName, deviceManufacturer,roomName)
{
    targetTemperature = targetTemp;  
    typeOfTheDevice = DeviceType::Thermostat;
}

// Simulates interaction with the thermostat to set the target temperature.
void Thermostat::InteractionEvent()
{
    // Check if the thermostat is active
    if (status)
    {
        inputValidation(targetTemperature, 16, 28, *CHANGE_TEMPERATURE_MESSAGE);
    }
    else
    {
        cout << name << " is not active" << endl;  // If the thermostat is not active, display a message
    }

    system("pause");  
    ClearScreen();
}

// Displays the general information of the thermostat, including the target temperature.
void Thermostat::ViewInfo() const
{
    Device::ViewInfo();  // Call base class method to display general device info
    cout << "Target Temperature: " << targetTemperature << endl;  
}

// Change the Target Temperature of the device
void Thermostat::SetTargetTemperature()
{
    inputValidation(targetTemperature, 16, 28, *CHANGE_TEMPERATURE_MESSAGE);
    cout << "Device id updated to: " << targetTemperature << endl;
    system("pause");
    ClearScreen();
}

// Gets the target temperature
int Thermostat::GetSpeakerVolumeOrBrightnessOrTemperature() const
{
    return targetTemperature;
}



