#include "fileManager.h"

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

// a char array must have a fixed size, so i choose one big enough
// RECORD_BUFFER_SIZE = places for one record (line) from the file (max 511 letters + 1 for the end mark '\0')
// FIELD_BUFFER_SIZE = places for one number part of the record (line) between ';' (max 127 letters + 1 for '\0')
// the size is also passed to the reading functions, so they never write past the end of the array
const int RECORD_BUFFER_SIZE = 512;
const int FIELD_BUFFER_SIZE = 128;

// & = reference to the real position, changes here change the original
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

// & = reference to the real position and value, changes here change the original
static bool readIntField(const char record[], int& position, int& value)
{
    // array for one number field (FIELD_BUFFER_SIZE places), -1 keeps the last place free for '\0'
    char field[FIELD_BUFFER_SIZE];

    if (!readField(record, position, field, FIELD_BUFFER_SIZE - 1))
    {
        return false;
    }

    // turn the text into a whole number, for example "220" -> 220
    // strtol = string to long, 10 = normal numbers (digits 0-9)
    // &end = end does not tell strtol where to stop, strtol stops by itself at the first non-digit
    //        and then puts in end the place where it stopped, so we can check it below
    // static_cast<int> = turn the long number into an int
    char* end;
    value = static_cast<int>(strtol(field, &end, 10));

    // *end = the letter where reading stopped, '\0' means the whole text was a number (not "22x")
    return *end == '\0';
}

// & = reference to the real position and value, changes here change the original
static bool readDoubleField(const char record[], int& position, double& value)
{
    // array for one number field (FIELD_BUFFER_SIZE places), -1 keeps the last place free for '\0'
    char field[FIELD_BUFFER_SIZE];

    if (!readField(record, position, field, FIELD_BUFFER_SIZE - 1))
    {
        return false;
    }

    // turn the text into a number with a decimal point, for example "55.55" -> 55.55
    // strtod = string to double
    // &end = end does not tell strtod where to stop, strtod stops by itself at the first letter that is not part of a number
    //        and then puts in end the place where it stopped, so we can check it below
    char* end;
    value = strtod(field, &end);

    // *end = the letter where reading stopped, '\0' means the whole text was a number (not "55.5x")
    return *end == '\0';
}

static bool isRecordFullyRead(const char record[], int position)
{
    return record[position] == '\0';
}

// files made on Windows end each line with "\r\n", on Mac / Linux only with "\n"
// getline removes "\n", but "\r" stays at the end, so a number like "220\r" would not be read
// this function removes that "\r", so the program works with files from Windows too
static void removeLineEnd(char record[])
{
    // strlen = count of letters in the record
    int length = static_cast<int>(strlen(record));

    // if the last letter is "\r", put the end mark '\0' in its place to cut it off
    if (length > 0 && record[length - 1] == '\r')
    {
        record[length - 1] = '\0';
    }
}

// & = reference to the real plane, changes here change the original
// reads one record like "AB;AirScooter 1.5;220" and puts each field into the plane
// returns true if the whole record is correct, false if something is wrong (then the record is skipped)
static bool parsePlane(const char record[], Plane& plane)
{
    // position = where we are in the record, it moves forward after each field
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

    // all fields are read, check that there is no extra text left
    return isRecordFullyRead(record, position);
}

// & = reference to the real flight, changes here change the original
// reads one record like "1;Vilnius;15;2;2026;8;30;AB;55.55" and puts each field into the flight
// returns true if the whole record is correct, false if something is wrong (then the record is skipped)
static bool parseFlight(const char record[], Flight& flight)
{
    // position = where we are in the record, it moves forward after each field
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

    // all fields are read, check that there is no extra text left
    return isRecordFullyRead(record, position);
}

// & = reference to the real passenger, changes here change the original
// reads one record like "1;John;Smith;1" and puts each field into the passenger
// returns true if the whole record is correct, false if something is wrong (then the record is skipped)
static bool parsePassenger(const char record[], Passenger& passenger)
{
    // position = where we are in the record, it moves forward after each field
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

    // all fields are read, check that there is no extra text left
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

// & = reference to the real data, changes here change the original
static void loadPlanes(AirportData& data)
{
    data.planeCount = 0;

    ifstream file(PLANES_FILE);

    if (!file.is_open())
    {
        cout << "File " << PLANES_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    // array for one record (line) (RECORD_BUFFER_SIZE places), getline reads max RECORD_BUFFER_SIZE - 1 letters and adds '\0'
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

// & = reference to the real data, changes here change the original
static void loadFlights(AirportData& data)
{
    data.flightCount = 0;

    ifstream file(FLIGHTS_FILE);

    if (!file.is_open())
    {
        cout << "File " << FLIGHTS_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    // array for one record (line) (RECORD_BUFFER_SIZE places), getline reads max RECORD_BUFFER_SIZE - 1 letters and adds '\0'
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

// & = reference to the real data, changes here change the original
static void loadPassengers(AirportData& data)
{
    data.passengerCount = 0;

    ifstream file(PASSENGERS_FILE);

    if (!file.is_open())
    {
        cout << "File " << PASSENGERS_FILE << " not found. Starting with an empty list" << endl;
        return;
    }

    // array for one record (line) (RECORD_BUFFER_SIZE places), getline reads max RECORD_BUFFER_SIZE - 1 letters and adds '\0'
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

// & = reference to the real data, changes here change the original
// loads all 3 files when the program starts, called once from main.cpp
// main.cpp can only call this function, because loadPlanes, loadFlights and loadPassengers
// are static (hidden inside this file)
void loadAllData(AirportData& data)
{
    // create the data folder if it does not exist yet (if it exists, nothing happens)
    filesystem::create_directory(DATA_FOLDER);

    // load each file into the lists in data
    loadPlanes(data);
    loadFlights(data);
    loadPassengers(data);
}

// & = reference to the real data (no copy), const = read-only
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
        // & = reference to the real plane in the list (no copy), const = read-only
        const Plane& plane = data.planes[i];

        file << plane.registrationNumber << FIELD_SEPARATOR
             << plane.model << FIELD_SEPARATOR
             << plane.seatCount << endl;
    }
}

// & = reference to the real data (no copy), const = read-only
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
        // & = reference to the real flight in the list (no copy), const = read-only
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

// & = reference to the real data (no copy), const = read-only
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
        // & = reference to the real passenger in the list (no copy), const = read-only
        const Passenger& passenger = data.passengers[i];

        file << passenger.id << FIELD_SEPARATOR
             << passenger.name << FIELD_SEPARATOR
             << passenger.surname << FIELD_SEPARATOR
             << passenger.flightId << endl;
    }
}
