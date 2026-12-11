#include "menu.h"
#include "calculations.h"
#include "flights.h"
#include "passengers.h"
#include "planes.h"
#include "utils.h"

#include <iostream>

using namespace std;

const int MENU_WIDTH = 45;
const char WRONG_CHOICE_MESSAGE[] = "Wrong choice. Please try again";

static void showBanner()
{
    clearScreen();
    cout << "=============================================" << endl;
    cout << "         RIGA AIRPORT - ADMINISTRATION" << endl;
    cout << "=============================================" << endl;
}

static void showMenuHeader(const char title[])
{
    showBanner();
    // cout << endl works as a \n
    cout << endl;
    cout << title;
    cout << endl;
    printLine(MENU_WIDTH);
}

static void showMenuFooter()
{
    printLine(MENU_WIDTH);
}

void showWrongChoice()
{
    cout << WRONG_CHOICE_MESSAGE << endl;
    waitForEnter();
}

void showMainMenu()
{
    showMenuHeader("MAIN MENU");
    cout << "1. Planes" << endl;
    cout << "2. Flights" << endl;
    cout << "3. Passengers" << endl;
    cout << "4. Calculations" << endl;
    cout << "0. Exit" << endl;
    showMenuFooter();
}

// & = reference to the real data, changes here change the original
void planesMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > PLANES");
        cout << "1. View all planes" << endl;
        cout << "2. Add plane" << endl;
        cout << "3. Edit plane" << endl;
        cout << "4. Delete plane" << endl;
        cout << "0. Return to main menu" << endl;
        showMenuFooter();

        choice = readMenuChoice(DATA_DELETE);

        if (choice == DATA_VIEW)
        {
            printPlanesTable(data);
            waitForEnter();
        }
        else if (choice == DATA_ADD)
        {
            addPlane(data);
            waitForEnter();
        }
        else if (choice == DATA_EDIT)
        {
            editPlane(data);
            waitForEnter();
        }
        else if (choice == DATA_DELETE)
        {
            deletePlane(data);
            waitForEnter();
        }
        else if (choice != DATA_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != DATA_RETURN);
}

// & = reference to the real data, changes here change the original
void flightsMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > FLIGHTS");
        cout << "1. View all flights" << endl;
        cout << "2. Add flight" << endl;
        cout << "3. Edit flight" << endl;
        cout << "4. Delete flights" << endl;
        cout << "5. Search flights" << endl;
        cout << "6. Sort flights" << endl;
        cout << "0. Return to main menu" << endl;
        showMenuFooter();

        choice = readMenuChoice(DATA_SORT);

        if (choice == DATA_VIEW)
        {
            printAllFlights(data);
            waitForEnter();
        }
        else if (choice == DATA_ADD)
        {
            addFlight(data);
            waitForEnter();
        }
        else if (choice == DATA_EDIT)
        {
            editFlight(data);
            waitForEnter();
        }
        else if (choice == DATA_DELETE)
        {
            deleteFlightsMenu(data);
        }
        else if (choice == DATA_SEARCH)
        {
            searchFlightsMenu(data);
        }
        else if (choice == DATA_SORT)
        {
            sortFlightsMenu(data);
        }
        else if (choice != DATA_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != DATA_RETURN);
}

// & = reference to the real data, changes here change the original
void passengersMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > PASSENGERS");
        cout << "1. View all passengers" << endl;
        cout << "2. Add passenger" << endl;
        cout << "3. Edit passenger" << endl;
        cout << "4. Delete passenger" << endl;
        cout << "0. Return to main menu" << endl;
        showMenuFooter();

        choice = readMenuChoice(DATA_DELETE);

        if (choice == DATA_VIEW)
        {
            printPassengersTable(data);
            waitForEnter();
        }
        else if (choice == DATA_ADD)
        {
            addPassenger(data);
            waitForEnter();
        }
        else if (choice == DATA_EDIT)
        {
            editPassenger(data);
            waitForEnter();
        }
        else if (choice == DATA_DELETE)
        {
            deletePassenger(data);
            waitForEnter();
        }
        else if (choice != DATA_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != DATA_RETURN);
}

// & = reference to the real data, changes here change the original
void calculationsMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > CALCULATIONS");
        cout << "1. Average ticket price" << endl;
        cout << "2. Total earnings for a flight" << endl;
        cout << "3. Occupancy of a flight" << endl;
        cout << "4. Flights and passengers for each plane" << endl;
        cout << "0. Return to main menu" << endl;
        showMenuFooter();

        choice = readMenuChoice(CALCULATIONS_PLANE_STATISTICS);

        if (choice == CALCULATIONS_AVERAGE_PRICE)
        {
            calculateAveragePrice(data);
            waitForEnter();
        }
        else if (choice == CALCULATIONS_FLIGHT_EARNINGS)
        {
            calculateFlightEarnings(data);
            waitForEnter();
        }
        else if (choice == CALCULATIONS_FLIGHT_OCCUPANCY)
        {
            calculateFlightOccupancy(data);
            waitForEnter();
        }
        else if (choice == CALCULATIONS_PLANE_STATISTICS)
        {
            printPlaneStatistics(data);
            waitForEnter();
        }
        else if (choice != CALCULATIONS_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != CALCULATIONS_RETURN);
}

// & = reference to the real data, changes here change the original
void deleteFlightsMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > FLIGHTS > DELETE FLIGHTS");
        cout << "1. By flight ID" << endl;
        cout << "2. By plane" << endl;
        cout << "3. By departure date" << endl;
        cout << "0. Return" << endl;
        showMenuFooter();

        choice = readMenuChoice(DELETE_BEFORE_DATE);

        if (choice == DELETE_BY_ID)
        {
            deleteFlightById(data);
            waitForEnter();
        }
        else if (choice == DELETE_BY_PLANE)
        {
            deleteFlightsByPlane(data);
            waitForEnter();
        }
        else if (choice == DELETE_BEFORE_DATE)
        {
            deleteFlightsBeforeDate(data);
            waitForEnter();
        }
        else if (choice != DELETE_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != DELETE_RETURN);
}

// & = reference to the real data, changes here change the original
void searchFlightsMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > FLIGHTS > SEARCH FLIGHTS");
        cout << "1. By destination" << endl;
        cout << "2. By ticket price range" << endl;
        cout << "3. By departure date" << endl;
        cout << "0. Return" << endl;
        showMenuFooter();

        choice = readMenuChoice(SEARCH_BY_DATE);

        if (choice == SEARCH_BY_DESTINATION)
        {
            searchByDestination(data);
            waitForEnter();
        }
        else if (choice == SEARCH_BY_PRICE_RANGE)
        {
            searchByPriceRange(data);
            waitForEnter();
        }
        else if (choice == SEARCH_BY_DATE)
        {
            searchByDate(data);
            waitForEnter();
        }
        else if (choice != SEARCH_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != SEARCH_RETURN);
}

// & = reference to the real data, changes here change the original
void sortFlightsMenu(AirportData& data)
{
    int choice;

    // do while = show the menu at least once, then show it again after each action until the user chooses 0 (Return)
    do
    {
        showMenuHeader("MAIN MENU > FLIGHTS > SORT FLIGHTS");
        cout << "1. By ticket price" << endl;
        cout << "2. By destination" << endl;
        cout << "3. By departure date and time" << endl;
        cout << "0. Return" << endl;
        showMenuFooter();

        choice = readMenuChoice(SORT_BY_DEPARTURE);

        if (choice == SORT_BY_PRICE)
        {
            sortByPrice(data);
            waitForEnter();
        }
        else if (choice == SORT_BY_DESTINATION)
        {
            sortByDestination(data);
            waitForEnter();
        }
        else if (choice == SORT_BY_DEPARTURE)
        {
            sortByDeparture(data);
            waitForEnter();
        }
        else if (choice != SORT_RETURN)
        {
            showWrongChoice();
        }
    }
    while (choice != SORT_RETURN);
}
