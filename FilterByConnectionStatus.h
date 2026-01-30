#pragma once
#include<iostream>
#include<vector>
#include<memory>
#include"Device.h"
#include"EnumInterface.h"
#include"inputvalidation.h"
#include"ListOfDevices.h"
#include "clearScreen.h"
using namespace std;

// Function to filter devices by connection status and return a vector of indexes 
vector<int> FilterByConnectionStatus(const vector<unique_ptr<Device>>& devices, ConnectionStatus statusToFilter, const string& deviceListString, int& deviceChoice, Interface& userInterface);
