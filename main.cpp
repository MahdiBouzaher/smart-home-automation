#include <iostream>
#include "Manager.h"
#define _CRTDBG_MAP_ALLOC 
#include<crtdbg.h>
using namespace std;
int main() 
{
    {
        // bool to control the main program loop
        bool ProgramState = true;

        // Vectors to hold smart pointers to devices and rooms
        vector<unique_ptr<Device>> devices;
        vector<unique_ptr<Room>> rooms;

        // Initialize the user interface to start at the Main Menu
        Interface userInterface = Interface::MainMenu;

        // Variables to keep track of user choices and selections
        int deviceChoice = -1;

        // booleanss to indicate where the user came from in the interface navigation
        bool cameFromSearchInterface = false;
        bool cameFromRooms = false;

        // Variables to keep track of specific devices or rooms when navigating
        int indexOfSeachedDevice = -1;
        int indexOfDeviceFromRooms = -1;

        // Create an instance of the Manager class 
        Manager programManager( devices, userInterface, cameFromSearchInterface,cameFromRooms, indexOfSeachedDevice,indexOfDeviceFromRooms, deviceChoice,rooms, ProgramState);

        // Initialize default devices or perform any startup configurations
        programManager.InitialiseDevices();

        // Main program loop continues until ProgramState is set to false
        while (ProgramState)
        {
            programManager.InterfaceChoice();
        }
    }
    _CrtDumpMemoryLeaks(); // Memory leak detection
}