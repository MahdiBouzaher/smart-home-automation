#include "SecurityCamera.h"

using namespace std;

// Constructor: Initializes a SecurityCamera with ID, name, manufacturer, quality, and power type
SecurityCamera::SecurityCamera(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName, CameraQuality quality, PowerType powerType) : Device(deviceId, deviceName, deviceManufacturer, roomName)
{
    cameraQuality = quality;
    power = powerType;
    typeOfTheDevice = DeviceType::SecurityCamera;
}

// Simulates viewing the camera
void SecurityCamera::InteractionEvent()
{
    if (status)
    {
        cout << "Now viewing camera: " << name << endl;
    }
    else
    {
        cout << name << " is not active, activate the device to execute the interactive event." << endl;
    }
    system("pause");
    ClearScreen();
}

// Displays information about the security camera
void SecurityCamera::ViewInfo() const
{
    Device::ViewInfo();  // Call base class method to display general device info
    cout << "Camera Quality: ";
    switch (cameraQuality)
    {
    case CameraQuality::HD_720p:
        cout << "HD 720p" << endl;
        break;
    case CameraQuality::FullHD_1080p:
        cout << "Full HD 1080p" << endl;
        break;
    case CameraQuality::UltraHD_4K:
        cout << "Ultra HD 4K" << endl;
        break;
    }
    cout << "Power Type: ";
    switch (power) 
    {
    case PowerType::MainsPowered:
        cout << "Mains Powered" << endl;
        break;
    case PowerType::Battery:
        cout << "Battery" << endl;
        break;
    case PowerType::BatteryPlusSolar:
        cout << "Battery + Solar" << endl;
        break;
    }
}

// Changes the camera quality of the device
void SecurityCamera::SetCameraQuality()
{
    int updatedCamQualityChoice;
    string updatedCameraQualityMessage = "Select new camera quality:";
    MenuDisplay(updatedCameraQualityMessage, CAMERA_QUALITIES);
    inputValidation(updatedCamQualityChoice, 1, 3, updatedCameraQualityMessage);

    cameraQuality = static_cast<CameraQuality>(updatedCamQualityChoice - 1);
    cout << "Camera quality updated." << endl;
    system("pause");
    ClearScreen();
}

// Changes the power type of the camera
void SecurityCamera::SetPowerType() 
{
    int updatedCamPowerChoice;
    string updatedPowerTypesMessage = "Enter an update to the power type:";
    MenuDisplay(updatedPowerTypesMessage, POWER_TYPES);
    inputValidation(updatedCamPowerChoice, 1, 3, updatedPowerTypesMessage);

    power = static_cast<PowerType>(updatedCamPowerChoice - 1);
    cout << "Power type updated to: ";
    switch (power) 
    {
    case PowerType::MainsPowered:
        cout << "Mains Powered" << endl;
        break;
    case PowerType::Battery:
        cout << "Battery" << endl;
        break;
    case PowerType::BatteryPlusSolar:
        cout << "Battery + Solar" << endl;
        break;
    }
    system("pause");
    ClearScreen();
}

// Returns the camera quality
CameraQuality SecurityCamera::GetCameraQuality() const
{
    return cameraQuality;
}

// Returns the power type of the camera
PowerType SecurityCamera::GetCameraPowerType() const
{
    return power;
}
