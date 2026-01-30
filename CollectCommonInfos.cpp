#include "CollectCommonInfos.h"

// Definition for the CollectCommonInfos function
void CollectCommonInfos(int& chosenId, string& chosenName, string& chosenManufacturer, const vector<unique_ptr<Device>>& devicesVector, string& choosenRoom)
{
    // Generate a unique ID for the new device
    GetUniqueId(devicesVector, chosenId);

    // Asks the user to input the device name
    StringInputValidation(chosenName, "Device name: ");

    // Ask the user to input the manufacturer name 
    StringInputValidation(chosenManufacturer, "Manufacturer: ");

    // Asks the user to input the room where the device will be located
    StringInputValidation(choosenRoom, "Room: ");

    // Convert the room name to lowercase 
    transform(choosenRoom.begin(), choosenRoom.end(), choosenRoom.begin(), ::tolower);
}
