#pragma once
#include<iostream>
#include<string>
#include <algorithm>
#include"IsIdUnique.h"
#include"StringInputValidation.h"

using namespace std;

// Function to collect common information for a device
void CollectCommonInfos(int& chosenId, string& chosenName, string& chosenManufacturer, const vector<unique_ptr<Device>>& devicesVector, string& choosenRoom);

