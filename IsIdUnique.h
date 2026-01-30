#pragma once
#include<iostream>
#include<vector>
#include"Device.h"

// Function that makes sure the newely copied devices have unique ids
int GetUniqueId(const vector<unique_ptr<Device>>& devices, int id);


