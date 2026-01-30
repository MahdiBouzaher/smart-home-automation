#pragma once
#include<iostream>
#include<vector>
#include "Device.h"      
#include "EnumColourType.h" 
#include "MenuDisplay.h"
#include "inputValidation.h"
#include "clearScreen.h"

using namespace std;
class SmartLight : public Device
{
private:
    int brightnessLevel;    
    ColorType colourType;   

    const vector<string> LIGHT_INTERACTIONS = { "Set brightness level", "Choose the light's colour" };;
    const vector<string> COLOURS = { "Red", "Green", "Blue" };
    const string COLOUR_CHANGE_MESSAGE = "Choose a colour:";
    const string COLOUR_CHANGE_CHOICE_MESSAGE = "Choose (1-3):";
    const vector<string> COLOUR_TYPES = { "Warm White", "Cool White", "RGB" };
    const string UPDATED_BRIGHTNESS_MESSAGE = "Enter an update to the brightness level: ";
    const string LIGHT_INTERRACTION_MESSAGE = "Select an option:";
    const string SET_BRIGHTNESS_MESSAGE = "Enter the brightness level (0-100): ";

public:

    // Constructor: Initializes the SmartLight object with device ID, name, manufacturer, brightness level, and color type.
    SmartLight(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, int brightness, ColorType colour);

    ~SmartLight() override = default;


    //  InteractionEvent method from the Device class to handle user interaction for adjusting brightness or color.
    void InteractionEvent();

    // Overrides the ViewInfo method from the Device class to display specific information about the smart light (brightness and color type).
    void ViewInfo() const override;

    // Changes the color type
    void SetColourType();

    // Changes the brightness level
    void SetBrightnessLevel();

    // Get brightness
    virtual int GetSpeakerVolumeOrBrightnessOrTemperature() const override;

    // Get color type
    virtual ColorType GetColorType() const override;
};
