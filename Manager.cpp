#include "Manager.h"

void Manager::AddDevice()
{
    // Display the menu to choose the device type

    int optionChoice;
    inputValidation(optionChoice, 0, 4, MenuDisplay(CHOOSE_TYPE_MESSAGE, DEVICE_TYPES_STRINGS) + DisplayLine(BACK_TO_MAIN_MENU_MESSAGE));
    ClearScreen();

    if (optionChoice > 0)
    {
        // Adjust the user's choice to match the zero based DeviceType enum
        DeviceType chosenType = static_cast<DeviceType>(optionChoice - 1);

        // Create a factory object to add the new device
        AddDeviceFactory deviceFactory(chosenType, listOfDevices);

        // Add the newly created device to the list of devices
        listOfDevices.push_back(deviceFactory.AddDevice());

        // Confirm to the user that the device was added successfully
        cout << "Device added successfully!\n";
        system("pause");
        ClearScreen();
    }
    // Set the user interface back to the main menu
    uInterface = Interface::MainMenu;
    
}

void Manager::RemoveDevice(unique_ptr<Device>& theSelectedDevice, int indexDeviceToRemove)
{
    int removingChoice;
    // Construct the confirmation message for deleting the selected device
    string deletingMessage = "Are you sure about deleting " + theSelectedDevice->GetName() + "?\n" + "1- Yes\n" + "2- No\n";

    inputValidation(removingChoice, 1, 2, deletingMessage);

    if (removingChoice == 1)
    {
        // Remove the device from the list at the specified index
        listOfDevices.erase(listOfDevices.begin() + indexDeviceToRemove);
        uInterface = Interface::DevicesList; // Update the interface state to display the devices list
    }
    ClearScreen();
}

void Manager::SearchDevicesByName()
{
    cout << "\nSearch Devices\n";
    cout << "-------------\n";

    string searchBar;
    // asks the user for input and validate it
    StringInputValidation(searchBar, "Search here: ");
    // Convert the search term to lowercase for case insensitive comparison
    transform(searchBar.begin(), searchBar.end(), searchBar.begin(), ::tolower);

    bool deviceFound = false;
    // Vector to hold indices of devices that match the search term
    vector<int> matchingDevices;

    // Iterate through the list of devices to find matches
    for (int i = 0; i < listOfDevices.size(); i++)
    {
        // Get the name of the current device
        string deviceName = listOfDevices[i]->GetName();

        // Convert the device name to lowercase for case-insensitive comparison
        transform(deviceName.begin(), deviceName.end(), deviceName.begin(), ::tolower);

        // Check if the search term is a substring of the device name
        size_t index = deviceName.find(searchBar);
        if (index != string::npos)
        {
            // Add the index to matchingDevices if a match is found
            matchingDevices.push_back(i);
            deviceFound = true;
        }
    }

    // If no devices match the search term
    if (!deviceFound)
    {
        cout << "\nNo devices found matching '" << searchBar << "'\n";
        system("pause");  
        ClearScreen();   
        uInterface = Interface::MainMenu;  
        return;
    }

    // If multiple devices match the search term
    if (matchingDevices.size() > 1)
    {
        cout << "\nMatching devices:\n";
        // Display all matching devices
        for (int i = 0; i < matchingDevices.size(); i++)
        {
            cout << (i + 1) << "- " << listOfDevices[matchingDevices[i]]->GetName() << endl;
        }
        int choice;
        // Ask the user to select a device or return to the main menu
        cout << "\nSelect a device (1-" << matchingDevices.size() << ") or 0 to return to main menu: ";
        inputValidation(choice, 0, matchingDevices.size(), "");
        if (choice == 0)
        {
            ClearScreen();  
            uInterface = Interface::MainMenu;  
            return;
        }
        // Set the index of the found device based on the user's choice
        indexOfTheFoundDevice = matchingDevices[choice - 1];
        cout << listOfDevices[indexOfTheFoundDevice]->GetName() << " found!" << endl;
        system("pause");  
    }
    else
    {
        // If only one device matches set the index directly
        indexOfTheFoundDevice = matchingDevices[0];
        cout << listOfDevices[indexOfTheFoundDevice]->GetName() << " found!" << endl;
        system("pause");  
    }

    cameFromSearch = true;  // Indicate that the user came from a search
    ClearScreen();         
    uInterface = Interface::DeviceSettings; 
}

void Manager::EditGeneralInfo(unique_ptr<Device>& theSelectedDevice)
{
    uInterface = Interface::ChangeGeneralInfo;  // Set the user interface state to 'ChangeGeneralInfo'
    bool editingInfo = true;  

    while (editingInfo)
    {
        // Display the general information of the selected device
        theSelectedDevice->viewGeneralInfo();

        int infoToEdit;
        // Prompt the user to select which information to edit
        inputValidation(infoToEdit, 0, NUMBER_OF_GENERAL_INFO, INFO_TO_EDIT_CHOICE_MESSAGE + "\n" + DisplayLine(BACK_TO_DEVICE_SETTINGS_MESSAGE));

        if (infoToEdit == 0)
        {
            ClearScreen(); 
            uInterface = Interface::DeviceSettings;  
            editingInfo = false; 
        }
        else
        {
            // Determine which information the user wants to edit
            switch (infoToEdit)
            {
            case 1: // The user chose to edit the device ID
                theSelectedDevice->SetId();
                break;
            case 2: // The user chose to edit the device name
                theSelectedDevice->SetName();
                break;
            case 3: // The user chose to edit the manufacturer
                theSelectedDevice->SetManufacturer();
                break;
            }
        }
    }
}

void Manager::DisplayDisconnectedDevices()
{
    cout << "Disconnected Devices:\n";

    // Filter the devices to get a list of disconnected devices
    disconnectedDevices = FilterByConnectionStatus(listOfDevices, ConnectionStatus::Disconnected, stringDisconnectedDevices, deviceOfChoice, uInterface);

    // Display the names of all disconnected devices
    for (int i = 0; i < disconnectedDevices.size(); i++)
    {
        cout << "- " << listOfDevices[disconnectedDevices[i]]->GetName() << endl;
    }

    system("pause");
    ClearScreen();
    uInterface = Interface::MainMenu;  
}

void Manager::DisplayConnectedDevices()
{
    cout << "Connected Devices:\n";

    // Filter the devices to get a list of connected devices
    connectedDevices = FilterByConnectionStatus(listOfDevices, ConnectionStatus::Connected, stringConnectedDevices, deviceOfChoice, uInterface);

    // Display the names of all connected devices
    for (int i = 0; i < connectedDevices.size(); i++)
    {
        cout << "- " << listOfDevices[connectedDevices[i]]->GetName() << endl;
    }

    system("pause");    
    ClearScreen();      
    uInterface = Interface::MainMenu;  
}

void Manager::ChangeConnectionStatus(unique_ptr<Device>& theSelectedDevice)
{
    int connStatusChoice;
    // Check if the device is currently disconnected
    if (theSelectedDevice->CheckConnection() == ConnectionStatus::Disconnected)
    {
        // Asks the user to connect the device
        inputValidation(connStatusChoice, 1, 2, theSelectedDevice->GetName() + " is disconnected, do you want to connect it?\n1 - Yes\n2 - No\n\n");
        if (connStatusChoice == 1)
        {
            // Set the device status to connected
            theSelectedDevice->SetConnectionStatus(ConnectionStatus::Connected);
            ClearScreen();
            cout << theSelectedDevice->GetName() << " is connected." << endl;
        }
        system("pause");
        ClearScreen();
    }
    // Check if the device is currently connected
    else if (theSelectedDevice->CheckConnection() == ConnectionStatus::Connected)
    {
        // Asks the user to disconnect the device
        inputValidation(
            connStatusChoice, 1, 2, theSelectedDevice->GetName() + " is connected, do you want to disconnect it?\n1 - Yes\n2 - No\n\n");
        if (connStatusChoice == 1)
        {
            // Set the device status to disconnected
            theSelectedDevice->SetConnectionStatus(ConnectionStatus::Disconnected);
            ClearScreen();
            cout << theSelectedDevice->GetName() << " is disconnected." << endl;
        }
        system("pause");
        ClearScreen();
    }
}

int Manager::ManageRooms()
{
    // Clear the current list of rooms to ensure it's up to date
    listOfRooms.clear();

    // Vectors to store room names and corresponding device indexes
    vector<string> roomsNamesList;
    vector<vector<int>> indexesList; 

    // Iterate over all devices to categorize them by room
    for (int i = 0; i < listOfDevices.size(); i++)
    {
        // Get the room name for the current device
        string roomName = listOfDevices[i]->GetRoom();

        // Format the roomName: first letter uppercase, rest lowercase
        if (!roomName.empty())
        {
            roomName[0] = toupper(roomName[0]); // Capitalize the first letter
            for (size_t j = 1; j < roomName.size(); j++)
            {
                roomName[j] = tolower(roomName[j]); // Make the rest lowercase
            }
        }

        bool exists = false; // bool to check if the room already exists

        // Check if the formatted roomName is already in roomsNamesList
        for (size_t j = 0; j < roomsNamesList.size(); j++)
        {
            if (roomsNamesList[j] == roomName)
            {
                exists = true;
                // Store the device index in the corresponding room's index list
                indexesList[j].push_back(i);
                break; 
            }
        }

        // If roomName is not found, add it to roomsNamesList and create a new entry in indexesList
        if (!exists)
        {
            roomsNamesList.push_back(roomName);    
            indexesList.push_back({ i });          
        }
    }

    // Display the list of rooms to the user
    cout << MenuDisplay("List of rooms:\n", roomsNamesList) << DisplayLine(BACK_TO_MAIN_MENU_MESSAGE);

    // Create Room objects and add them to listOfRooms
    for (int i = 0; i < roomsNamesList.size(); i++)
    {
        listOfRooms.push_back(make_unique<Room>(roomsNamesList[i], indexesList[i]));
    }

    int roomChoice;
    // Ask the user to select a room or go back to the main menu
    inputValidation(roomChoice, 0, listOfRooms.size(), "");
    if (roomChoice == 0)
    {
        uInterface = Interface::MainMenu;
        ClearScreen();
    }
    else
    {
        int roomSettingChoice;
        ClearScreen();
        // Display room settings menu for the selected room
        inputValidation(roomSettingChoice, 0, ROOM_SETTINGS_MENU.size(), MenuDisplay("Settings for " + listOfRooms[roomChoice - 1]->GetName() + ":\n", ROOM_SETTINGS_MENU) + DisplayLine(BACK_TO_ROOMS_LIST_MESSAGE));
        ClearScreen();

        // Handle the users choice in the room settings menu
        switch (roomSettingChoice)
        {
        case 0:
            // User chose to go back to the rooms list
            break;

        case 1:
        {
            int deviceInRoomChoice;
            // Display the list of devices in the selected room and prompt for a choice
            inputValidation(deviceInRoomChoice, 0, listOfRooms[roomChoice - 1]->GetListOfINdexes().size(), ListOfDevicesInRoom(roomChoice - 1) + DisplayLine(BACK_TO_ROOMS_LIST_MESSAGE));
            ClearScreen();

            if (deviceInRoomChoice == 0)
            {
                break;
            }

            // Set the index of the selected device from the room
            indexOfDeviceFromRoom = listOfRooms[roomChoice - 1]->GetListOfINdexes()[deviceInRoomChoice - 1];
            cameFromTheRoom = true;               
            uInterface = Interface::DeviceSettings; 
            break;
        }

        case 2:
            // Deactivate all devices in the selected room
            DisactivateAllDevicesInRoom(roomChoice - 1);
            system("pause"); 
            ClearScreen();
            break;

        case 3:
            // Activate all devices in the selected room
            ActivateAllDevicesInRoom(roomChoice - 1);
            system("pause"); 
            ClearScreen();
            break;

        case 4:
            // Copy the selected room (functionality depends on implementation of CopyRoom)
            CopyRoom(roomChoice - 1);
            system("pause"); 
            ClearScreen();
            break;
        }
    }
    return roomChoice; 
}

string Manager::ListOfDevicesInRoom(const int indexOfRoom)
{
    string output;
    output += "List of devices in " + listOfRooms[indexOfRoom]->GetName() + ":\n\n";

    for (int i = 0; i < listOfDevices.size(); i++)
    {
        // For each device check if it belongs to the specified room
        for (int j = 0; j < listOfRooms[indexOfRoom]->GetListOfINdexes().size(); j++)
        {
            // Compare the device index with the indexes stored in the room
            if (i == listOfRooms[indexOfRoom]->GetListOfINdexes()[j])
            {
                // Add the device name to the output string with numbering
                output += to_string(j + 1) + "- " + listOfDevices[i]->GetName() + "\n";
            }
        }
    }
    return output;
}

void Manager::DisactivateAllDevicesInRoom(int choosenRoomIndex)
{
    // Get the number of devices in the choosen room
    int roomSize = static_cast<int>(listOfRooms[choosenRoomIndex]->GetListOfINdexes().size());

    for (int i = 0; i < roomSize; i++)
    {
        // Get the index of the device from the room's list
        int deviceIndex = listOfRooms[choosenRoomIndex]->GetListOfINdexes()[i];
        // Deactivate the device at the retrieved index
        listOfDevices[deviceIndex]->Deactivate();
    }
    // Notify the user that all devices in the room have been deactivated
    cout << "All devices in " << listOfRooms[choosenRoomIndex]->GetName() << " are deactivated!" << endl;
}

void Manager::ActivateAllDevicesInRoom(int choosenRoomIndex)
{
    // Get the number of devices in the chosen room
    int roomSize = static_cast<int>(listOfRooms[choosenRoomIndex]->GetListOfINdexes().size());

    for (int i = 0; i < roomSize; i++)
    {
        // Get the index of the device from the room's list
        int deviceIndex = listOfRooms[choosenRoomIndex]->GetListOfINdexes()[i];
        // Activate the device at the retrieved index
        listOfDevices[deviceIndex]->Activate();
    }
    // Notify the user that all devices in the room have been activated
    cout << "All devices in " << listOfRooms[choosenRoomIndex]->GetName() << " are activated!" << endl;
}

void Manager::CopyRoom(int choosenRoomIndex)
{
    // Get the number of devices in the chosen room
    int roomSize = static_cast<int>(listOfRooms[choosenRoomIndex]->GetListOfINdexes().size());

    // Vector to store indexes of devices in the copied room
    vector<int> copyRoomDevicesIndexes;

    // Create a new room name by appending "_copy" to the original room's name
    string newRoomName = listOfRooms[choosenRoomIndex]->GetName() + "_copy";

    // Create a unique_ptr to a new Room object with the new room name
    unique_ptr<Room> copiedRoom = make_unique<Room>(newRoomName, copyRoomDevicesIndexes);

    // Variables to store copied device attributes
    int copyDeviceId;
    string copyDeviceName;
    string copyDeviceManufacturer;
    string copyDeviceRoom = newRoomName;
    DeviceType copyDeviceType;

    CameraQuality copyDeviceCameraQuality;
    PowerType copyDevicePowerType;

    int copyBrightnessLevel;
    ColorType copyDeviceColorType;

    int copyDeviceTargetTemperature;

    int copyDeviceVolumeLevel;

    // Iterate over each device in the original room to create copies
    for (int i = 0; i < roomSize; i++)
    {
        // Get the index of the current device in the original room
        int deviceIndex = listOfRooms[choosenRoomIndex]->GetListOfINdexes()[i];

        // Generate a unique ID for the copied device
        srand(time(0)); 
        int randomNumber = rand() % 10000 + 1; // Generates a number between 1 and 10000

        bool finding = true;
        while (finding)
        {
            bool idExists = false;

            // Check if the generated ID is already in use
            for (const unique_ptr<Device>& device : listOfDevices)
            {
                if (device->GetId() == randomNumber)
                {
                    idExists = true;
                    // Generate a new random number and break to restart the check
                    srand(time(0));
                    randomNumber = rand() % 10000 + 1;
                    break;
                }
            }

            // If the ID is unique assign it to the copied device
            if (!idExists)
            {
                copyDeviceId = randomNumber;
                finding = false;
            }
        }

        // Copy the device's attributes
        copyDeviceName = listOfDevices[deviceIndex]->GetName() + "_copy";
        copyDeviceManufacturer = listOfDevices[deviceIndex]->GetManufacturer();
        copyDeviceType = listOfDevices[deviceIndex]->GetType();

        // Based on the device type, create a new device and add it to listOfDevices
        if (copyDeviceType == DeviceType::SecurityCamera)
        {
            // Copy specific attributes for SecurityCamera
            copyDeviceCameraQuality = listOfDevices[deviceIndex]->GetCameraQuality();
            copyDevicePowerType = listOfDevices[deviceIndex]->GetCameraPowerType();
            listOfDevices.push_back(make_unique<SecurityCamera>(copyDeviceId, copyDeviceName, copyDeviceManufacturer, copyDeviceRoom, copyDeviceCameraQuality, copyDevicePowerType));
        }
        else if (copyDeviceType == DeviceType::SmartSpeaker)
        {
            // Copy specific attributes for SmartSpeaker
            copyDeviceVolumeLevel = listOfDevices[deviceIndex]->GetSpeakerVolumeOrBrightnessOrTemperature();
            listOfDevices.push_back(make_unique<SmartSpeaker>(copyDeviceId, copyDeviceName, copyDeviceManufacturer, copyDeviceRoom, copyDeviceVolumeLevel));
        }
        else if (copyDeviceType == DeviceType::SmartLight)
        {
            // Copy specific attributes for SmartLight
            copyBrightnessLevel = listOfDevices[deviceIndex]->GetSpeakerVolumeOrBrightnessOrTemperature();
            copyDeviceColorType = listOfDevices[deviceIndex]->GetColorType();
            listOfDevices.push_back(make_unique<SmartLight>(copyDeviceId, copyDeviceName, copyDeviceManufacturer,copyDeviceRoom, copyBrightnessLevel, copyDeviceColorType));
        }
        else if (copyDeviceType == DeviceType::Thermostat)
        {
            // Copy specific attributes for Thermostat
            copyDeviceTargetTemperature = listOfDevices[deviceIndex]->GetSpeakerVolumeOrBrightnessOrTemperature();
            listOfDevices.push_back(make_unique<Thermostat>(copyDeviceId, copyDeviceName,copyDeviceManufacturer,copyDeviceRoom,copyDeviceTargetTemperature));
        }

        // find the index of the newly added device and add it to the copied rooms device indexes
        for (int j = 0; j < listOfDevices.size(); j++)
        {
            if (copyDeviceName == listOfDevices[j]->GetName())
            {
                copyRoomDevicesIndexes.push_back(j);
            }
        }
    }

    // Update the copied rooms name and device indexes
    copiedRoom->SetName(newRoomName);
    copiedRoom->setListOfIndexes(copyRoomDevicesIndexes);

    //Add the copied room to the list of rooms
    listOfRooms.push_back(move(copiedRoom));

    // Notify the user that the room has been copied successfully
    cout << "A copy of " << listOfRooms[choosenRoomIndex]->GetName() << " was created and named " << newRoomName << endl;
}

void Manager::DeviceSettings()
{
    // Variables for the settings menu
    int selectedIndex;
    string messageDisplayedUnderList;

    // Determine where the user came from and set the selected device index accordingly
    // Also set the message that appears under the list based on where the back feature should take the user
    if (cameFromSearch)
    {
        // User came from the search interface
        selectedIndex = indexOfTheFoundDevice;
        messageDisplayedUnderList = BACK_TO_MAIN_MENU_MESSAGE;
    }
    else if (cameFromTheRoom)
    {
        // User came from the rooms interface
        selectedIndex = indexOfDeviceFromRoom;
        messageDisplayedUnderList = BACK_TO_ROOMS_LIST_MESSAGE;
    }
    else if (!cameFromTheRoom && !cameFromSearch)
    {
        // User came from the all devices interface
        selectedIndex = deviceOfChoice - 1; // Adjust for zero-based indexing
        messageDisplayedUnderList = BACK_TO_DEVICES_MESSAGE;
    }

    int choosenSetting;
    // Display the settings menu and get the user's choice
    inputValidation(choosenSetting, 0, static_cast<int>(SETTINGS_MENU.size()), MenuDisplay(SETTINGS_MESSAGE, SETTINGS_MENU) + DisplayLine(messageDisplayedUnderList));

    // Get a reference to the selected device
    unique_ptr<Device>& selectedDevice = listOfDevices[selectedIndex];

    // Display the back message and clear the screen
    cout << BACK_TO_DEVICES_MESSAGE << SETTINGS_CHOICE_MESSAGE;
    ClearScreen();

    switch (choosenSetting)
    {
    case 0: // The user chose to go back to the previous menu
        // Set where the back button leads based on where the user came from
        if (cameFromTheRoom)
        {
            uInterface = Interface::RoomManagement;
        }
        else if (cameFromSearch)
        {
            uInterface = Interface::MainMenu;
        }
        else
        {
            uInterface = Interface::DevicesList;
        }
        // Reset bools to prevent errors in subsequent accesses to the settings menu
        cameFromTheRoom = false;
        cameFromSearch = false;
        break;

    case 1: // The user chose to activate the device
        selectedDevice->Activate();
        cout << "Device activated." << endl;
        system("pause");  
        ClearScreen();    
        break;

    case 2: // The user chose to deactivate the device
        selectedDevice->Deactivate();
        cout << "Device deactivated." << endl;
        system("pause");  
        ClearScreen();   
        break;

    case 3: // The user chose to perform an interaction event
        selectedDevice->InteractionEvent();
        break;

    case 4: // The user chose to view all information about the device
        selectedDevice->ViewInfo();
        system("pause"); 
        ClearScreen();    
        break;

    case 5: // The user chose to change the connection status
        ChangeConnectionStatus(selectedDevice);
        break;

    case 6: // The user chose to edit general information (ID, Name, Manufacturer)
        uInterface = Interface::ChangeGeneralInfo;
        EditGeneralInfo(selectedDevice);
        break;

    case 7: // The user chose to delete the device
        RemoveDevice(selectedDevice, selectedIndex);
        break;
    }
}

void Manager::MainMenuNavigation()
{
    int choice;
    // Asks the user where he wants to navigate
    inputValidation(choice, 0, static_cast<int>(MAIN_MENU.size()), MenuDisplay(MAIN_MENU_MESSAGE, MAIN_MENU) + DisplayLine(MAIN_MENU_CHOICE_MESSAGE));
    cout << MAIN_MENU_CHOICE_MESSAGE;
    ClearScreen();

    switch (choice)
    {
    case 0:
        programStateBool = false;
    case 1:
        uInterface = Interface::DevicesList;
        break;
    case 2:
        uInterface = Interface::ConnectedDevices;
        break;
    case 3:
        uInterface = Interface::DisconnectedDevices;
        break;
    case 4:
        uInterface = Interface::AddDevice;
        break;
    case 5:
        uInterface = Interface::SearchDevice;
        break;
    case 6:
        uInterface = Interface::RoomManagement;
        break;
    }
}

void Manager::InitialiseDevices()
{
    LoadDevicesFromFile("DeviesDetails.json");
}

void Manager::InterfaceChoice()
{
    // Determine the current interface state and execute corresponding actions
    switch (uInterface)
    {
    case Interface::MainMenu:
        // Display and navigate the main menu
        MainMenuNavigation();
        break;

    case Interface::DevicesList:
        // The user chooses to see all devices
        DisplayListOfDevices(ALL_DEVICES_TEXT, listOfDevices, deviceOfChoice);
        inputValidation(deviceOfChoice, 0, static_cast<int>(listOfDevices.size()), "");
        ClearScreen();

        // Update the interface based on the user's choice
        uInterface = (deviceOfChoice == 0) ? Interface::MainMenu : Interface::DeviceSettings;
        break;

    case Interface::ConnectedDevices:
        // Display a list of all connected devices
        DisplayConnectedDevices();
        break;

    case Interface::DisconnectedDevices:
        // Display a list of all disconnected devices
        DisplayDisconnectedDevices();
        break;

    case Interface::DeviceSettings:
        // Access the settings menu for a specific device
        DeviceSettings();
        break;

    case Interface::AddDevice:
        // Add a new device to the system
        AddDevice();
        break;

    case Interface::SearchDevice:
        // Search for a device by its name
        SearchDevicesByName();
        break;

    case Interface::RoomManagement:
        // Manage rooms and room-related functionalities
        int choosenRoom = ManageRooms();
        break;
    }
}

void Manager::LoadDevicesFromFile(const string& DeviesDetails)
{
    // Clear existing devices
    listOfDevices.clear();

    // Open the file
    std::ifstream file(DeviesDetails);
    if (!file.is_open())
    {
        cout << "Error: Could not open file " << DeviesDetails << endl;
        return;
    }

    // Parse JSON
    json devicesJson;
    try 
    {
        file >> devicesJson;
    }
    catch (json::parse_error& e)
    {
        cout << "Error parsing JSON: " << e.what() << endl;
        return;
    }

    // Iterate through devices and add them to the list
    for (nlohmann::json::value_type device : devicesJson["devices"])
    {
        int id = device["id"];
        string name = device["name"];
        string manufacturer = device["manufacturer"];
        string room = device["room"];
        string typeStr = device["type"];
        ConnectionStatus connStatus = (device["connectionStatus"] == "Connected") ? ConnectionStatus::Connected : ConnectionStatus::Disconnected;

        // Create the appropriate device type
        if (typeStr == "SecurityCamera")
        {
            CameraQuality quality;
            if (device["cameraQuality"] == "FullHD_1080p")
            {
                quality = CameraQuality::FullHD_1080p;
            }

            else if (device["cameraQuality"] == "UltraHD_4K")
            {
                quality = CameraQuality::UltraHD_4K;
            }
            else
            {
                quality = CameraQuality::HD_720p;
            }

            PowerType power;
            if (device["powerType"] == "MainsPowered")
            {
                power = PowerType::MainsPowered;
            }

            else if (device["powerType"] == "BatteryPlusSolar")
            {
                power = PowerType::BatteryPlusSolar;
            }

            else
            {
                power = PowerType::Battery;
            }

            listOfDevices.push_back(make_unique<SecurityCamera>(id, name, manufacturer, room, quality, power));
        }
        else if (typeStr == "SmartLight")
        {
            int brightness = device["brightnessLevel"];

            ColorType color;
            if (device["colorType"] == "WarmWhite")
            {
                color = ColorType::WarmWhite;
            }
            else if (device["colorType"] == "CoolWhite")
            {
                color = ColorType::CoolWhite;
            }
            else
            {
                color = ColorType::RGB;
            }

            listOfDevices.push_back(make_unique<SmartLight>(id, name, manufacturer, room, brightness, color));
        }
        else if (typeStr == "SmartSpeaker")
        {
            int volume = device["volumeLevel"];
            listOfDevices.push_back(make_unique<SmartSpeaker>(id, name, manufacturer, room, volume));
        }
        else if (typeStr == "Thermostat") 
        {
            int temperature = device["targetTemp"];
            listOfDevices.push_back(make_unique<Thermostat>(id, name, manufacturer, room, temperature));
        }
        // Set connection status
        listOfDevices.back()->SetConnectionStatus(connStatus);
    }
}
