#include "Device.h"

// Constructor: Initializes a device with an ID, name, manufacturer, and room
Device::Device(int deviceId, const string& deviceName, const string& deviceManufacturer, const string& roomName)
{
    id = deviceId;                          
    name = deviceName;                      
    manufacturer = deviceManufacturer;      
    status = false;                         // Initialize the device status as inactive
    devConnectionStatus = ConnectionStatus::Disconnected; // Initialize connection status as disconnected
    room = roomName;                        
}

// Displays general device information
void Device::ViewInfo() const
{
    cout << "ID: " << id << endl;                                  
    cout << "Device Name: " << name << endl;                        
    cout << "Manufacturer: " << manufacturer << endl;               
    cout << "Status: " << (status ? "Active" : "Inactive") << endl; 
    cout << "Connection status: ";                                   
    switch (devConnectionStatus)
    {
    case ConnectionStatus::Disconnected:
        cout << "Disconnected\n";
        break;
    case ConnectionStatus::Connected:
        cout << "Connected\n";
        break;
    }
}

// Displays general device information
void Device::viewGeneralInfo() const 
{
    cout << "1- ID: " << id << endl;                   
    cout << "2- Device Name: " << name << endl;        
    cout << "3- Manufacturer: " << manufacturer << endl; 
}

void Device::InteractionEvent()
{

}

// Activates the device by setting its status to true
void Device::Activate() 
{
    status = true;  
}

// Deactivates the device by setting its status to false
void Device::Deactivate()
{
    status = false;  
}

// Returns the name of the device
string Device::GetName() const
{
    return name;
}

// Returns the manufacturer of the device
string Device::GetManufacturer() const
{
    return manufacturer;
}

// Returns the ID of the device
int Device::GetId() const
{
    return id;
}

// Returns the type of the device
DeviceType Device::GetType() const
{
    return typeOfTheDevice;
}

// Returns the connection status of the device
ConnectionStatus Device::CheckConnection() const
{
    return devConnectionStatus;
}

// Returns the room where the device is located
string Device::GetRoom() const
{
    return room;
}

// Changes the name of the device
void Device::SetName()
{
    StringInputValidation(name, UPDATE_ID_NAME);
    cout << "Device name updated to: " << name << endl;
    ClearScreen(); 
}

// Changes the ID of the device
void Device::SetId()
{
   
    inputValidation(id, 1, 999999, UPDATE_ID_MESSAGE);  
    cout << "Device id updated to: " << id << endl;
    system("pause");  
    ClearScreen();    
}

// Changes the manufacturer of the device
void Device::SetManufacturer() 
{
    StringInputValidation(manufacturer, UPDATE_MANUFACTURER_MESSAGE);  
    system("pause"); 
    ClearScreen();    
}

// Changes the connection status of the device
void Device::SetConnectionStatus(const ConnectionStatus newStatus)
{
    devConnectionStatus = newStatus;  
}

// getting camera quality (to be overridden in derived classes)
CameraQuality Device::GetCameraQuality() const
{
    return CameraQuality();  
}

// getting camera power type (to be overridden in derived classes)
PowerType Device::GetCameraPowerType() const
{
    return PowerType();  
}

// Getting speaker volume, brightness, or temperature (to be overridden in derived classes)
int Device::GetSpeakerVolumeOrBrightnessOrTemperature() const
{
    return 0;  
}

// Getting color type (to be overridden in derived classes)
ColorType Device::GetColorType() const 
{
    return ColorType(); 
}
