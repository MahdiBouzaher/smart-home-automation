#pragma once

#include <iostream>
#include "EnumPowerType.h"
#include "EnumCameraQuality.h"
#include "EnumColourType.h"

using namespace std;

// Structure to hold parameters for a device
struct DeviceParameters
{
    int id = 0;                    
    string name;                   
    string manufacturer;           
    string room;                   

    // Optional parameters with default values
    int numericValue = 0;          // Represents volume, brightness, or temperature
    CameraQuality quality = CameraQuality::HD_720p; 
    PowerType powerType = PowerType::MainsPowered;  
    ColorType colorType = ColorType::WarmWhite;    
};
