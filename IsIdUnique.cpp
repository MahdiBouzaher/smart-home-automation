#include "IsIdUnique.h"
#include <iostream>
#include <vector>
#include <memory>

using namespace std;

// Definition for the function GetUniqueId
int GetUniqueId(const vector<unique_ptr<Device>>& devices, int id)
{
    inputValidation(id, 0,10000, "ID: ");
    bool finding = true;
    while (finding)
    {
        bool idExists = false;

        // Check if ID is already in use
        for (int i = 0 ; i < devices.size() ; i++)
        {
            if (devices[i]->GetId() == id)
            {
                idExists = true;
                ClearScreen();
                cout << "ID already used! Try another: ";
                cin >> id;
                break; 
            }
        }

        // If ID is unique, return it
        if (!idExists)
        {
            return id;
        }
    }
}
