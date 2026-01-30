#include "MenuDisplay.h"

// Displays a menu
string MenuDisplay(const string message, const vector<string> stringsVector) 
{
    // First display the message
    string output = message + "\n";

    // Display menu items
    for (size_t i = 0; i < stringsVector.size(); ++i) 
    {
        output += to_string(i + 1) + "- " + stringsVector[i] + "\n";
    }

    return output;
}
