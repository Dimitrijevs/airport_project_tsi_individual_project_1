#include "fileManager.h"
#include "dataTypes.h"

#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>

using namespace std;

const char DATA_FOLDER[] = "data";
const char PLANES_FILE[] = "data/planes.txt";
const char FLIGHTS_FILE[] = "data/flights.txt";
const char PASSENGERS_FILE[] = "data/passengers.txt";

const int RECORD_BUFFER_SIZE = 512;
const int FIELD_BUFFER_SIZE = 128;

static bool readField(const char record[], int& position, char field[], int maxLength)
{
    int length = 0;

    while (record[position] != FIELD_SEPARATOR && record[position] != '\0')
    {
        if (length >= maxLength)
        {
            return false;
        }

        field[length] = record[position];
        length++;
        position++;
    }

    field[length] = '\0';

    if (record[position] == FIELD_SEPARATOR)
    {
        position++;
    }

    return length > 0;
}

static bool readIntField(const char record[], int& position, int& value)
{
    char field[FIELD_BUFFER_SIZE];

    if (!readField(record, position, field, FIELD_BUFFER_SIZE - 1))
    {
        return false;
    }

    char* end;
    value = static_cast<int>(strtol(field, &end, DECIMAL_BASE));

    return *end == '\0';
}

static bool readDoubleField(const char record[], int& position, double& value)
{
    char field[FIELD_BUFFER_SIZE];

    if (!readField(record, position, field, FIELD_BUFFER_SIZE - 1))
    {
        return false;
    }

    char* end;
    value = strtod(field, &end);

    return *end == '\0' && isfinite(value);
}

static bool isRecordFullyRead(const char record[], int position)
{
    return record[position] == '\0';
}

static void removeLineEnd(char record[])
{
    int length = static_cast<int>(strlen(record));

    if (length > 0 && record[length - 1] == '\r')
    {
        record[length - 1] = '\0';
    }
}

static bool parsePlane(const char record[], Plane& plane)
{
    int position = 0;

    if (!readField(record, position, plane.registrationNumber, MAX_REGISTRATION_LENGTH))
    {
        return false;
    }

    if (!readField(record, position, plane.model, MAX_MODEL_LENGTH))
    {
        return false;
    }

    if (!readIntField(record, position, plane.seatCount))
    {
        return false;
    }

    return isRecordFullyRead(record, position);
}

static bool parseFlight(const char record[], Flight& flight)
{
    int position = 0;

    if (!readIntField(record, position, flight.id))
    {
        return false;
    }

    if (!readField(record, position, flight.destination, MAX_DESTINATION_LENGTH))
    {
        return false;
    }

    if (!readIntField(record, position, flight.departureDate.day))
    {
        return false;
    }

    if (!readIntField(record, position, flight.departureDate.month))
    {
        return false;
    }

    if (!readIntField(record, position, flight.departureDate.year))
    {
        return false;
    }

    if (!readIntField(record, position, flight.departureTime.hours))
    {
        return false;
    }

    if (!readIntField(record, position, flight.departureTime.minutes))
    {
        return false;
    }

    if (!readField(record, position, flight.planeRegistration, MAX_REGISTRATION_LENGTH))
    {
        return false;
    }

    if (!readDoubleField(record, position, flight.ticketPrice))
    {
        return false;
    }

    return isRecordFullyRead(record, position);
}

static bool parsePassenger(const char record[], Passenger& passenger)
{
    int position = 0;

    if (!readIntField(record, position, passenger.id))
    {
        return false;
    }

    if (!readField(record, position, passenger.name, MAX_NAME_LENGTH))
    {
        return false;
    }

    if (!readField(record, position, passenger.surname, MAX_NAME_LENGTH))
    {
        return false;
    }

    if (!readIntField(record, position, passenger.flightId))
    {
        return false;
    }

    return isRecordFullyRead(record, position);
}

static void showLoadResult(const char fileName[], int loadedCount, int skippedCount)
{
    cout << "File " << fileName << ": " << loadedCount << " records loaded" << endl;

    if (skippedCount > 0)
    {
        cout << "File " << fileName << ": " << skippedCount << " incorrect records were skipped" << endl;
    }
}

static void loadPlanes(AirportData& data)
{
    data.planeCount = 0;

    ifstream file(PLANES_FILE);

    if (!file.is_open())
    {
        cout << "File " << PLANES_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    char record[RECORD_BUFFER_SIZE];
    int skippedCount = 0;

    while (file.getline(record, RECORD_BUFFER_SIZE))
    {
        removeLineEnd(record);

        if (record[0] == '\0')
        {
            continue;
        }

        Plane plane;

        if (data.planeCount < MAX_PLANES && parsePlane(record, plane))
        {
            data.planes[data.planeCount] = plane;
            data.planeCount++;
        }
        else
        {
            skippedCount++;
        }
    }

    showLoadResult(PLANES_FILE, data.planeCount, skippedCount);
}

static void loadFlights(AirportData& data)
{
    data.flightCount = 0;

    ifstream file(FLIGHTS_FILE);

    if (!file.is_open())
    {
        cout << "File " << FLIGHTS_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    char record[RECORD_BUFFER_SIZE];
    int skippedCount = 0;

    while (file.getline(record, RECORD_BUFFER_SIZE))
    {
        removeLineEnd(record);

        if (record[0] == '\0')
        {
            continue;
        }

        Flight flight;

        if (data.flightCount < MAX_FLIGHTS && parseFlight(record, flight))
        {
            data.flights[data.flightCount] = flight;
            data.flightCount++;
        }
        else
        {
            skippedCount++;
        }
    }

    showLoadResult(FLIGHTS_FILE, data.flightCount, skippedCount);
}

static void loadPassengers(AirportData& data)
{
    data.passengerCount = 0;

    ifstream file(PASSENGERS_FILE);

    if (!file.is_open())
    {
        cout << "File " << PASSENGERS_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    char record[RECORD_BUFFER_SIZE];
    int skippedCount = 0;

    while (file.getline(record, RECORD_BUFFER_SIZE))
    {
        removeLineEnd(record);

        if (record[0] == '\0')
        {
            continue;
        }

        Passenger passenger;

        if (data.passengerCount < MAX_PASSENGERS && parsePassenger(record, passenger))
        {
            data.passengers[data.passengerCount] = passenger;
            data.passengerCount++;
        }
        else
        {
            skippedCount++;
        }
    }

    showLoadResult(PASSENGERS_FILE, data.passengerCount, skippedCount);
}

void loadAllData(AirportData& data)
{
    filesystem::create_directory(DATA_FOLDER);

    loadPlanes(data);
    loadFlights(data);
    loadPassengers(data);
}

void savePlanes(const AirportData& data)
{
    ofstream file(PLANES_FILE);

    if (!file.is_open())
    {
        cout << "Error: file " << PLANES_FILE << " cannot be saved" << endl;
        return;
    }

    for (int i = 0; i < data.planeCount; i++)
    {
        const Plane& plane = data.planes[i];

        file << plane.registrationNumber << FIELD_SEPARATOR
             << plane.model << FIELD_SEPARATOR
             << plane.seatCount << endl;
    }
}

void saveFlights(const AirportData& data)
{
    ofstream file(FLIGHTS_FILE);

    if (!file.is_open())
    {
        cout << "Error: file " << FLIGHTS_FILE << " cannot be saved" << endl;
        return;
    }

    file << fixed << setprecision(PRICE_PRECISION);

    for (int i = 0; i < data.flightCount; i++)
    {
        const Flight& flight = data.flights[i];

        file << flight.id << FIELD_SEPARATOR
             << flight.destination << FIELD_SEPARATOR
             << flight.departureDate.day << FIELD_SEPARATOR
             << flight.departureDate.month << FIELD_SEPARATOR
             << flight.departureDate.year << FIELD_SEPARATOR
             << flight.departureTime.hours << FIELD_SEPARATOR
             << flight.departureTime.minutes << FIELD_SEPARATOR
             << flight.planeRegistration << FIELD_SEPARATOR
             << flight.ticketPrice << endl;
    }
}

void savePassengers(const AirportData& data)
{
    ofstream file(PASSENGERS_FILE);

    if (!file.is_open())
    {
        cout << "Error: file " << PASSENGERS_FILE << " cannot be saved" << endl;
        return;
    }

    for (int i = 0; i < data.passengerCount; i++)
    {
        const Passenger& passenger = data.passengers[i];

        file << passenger.id << FIELD_SEPARATOR
             << passenger.name << FIELD_SEPARATOR
             << passenger.surname << FIELD_SEPARATOR
             << passenger.flightId << endl;
    }
}
