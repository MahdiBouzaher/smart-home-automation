#include "AddDeviceFactory.h"

// Function to add a new device based on the selected device type
unique_ptr<Device> AddDeviceFactory::AddDevice()
{
    DeviceParameters collectParameters;

    // Collect common information for all devices (ID, name, manufacturer, room)
    CollectCommonInfos(collectParameters.id, collectParameters.name, collectParameters.manufacturer, devicesVector, collectParameters.room);

    // Determine the type of device to add
    switch (TypeOfTheDevice)
    {
    case DeviceType::SecurityCamera:
    {
        int chosenCamQuality;
        // Ask user to select camera quality and validate input
        inputValidation(chosenCamQuality, 1, 3, MenuDisplay("\nCamera Quality:", CAMERA_QUALITIES));
        // Store the selected camera quality 
        collectParameters.quality = static_cast<CameraQuality>(chosenCamQuality - 1);

        int chosenCamPower;
        // Ask user to select power type and validate input
        inputValidation(chosenCamPower, 1, 3, MenuDisplay("\nPower type:", POWER_TYPES));
        // Store the selected power type
        collectParameters.powerType = static_cast<PowerType>(chosenCamPower - 1);

        // Create and return a new SecurityCamera object with collected parameters
        return make_unique<SecurityCamera>(collectParameters.id, collectParameters.name, collectParameters.manufacturer, collectParameters.room, collectParameters.quality, collectParameters.powerType);
    }

    case DeviceType::Thermostat:
    {
        // Asks user for target temperature within valid range and validate input
        cout << "Target Temperature (16-30): ";
        inputValidation(collectParameters.numericValue, 16, 30, "");

        // Create and return a new Thermostat object with collected parameters
        return make_unique<Thermostat>(collectParameters.id, collectParameters.name, collectParameters.manufacturer, collectParameters.room, collectParameters.numericValue);
    }

    case DeviceType::SmartSpeaker:
    {
        // ask user for initial volume within 0-100 and validate input
        cout << "Initial Volume (0-100): ";
        inputValidation(collectParameters.numericValue, 0, 100, "");

        // Create and return a new SmartSpeaker object with collected parameters
        return make_unique<SmartSpeaker>(collectParameters.id, collectParameters.name, collectParameters.manufacturer, collectParameters.room, collectParameters.numericValue);
    }

    case DeviceType::SmartLight:
    {
        // asks user for initial brightness within 0-100 and validate input
        cout << "Initial Brightness (0-100): ";
        inputValidation(collectParameters.numericValue, 0, 100, "");

        int colorChoice;
        // Ask user to select color type and validate input
        inputValidation(colorChoice, 1, 3, MenuDisplay("\nColor Type:", COLOR_TYPES));
        // Store the selected color type
        collectParameters.colorType = static_cast<ColorType>(colorChoice - 1);

        // Create and return a new SmartLight object with collected parameters
        return make_unique<SmartLight>(collectParameters.id, collectParameters.name, collectParameters.manufacturer, collectParameters.room, collectParameters.numericValue, collectParameters.colorType);
    }
    }
}
