#include "dataTypes.h"
#include "fileManager.h"
#include "menu.h"
#include "utils.h"

#include <iostream>

using namespace std;

int main()
{
    static AirportData data = {};
    loadAllData(data);
    waitForEnter();

    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Exit)
    do
    {
        showMainMenu();
        choice = readMenuChoice(MAIN_CALCULATIONS);

        if (choice == MAIN_PLANES)
        {
            planesMenu(data);
        }
        else if (choice == MAIN_FLIGHTS)
        {
            flightsMenu(data);
        }
        else if (choice == MAIN_PASSENGERS)
        {
            passengersMenu(data);
        }
        else if (choice == MAIN_CALCULATIONS)
        {
            calculationsMenu(data);
        }
        else if (choice == MAIN_EXIT)
        {
            // cout << endl works as a \n
            cout << endl;
            cout << "Goodbye!";
            cout << endl;
        }
        else
        {
            showWrongChoice();
        }
    }
    while (choice != MAIN_EXIT);

    return 0;
}
