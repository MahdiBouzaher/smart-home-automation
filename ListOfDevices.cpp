#include "ListOfDevices.h"

// Display list of devices
void DisplayListOfDevices(string nameOfTheList,const vector<unique_ptr<Device>>& listOfTheDevices, int userDeviceChoice)
{
    cout << nameOfTheList << ":\n\n" << "Select a device:\n";

    for (size_t i = 0; i < listOfTheDevices.size(); i++)
    {
        cout << i + 1 << "- " << listOfTheDevices[i]->GetName() << endl;
    }

    cout << "---------------------------\n"
        << "0- Back to the main menu\n";
}
