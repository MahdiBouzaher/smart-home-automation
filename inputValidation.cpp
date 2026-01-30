#include "inputValidation.h"

// Function to validate user input within a specified range
void inputValidation(int& attributeVariable, int lowerBound, int higherBound,const string message)
{
    while (true)  
    {
        cout << message << endl;
        cin >> attributeVariable;

        // Check if input is invalid: either non-numeric or out of bounds
        if (cin.fail() || attributeVariable < lowerBound || attributeVariable > higherBound)
        {
            cout << "Invalid input! Please enter a number between " << lowerBound << " and " << higherBound << "." << endl;
            system("pause");
            ClearScreen();
            cin.clear();  
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discards invalid input
        }
        else
        {
            break;  
        }
    }
}
