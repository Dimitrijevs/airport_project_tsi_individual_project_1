#include "passengers.h"
#include "dataTypes.h"
#include "fileManager.h"
#include "flights.h"
#include "utils.h"

#include <iomanip>
#include <iostream>

using namespace std;

const int ID_COLUMN_WIDTH = 6;
const int NAME_COLUMN_WIDTH = 32;
const int SURNAME_COLUMN_WIDTH = 32;
const int FLIGHT_COLUMN_WIDTH = 10;
const int TABLE_WIDTH = ID_COLUMN_WIDTH + NAME_COLUMN_WIDTH + SURNAME_COLUMN_WIDTH + FLIGHT_COLUMN_WIDTH;

const char ASK_USER_FOR_PASSENGER_ID[] = "Enter passenger ID: ";
const char ASK_USER_FOR_NAME[] = "Enter name: ";
const char ASK_USER_FOR_SURNAME[] = "Enter surname: ";

int findPassenger(const AirportData& data, int passengerId)
{
    for (int i = 0; i < data.passengerCount; i++)
    {
        if (data.passengers[i].id == passengerId)
        {
            return i;
        }
    }

    return NOT_FOUND;
}

int getNextPassengerId(const AirportData& data)
{
    int maxId = 0;

    for (int i = 0; i < data.passengerCount; i++)
    {
        if (data.passengers[i].id > maxId)
        {
            maxId = data.passengers[i].id;
        }
    }

    return maxId + 1;
}

int countPassengersOnFlight(const AirportData& data, int flightId)
{
    int passengerCount = 0;

    for (int i = 0; i < data.passengerCount; i++)
    {
        if (data.passengers[i].flightId == flightId)
        {
            passengerCount++;
        }
    }

    return passengerCount;
}

void printPassengersTable(const AirportData& data)
{
    cout << endl;
    cout << "MAIN MENU > PASSENGERS > VIEW ALL PASSENGERS";
    cout << endl;

    if (data.passengerCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    printLine(TABLE_WIDTH);
    cout << setw(ID_COLUMN_WIDTH) << "ID"
         << setw(NAME_COLUMN_WIDTH) << "Name"
         << setw(SURNAME_COLUMN_WIDTH) << "Surname"
         << setw(FLIGHT_COLUMN_WIDTH) << "Flight ID" << endl;
    printLine(TABLE_WIDTH);

    for (int i = 0; i < data.passengerCount; i++)
    {
        const Passenger& passenger = data.passengers[i];

        cout << setw(ID_COLUMN_WIDTH) << passenger.id
             << setw(NAME_COLUMN_WIDTH) << passenger.name
             << setw(SURNAME_COLUMN_WIDTH) << passenger.surname
             << setw(FLIGHT_COLUMN_WIDTH) << passenger.flightId << endl;
    }

    printLine(TABLE_WIDTH);
    cout << "Total passengers: " << data.passengerCount << endl;
}

static int readFlightWithFreeSeats(const AirportData& data)
{
    int flightIndex = readExistingFlight(data);

    if (flightIndex == NOT_FOUND)
    {
        return NOT_FOUND;
    }

    int passengerCount = countPassengersOnFlight(data, data.flights[flightIndex].id);

    if (passengerCount >= getSeatCountOfFlight(data, flightIndex))
    {
        cout << "No free seats on this flight" << endl;
        return NOT_FOUND;
    }

    return flightIndex;
}

void addPassenger(AirportData& data)
{
    cout << endl;
    cout << "MAIN MENU > PASSENGERS > ADD PASSENGER";
    cout << endl;

    if (data.passengerCount >= MAX_PASSENGERS)
    {
        cout << "Cannot add more records. Maximum is " << MAX_PASSENGERS << " passengers" << endl;
        return;
    }

    if (data.flightCount == 0)
    {
        cout << "There are no flights. Add a flight first" << endl;
        return;
    }

    int flightIndex = readFlightWithFreeSeats(data);

    if (flightIndex == NOT_FOUND)
    {
        cout << "The passenger is not added" << endl;
        return;
    }

    Passenger passenger;
    passenger.flightId = data.flights[flightIndex].id;
    readText(ASK_USER_FOR_NAME, passenger.name, MAX_NAME_LENGTH);
    readText(ASK_USER_FOR_SURNAME, passenger.surname, MAX_NAME_LENGTH);
    passenger.id = getNextPassengerId(data);

    data.passengers[data.passengerCount] = passenger;
    data.passengerCount++;
    savePassengers(data);

    cout << "Passenger added successfully. Passenger ID: " << passenger.id << endl;
}

static int readExistingPassenger(const AirportData& data)
{
    int passengerId = readInt(ASK_USER_FOR_PASSENGER_ID, FIRST_ID, MAX_ID);
    int index = findPassenger(data, passengerId);

    if (index == NOT_FOUND)
    {
        cout << "Passenger not found" << endl;
    }

    return index;
}

void editPassenger(AirportData& data)
{
    cout << endl;
    cout << "MAIN MENU > PASSENGERS > EDIT PASSENGER";
    cout << endl;

    if (data.passengerCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    int index = readExistingPassenger(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    Passenger changedPassenger = data.passengers[index];

    cout << "Current name: " << changedPassenger.name << endl;
    cout << "Current surname: " << changedPassenger.surname << endl;
    cout << "Current flight ID: " << changedPassenger.flightId << endl;

    readText(ASK_USER_FOR_NAME, changedPassenger.name, MAX_NAME_LENGTH);
    readText(ASK_USER_FOR_SURNAME, changedPassenger.surname, MAX_NAME_LENGTH);

    int flightIndex = readExistingFlight(data);

    if (flightIndex == NOT_FOUND)
    {
        cout << "The passenger is not changed" << endl;
        return;
    }

    int newFlightId = data.flights[flightIndex].id;
    bool isFlightChanged = newFlightId != changedPassenger.flightId;
    int passengerCount = countPassengersOnFlight(data, newFlightId);

    if (isFlightChanged && passengerCount >= getSeatCountOfFlight(data, flightIndex))
    {
        cout << "No free seats on this flight. The passenger is not changed" << endl;
        return;
    }

    changedPassenger.flightId = newFlightId;
    data.passengers[index] = changedPassenger;
    savePassengers(data);

    cout << "Passenger " << changedPassenger.id << " edited successfully" << endl;
}

static void deletePassengerAt(AirportData& data, int index)
{
    for (int i = index; i < data.passengerCount - 1; i++)
    {
        data.passengers[i] = data.passengers[i + 1];
    }

    data.passengerCount--;
}

void deletePassenger(AirportData& data)
{
    cout << endl;
    cout << "MAIN MENU > PASSENGERS > DELETE PASSENGER";
    cout << endl;

    if (data.passengerCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    int index = readExistingPassenger(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    int passengerId = data.passengers[index].id;

    deletePassengerAt(data, index);
    savePassengers(data);

    cout << "Passenger " << passengerId << " deleted successfully" << endl;
}

void deletePassengersOfFlight(AirportData& data, int flightId)
{
    for (int i = data.passengerCount - 1; i >= 0; i--)
    {
        if (data.passengers[i].flightId == flightId)
        {
            deletePassengerAt(data, i);
        }
    }
}
