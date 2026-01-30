#pragma once
#include <iostream>
#include <vector>
#include <string>  
#include <memory>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include "json.hpp"
#include <fstream>
#include "Device.h"
#include "EnumInterface.h"
#include "DisplayLine.h"
#include "FilterByConnectionStatus.h"
#include "MenuDisplay.h"
#include "AddDeviceFactory.h"
#include "clearScreen.h"
#include "Room.h"

using json = nlohmann::json;

using namespace std;

class Manager
{
private:
    // Container to hold devices
    vector<unique_ptr<Device>>& listOfDevices;
    vector<unique_ptr<Room>>& listOfRooms;

    Interface& uInterface;
    bool& cameFromTheRoom;
    bool& cameFromSearch;
    int& indexOfTheFoundDevice;
    int& indexOfDeviceFromRoom;
    int& deviceOfChoice;
    bool& programStateBool;

    // Constants for the edit general infos of a device. 
    const string BACK_TO_DEVICE_SETTINGS_MESSAGE = "Back to device settings";
    const string INFO_TO_EDIT_CHOICE_MESSAGE = "Choose an info to edit: (1-3) or press (0) to go back: ";
    const int NUMBER_OF_GENERAL_INFO = 3;

    string stringConnectedDevices = "Connected devices:";
    string stringDisconnectedDevices = "Disconnected devices:";

    const vector<string> DEVICE_TYPES_STRINGS = { "Security Camera", "Thermostat", "Smart Speaker", "Smart Light" };
    const string CHOOSE_TYPE_MESSAGE = "Choose the type of device you want to add:\n";
    const string BACK_TO_MAIN_MENU_MESSAGE = "Back to the main menu\n";

    const string BACK_TO_ROOMS_LIST_MESSAGE = "Back to rooms list\n";


    const vector<string> ROOM_SETTINGS_MENU = { "List of devices" , "Deactivate all devices", "Activate all devices", "Create a copy" };

    // Constants to display settings menu
    const vector<string> SETTINGS_MENU = { "Activate" , "Deactivate", "Do interactive event", "See information about the device", "Change connection status", "Edit information", "Delete device" };
    const string SETTINGS_MESSAGE = "Choose an option:";
    const string BACK_TO_DEVICES_MESSAGE = "Back to the devices list\n";
    const string SETTINGS_CHOICE_MESSAGE = "Choose (1-7) or back to devices list:";

    // Constants for main menu 
    const string MAIN_MENU_MESSAGE = "Smart Home Automation Manager\nMain Menu:\n";
    const string MAIN_MENU_CHOICE_MESSAGE = "Exit Smart Home Automation Manager";
    const vector<string> MAIN_MENU = { "All Devices List", "Connected Devices List", "Disconnected Devices", "Add Device", "Search For Device", "Rooms" };

    const string ALL_DEVICES_TEXT = "All devices";

    vector<int> connectedDevices;
    vector<int> disconnectedDevices;


public:
    // Constructor and destructor
    Manager(
        vector<unique_ptr<Device>>& listOfTheDevices,
        Interface& usedInterface,
        bool& cameFromTheSearch,
        bool& cameFromTheRoom,
        int& indexFoundDevice,
        int& indexDeviceFromRoom,
        int& deviceChoice,
        vector<unique_ptr<Room>>& rooms,
        bool& programLoop
    ) :
        listOfDevices(listOfTheDevices),
        uInterface(usedInterface),
        cameFromSearch(cameFromTheSearch),
        cameFromTheRoom(cameFromTheRoom),
        indexOfTheFoundDevice(indexFoundDevice),
        indexOfDeviceFromRoom(indexDeviceFromRoom),
        deviceOfChoice(deviceChoice),
        listOfRooms(rooms),
        programStateBool(programLoop) {
    }

    ~Manager() = default;

    // Adds a new device to the manager
    void AddDevice();

    // Removes a device by index
    void RemoveDevice(unique_ptr<Device>& theSelectedDevice, int indexDeviceToRemove);

    // Searches for devices by name
    void SearchDevicesByName();

    // Edits general information of a selected device
    void EditGeneralInfo(unique_ptr<Device>& theSelectedDevice);

    // Displays disconnected devices
    void DisplayDisconnectedDevices();

    // Displays connected devices
    void DisplayConnectedDevices();

    // Changes the connection status of a device
    void ChangeConnectionStatus(unique_ptr<Device>& theSelectedDevice);

    // Manages room-related functionalities
    int ManageRooms();

    // Lists devices in a room
    string ListOfDevicesInRoom(const int indexOfRoom);

    // Deactivates all devices in a room
    void DisactivateAllDevicesInRoom(int chosenRoomIndex);

    // Activates all devices in a room
    void ActivateAllDevicesInRoom(int chosenRoomIndex);

    // Creates a copy of a room
    void CopyRoom(int chosenRoomIndex);

    // Displays device settings
    void DeviceSettings();

    // Navigates through the main menu
    void MainMenuNavigation();

    // Initializes devices with default settings
    void InitialiseDevices();

    // Allows user to choose which access to access
    void InterfaceChoice();

    // Loads devices from the json file
    void LoadDevicesFromFile(const string& filename);
};

