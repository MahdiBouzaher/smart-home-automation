#include "Room.h"

// Returns the name of the room
string Room::GetName()
{
    return roomName;
}

// Sets a new name for the room
void Room::SetName(string newRoomName)
{
    roomName = newRoomName; 
}

// Returns the list of indices of devices in the room
vector<int> Room::GetListOfINdexes()
{
    return indexes; 
}

// Sets the list of indices of devices in the room
void Room::setListOfIndexes(vector<int> indexes)
{
    this->indexes = indexes;  
}

// Adds a device index to the rooms list of device indices
void Room::addDeviceIndex(int index) 
{
    indexes.push_back(index);  
}
