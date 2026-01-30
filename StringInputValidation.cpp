#include "StringInputValidation.h"

// Function to validate string input
void StringInputValidation(string& inputString, const string& prompt)
{
    while (true)
    {
        cout << prompt;
        cin >> inputString;

        if (inputString.empty())
        {
            cout << "Invalid input! Please enter a non-empty string." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
}