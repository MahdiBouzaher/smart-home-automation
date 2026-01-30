#pragma once
#include<iostream>
#include<vector>
#include<memory>
#include"EnumInterface.h"
#include"inputValidation.h"
#include "Device.h"
using namespace std;

// Function that displays a list of devices names 
void DisplayListOfDevices(string nameOfTheList, const vector<unique_ptr<Device>>& listOfDevices, int userDeviceChoice);


