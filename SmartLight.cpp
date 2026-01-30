#include "SmartLight.h"

// Constructor: Initializes the SmartLight with ID, name, manufacturer, brightness, and color type
SmartLight::SmartLight(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int brightness, ColorType colour)
    : Device(deviceId, deviceName, deviceManufacturer, roomName) 
{
    brightnessLevel = brightness;  
    colourType = colour;           
    typeOfTheDevice = DeviceType::SmartLight;
}

// Handles user interaction with the smart light
void SmartLight::InteractionEvent() 
{
    if (status)
    {
        int userResponse = 0;
        if (colourType == ColorType::RGB)
        {
            inputValidation(userResponse, 1, 2, MenuDisplay(LIGHT_INTERRACTION_MESSAGE, LIGHT_INTERACTIONS) + LIGHT_INTERRACTION_MESSAGE);
        }
        if (userResponse == 1 || colourType != ColorType::RGB) 
        {
            inputValidation(brightnessLevel, 0, 100, SET_BRIGHTNESS_MESSAGE);
        }
        else 
        {
            inputValidation(userResponse, 1, 3, MenuDisplay(COLOUR_CHANGE_MESSAGE, COLOURS) + COLOUR_CHANGE_CHOICE_MESSAGE);
        }
    }
    else {
        cout << name << " is not active" << endl;
    }
    system("pause");
    ClearScreen();
}

// Displays information about the smart light
void SmartLight::ViewInfo() const
{
    Device::ViewInfo();  // Display general device info
    cout << "Brightness Level: " << brightnessLevel << endl;
    cout << "Colour Type: ";
    switch (colourType) 
    {
    case ColorType::WarmWhite:
        cout << "Warm White" << endl;
        break;
    case ColorType::CoolWhite:
        cout << "Cool White" << endl;
        break;
    case ColorType::RGB:
        cout << "RGB" << endl;
        break;
    }
}

// Changes the brightness level of the smart light
void SmartLight::SetBrightnessLevel()
{
    inputValidation(brightnessLevel, 1, 100, UPDATED_BRIGHTNESS_MESSAGE);
    cout << "Brightness level updated to: " << brightnessLevel << endl;
    system("pause");
    ClearScreen();
}

// Returns the brightness level
int SmartLight::GetSpeakerVolumeOrBrightnessOrTemperature() const
{
    return brightnessLevel;
}

// Returns the color type
ColorType SmartLight::GetColorType() const
{
    return colourType;
}

// Changes the color type of the smart light
void SmartLight::SetColourType()
{
    int updatedColourTypeChoice;
    string updatedcolorTypesMessage = "Color Type:";
    MenuDisplay(updatedcolorTypesMessage, COLOUR_TYPES);
    inputValidation(updatedColourTypeChoice, 1, 3, updatedcolorTypesMessage);

    colourType = static_cast<ColorType>(updatedColourTypeChoice - 1);
    cout << "Color type updated to: ";
    switch (colourType) {
    case ColorType::WarmWhite:
        cout << "Warm White" << endl;
        break;
    case ColorType::CoolWhite:
        cout << "Cool White" << endl;
        break;
    case ColorType::RGB:
        cout << "RGB" << endl;
        break;
    }
    system("pause");
    ClearScreen();
}
