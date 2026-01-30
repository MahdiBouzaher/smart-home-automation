#include "FilterByConnectionStatus.h"

// Function to filter devices based on their connection status
vector<int> FilterByConnectionStatus(const vector<unique_ptr<Device>>& devices, ConnectionStatus statusToFilter, const string& deviceListString, int& deviceChoice, Interface& userInterface)
{
    // Vector to store the indices of devices that match the specified connection status
    vector<int> indexesOfFilteredDevices;

    // Iterate over all devices in the provided vector
    for (size_t i = 0; i < devices.size(); i++)
    {
        // Check if the current device's connection status matches the specified status
        if (devices[i]->CheckConnection() == statusToFilter)
        {
            // If it matches, add the index of the device to the result vector
            indexesOfFilteredDevices.push_back(i);
        }
    }
    // Return the vector containing the indices of filtered devices
    return indexesOfFilteredDevices;
}
