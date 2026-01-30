#pragma once
#include <iostream>
#include <vector>

using namespace std;

class Room 
{
private:
    string roomName;  
    vector<int> indexes;  

public:
    // Constructor: Initializes the room with a name and a list of device indices
    Room(string roomN, vector<int> idsDevices) : roomName(roomN), indexes(idsDevices) {}

    // Returns the room name
    string GetName();

    // Sets a new name for the room
    void SetName(string newRoomName);

    // Returns the list of device indices in the room
    vector<int> GetListOfINdexes();

    // Sets the list of device indices for the room
    void setListOfIndexes(vector<int> indexes);

    // Add a device index to the room s list
    void addDeviceIndex(int index);
};
