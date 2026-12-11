#include "planes.h"
#include "fileManager.h"
#include "flights.h"
#include "utils.h"

#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

const int MIN_SEATS = 1;
const int MAX_SEATS = 500;

const int NUMBER_COLUMN_WIDTH = 5;
const int REGISTRATION_COLUMN_WIDTH = 14;
const int MODEL_COLUMN_WIDTH = 32;
const int SEATS_COLUMN_WIDTH = 6;
const int TABLE_WIDTH = NUMBER_COLUMN_WIDTH + REGISTRATION_COLUMN_WIDTH + MODEL_COLUMN_WIDTH + SEATS_COLUMN_WIDTH;

const char ASK_USER_FOR_REGISTRATION[] = "Enter registration number (for example, YL-ABC): ";
const char ASK_USER_FOR_MODEL[] = "Enter model (for example, Airbus A220-300): ";
const char ASK_USER_FOR_SEATS[] = "Enter number of seats (1-500): ";

// & = reference to the real data (no copy), const = read-only
int findPlane(const AirportData& data, const char registrationNumber[])
{
    for (int i = 0; i < data.planeCount; i++)
    {
        // strcmp = compares two strings letter by letter, 0 means they are the same (== would not work for char arrays)
        if (strcmp(data.planes[i].registrationNumber, registrationNumber) == 0)
        {
            return i;
        }
    }

    return NOT_FOUND;
}

// & = reference to the real plane (no copy), const = read-only
static void printPlaneRow(const Plane& plane, int number)
{
    // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
    cout << setw(NUMBER_COLUMN_WIDTH) << number
         << setw(REGISTRATION_COLUMN_WIDTH) << plane.registrationNumber
         << setw(MODEL_COLUMN_WIDTH) << plane.model
         << setw(SEATS_COLUMN_WIDTH) << plane.seatCount << endl;
}

// & = reference to the real data (no copy), const = read-only
void printPlanesTable(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > PLANES > VIEW ALL PLANES";
    cout << endl;

    if (data.planeCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    printLine(TABLE_WIDTH);
    // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
    cout << setw(NUMBER_COLUMN_WIDTH) << "No"
         << setw(REGISTRATION_COLUMN_WIDTH) << "Registration"
         << setw(MODEL_COLUMN_WIDTH) << "Model"
         << setw(SEATS_COLUMN_WIDTH) << "Seats" << endl;
    printLine(TABLE_WIDTH);

    for (int i = 0; i < data.planeCount; i++)
    {
        printPlaneRow(data.planes[i], i + 1);
    }

    printLine(TABLE_WIDTH);
    cout << "Total planes: " << data.planeCount << endl;
}

// & = reference to the real data (no copy), const = read-only
static int readExistingPlane(const AirportData& data)
{
    char registrationNumber[MAX_REGISTRATION_LENGTH + 1];
    readText(ASK_USER_FOR_REGISTRATION, registrationNumber, MAX_REGISTRATION_LENGTH);
    convertToUpperCase(registrationNumber);

    int index = findPlane(data, registrationNumber);

    if (index == NOT_FOUND)
    {
        cout << "Plane not found" << endl;
    }

    return index;
}

// & = reference to the real data, changes here change the original
void addPlane(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > PLANES > ADD PLANE";
    cout << endl;

    if (data.planeCount >= MAX_PLANES)
    {
        cout << "Cannot add more records. Maximum is " << MAX_PLANES << " planes" << endl;
        return;
    }

    Plane plane;
    readText(ASK_USER_FOR_REGISTRATION, plane.registrationNumber, MAX_REGISTRATION_LENGTH);
    convertToUpperCase(plane.registrationNumber);

    if (findPlane(data, plane.registrationNumber) != NOT_FOUND)
    {
        cout << "Plane with this registration number already exists. The plane is not added" << endl;
        return;
    }

    readText(ASK_USER_FOR_MODEL, plane.model, MAX_MODEL_LENGTH);
    plane.seatCount = readInt(ASK_USER_FOR_SEATS, MIN_SEATS, MAX_SEATS);

    data.planes[data.planeCount] = plane;
    data.planeCount++;
    savePlanes(data);

    cout << "Plane " << plane.registrationNumber << " added successfully" << endl;
}

// & = reference to the real data, changes here change the original
void editPlane(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > PLANES > EDIT PLANE";
    cout << endl;

    int index = readExistingPlane(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    // & = reference to the real plane in the list, changes here change the list
    Plane& plane = data.planes[index];

    cout << "Current model: " << plane.model << endl;
    cout << "Current number of seats: " << plane.seatCount << endl;

    readText(ASK_USER_FOR_MODEL, plane.model, MAX_MODEL_LENGTH);
    plane.seatCount = readInt(ASK_USER_FOR_SEATS, MIN_SEATS, MAX_SEATS);
    savePlanes(data);

    cout << "Plane " << plane.registrationNumber << " edited successfully" << endl;
}

// & = reference to the real data, changes here change the original
void deletePlane(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > PLANES > DELETE PLANE";
    cout << endl;

    int index = readExistingPlane(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    char registrationNumber[MAX_REGISTRATION_LENGTH + 1];
    strcpy(registrationNumber, data.planes[index].registrationNumber);

    int flightCount = countFlightsOfPlane(data, registrationNumber);
    int passengerCount = countPassengersOfPlane(data, registrationNumber);

    if (flightCount > 0)
    {
        cout << "This plane has " << flightCount << " flights with " << passengerCount
             << " passengers. They will also be deleted" << endl;

        if (!readYesNo("Delete the plane?"))
        {
            cout << "Nothing is deleted" << endl;
            return;
        }
    }

    deleteFlightsOfPlane(data, registrationNumber);

    for (int i = index; i < data.planeCount - 1; i++)
    {
        data.planes[i] = data.planes[i + 1];
    }

    data.planeCount--;
    savePlanes(data);
    saveFlights(data);
    savePassengers(data);

    cout << "Plane " << registrationNumber << " deleted successfully" << endl;
}
