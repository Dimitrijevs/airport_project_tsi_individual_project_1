#include "flights.h"
#include "fileManager.h"
#include "passengers.h"
#include "planes.h"
#include "utils.h"

#include <cstring>
#include <iomanip>
#include <iostream>

using namespace std;

const double MIN_TICKET_PRICE = 0.01;
const double MAX_TICKET_PRICE = 1000.0;

const int ID_COLUMN_WIDTH = 6;
const int DESTINATION_COLUMN_WIDTH = 32;
const int DATE_COLUMN_WIDTH = 12;
const int TIME_COLUMN_WIDTH = 7;
const int PLANE_COLUMN_WIDTH = 12;
const int PRICE_COLUMN_WIDTH = 11;
const int TABLE_WIDTH = ID_COLUMN_WIDTH + DESTINATION_COLUMN_WIDTH + DATE_COLUMN_WIDTH + TIME_COLUMN_WIDTH
    + PLANE_COLUMN_WIDTH + PRICE_COLUMN_WIDTH;

const char ASK_USER_FOR_FLIGHT_ID[] = "Enter flight ID: ";
const char ASK_USER_FOR_DESTINATION[] = "Enter destination (for example, London): ";
const char ASK_USER_FOR_DATE[] = "Enter departure date (dd.mm.yyyy): ";
const char ASK_USER_FOR_TIME[] = "Enter departure time (hh:mm): ";
const char ASK_USER_FOR_PLANE[] = "Enter registration number of the plane: ";
const char ASK_USER_FOR_PRICE[] = "Enter ticket price in euros (for example, 120.50): ";
const char ASK_USER_FOR_BEFORE_DATE[] = "Delete all flights that depart before date (dd.mm.yyyy): ";
const char ASK_USER_FOR_SEARCH_DESTINATION[] = "Enter destination or part of it: ";
const char ASK_USER_FOR_MIN_PRICE[] = "Enter minimum ticket price: ";
const char ASK_USER_FOR_MAX_PRICE[] = "Enter maximum ticket price: ";
const char ASK_USER_FOR_SEARCH_DATE[] = "Enter departure date (dd.mm.yyyy): ";

// & = reference to the real data (no copy), const = read-only
int findFlight(const AirportData& data, int flightId)
{
    for (int i = 0; i < data.flightCount; i++)
    {
        if (data.flights[i].id == flightId)
        {
            return i;
        }
    }

    return NOT_FOUND;
}

// & = reference to the real data (no copy), const = read-only
// gives the ID for a new flight: the biggest ID in use + 1, so it is always free
// not flightCount + 1, because after deleting that ID could already be taken
int getNextFlightId(const AirportData& data)
{
    int maxId = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        if (data.flights[i].id > maxId)
        {
            maxId = data.flights[i].id;
        }
    }

    return maxId + 1;
}

// & = reference to the real flight (no copy), const = read-only
static void printFlightRow(const Flight& flight)
{
    char dateText[DATE_TEXT_SIZE];
    char timeText[TIME_TEXT_SIZE];
    formatDate(flight.departureDate, dateText);
    formatTime(flight.departureTime, timeText);

    // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
    cout << setw(ID_COLUMN_WIDTH) << flight.id
         << setw(DESTINATION_COLUMN_WIDTH) << flight.destination
         << setw(DATE_COLUMN_WIDTH) << dateText
         << setw(TIME_COLUMN_WIDTH) << timeText
         << setw(PLANE_COLUMN_WIDTH) << flight.planeRegistration
         << setw(PRICE_COLUMN_WIDTH) << fixed << setprecision(PRICE_PRECISION) << flight.ticketPrice
         << endl;
}

// & = reference to the real data (no copy), const = read-only
void printFlightsTable(const AirportData& data, const int indexes[], int indexCount)
{
    if (indexCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    printLine(TABLE_WIDTH);
    // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
    cout << setw(ID_COLUMN_WIDTH) << "ID"
         << setw(DESTINATION_COLUMN_WIDTH) << "Destination"
         << setw(DATE_COLUMN_WIDTH) << "Date"
         << setw(TIME_COLUMN_WIDTH) << "Time"
         << setw(PLANE_COLUMN_WIDTH) << "Plane"
         << setw(PRICE_COLUMN_WIDTH) << "Price, EUR" << endl;
    printLine(TABLE_WIDTH);

    for (int i = 0; i < indexCount; i++)
    {
        printFlightRow(data.flights[indexes[i]]);
    }

    printLine(TABLE_WIDTH);
    cout << "Total flights: " << indexCount << endl;
}

// & = reference to the real data (no copy), const = read-only
void printAllFlights(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > VIEW ALL FLIGHTS";
    cout << endl;

    int indexes[MAX_FLIGHTS];

    for (int i = 0; i < data.flightCount; i++)
    {
        indexes[i] = i;
    }

    printFlightsTable(data, indexes, data.flightCount);
}

// & = reference to the real data (no copy), const = read-only
static bool readExistingPlaneRegistration(const AirportData& data, char registrationNumber[])
{
    readText(ASK_USER_FOR_PLANE, registrationNumber, MAX_REGISTRATION_LENGTH);
    convertToUpperCase(registrationNumber);

    if (findPlane(data, registrationNumber) == NOT_FOUND)
    {
        cout << "Plane not found" << endl;
        return false;
    }

    return true;
}

// & = reference to the real flight, changes here change the original
static void readFlightDetails(Flight& flight)
{
    readText(ASK_USER_FOR_DESTINATION, flight.destination, MAX_DESTINATION_LENGTH);
    flight.departureDate = readDate(ASK_USER_FOR_DATE);
    flight.departureTime = readTime(ASK_USER_FOR_TIME);
    flight.ticketPrice = readDouble(ASK_USER_FOR_PRICE, MIN_TICKET_PRICE, MAX_TICKET_PRICE);
}

// & = reference to the real data, changes here change the original
void addFlight(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > ADD FLIGHT";
    cout << endl;

    if (data.flightCount >= MAX_FLIGHTS)
    {
        cout << "Cannot add more records. Maximum is " << MAX_FLIGHTS << " flights" << endl;
        return;
    }

    if (data.planeCount == 0)
    {
        cout << "There are no planes. Add a plane first" << endl;
        return;
    }

    Flight flight;

    if (!readExistingPlaneRegistration(data, flight.planeRegistration))
    {
        cout << "The flight is not added" << endl;
        return;
    }

    readFlightDetails(flight);
    flight.id = getNextFlightId(data);

    data.flights[data.flightCount] = flight;
    data.flightCount++;
    saveFlights(data);

    cout << "Flight added successfully. Flight ID: " << flight.id << endl;
}

// & = reference to the real data (no copy), const = read-only
int readExistingFlight(const AirportData& data)
{
    int flightId = readInt(ASK_USER_FOR_FLIGHT_ID, FIRST_ID, MAX_ID);
    int index = findFlight(data, flightId);

    if (index == NOT_FOUND)
    {
        cout << "Flight not found" << endl;
    }

    return index;
}

// & = reference to the real data, changes here change the original
void editFlight(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > EDIT FLIGHT";
    cout << endl;

    if (data.flightCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    int index = readExistingFlight(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    int indexes[] = {index};
    printFlightsTable(data, indexes, 1);

    Flight changedFlight = data.flights[index];

    if (!readExistingPlaneRegistration(data, changedFlight.planeRegistration))
    {
        cout << "The flight is not changed" << endl;
        return;
    }

    readFlightDetails(changedFlight);

    data.flights[index] = changedFlight;
    saveFlights(data);

    cout << "Flight " << changedFlight.id << " edited successfully" << endl;
}

// & = reference to the real data (no copy), const = read-only
int countFlightsOfPlane(const AirportData& data, const char registrationNumber[])
{
    int flightCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        // strcmp = compares two strings letter by letter, 0 means they are the same (== would not work for char arrays)
        if (strcmp(data.flights[i].planeRegistration, registrationNumber) == 0)
        {
            flightCount++;
        }
    }

    return flightCount;
}

// & = reference to the real data (no copy), const = read-only
int countPassengersOfPlane(const AirportData& data, const char registrationNumber[])
{
    int passengerCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        // strcmp = compares two strings letter by letter, 0 means they are the same (== would not work for char arrays)
        if (strcmp(data.flights[i].planeRegistration, registrationNumber) == 0)
        {
            passengerCount += countPassengersOnFlight(data, data.flights[i].id);
        }
    }

    return passengerCount;
}

// & = reference to the real data (no copy), const = read-only
int getSeatCountOfFlight(const AirportData& data, int flightIndex)
{
    int planeIndex = findPlane(data, data.flights[flightIndex].planeRegistration);

    if (planeIndex == NOT_FOUND)
    {
        return 0;
    }

    return data.planes[planeIndex].seatCount;
}

// & = reference to the real data, changes here change the original
void deleteFlight(AirportData& data, int index)
{
    deletePassengersOfFlight(data, data.flights[index].id);

    for (int i = index; i < data.flightCount - 1; i++)
    {
        data.flights[i] = data.flights[i + 1];
    }

    data.flightCount--;
}

// & = reference to the real data, changes here change the original
void deleteFlightsOfPlane(AirportData& data, const char registrationNumber[])
{
    for (int i = data.flightCount - 1; i >= 0; i--)
    {
        // strcmp = compares two strings letter by letter, 0 means they are the same (== would not work for char arrays)
        if (strcmp(data.flights[i].planeRegistration, registrationNumber) == 0)
        {
            deleteFlight(data, i);
        }
    }
}

static bool confirmDeleting(int flightCount, int passengerCount)
{
    cout << "Flights to delete: " << flightCount << ". Passengers on these flights: " << passengerCount << endl;

    return readYesNo("Delete them?");
}

// & = reference to the real data, changes here change the original
void deleteFlightById(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > DELETE FLIGHTS > BY FLIGHT ID";
    cout << endl;

    if (data.flightCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    int index = readExistingFlight(data);

    if (index == NOT_FOUND)
    {
        return;
    }

    int flightId = data.flights[index].id;
    int passengerCount = countPassengersOnFlight(data, flightId);

    if (passengerCount > 0 && !confirmDeleting(1, passengerCount))
    {
        cout << "Nothing is deleted" << endl;
        return;
    }

    deleteFlight(data, index);
    saveFlights(data);
    savePassengers(data);

    cout << "Flight " << flightId << " deleted successfully" << endl;
}

// & = reference to the real data, changes here change the original
void deleteFlightsByPlane(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > DELETE FLIGHTS > BY PLANE";
    cout << endl;

    char registrationNumber[MAX_REGISTRATION_LENGTH + 1];

    if (!readExistingPlaneRegistration(data, registrationNumber))
    {
        return;
    }

    int flightCount = countFlightsOfPlane(data, registrationNumber);

    if (flightCount == 0)
    {
        cout << "No flights found" << endl;
        return;
    }

    int passengerCount = countPassengersOfPlane(data, registrationNumber);

    if (!confirmDeleting(flightCount, passengerCount))
    {
        cout << "Nothing is deleted" << endl;
        return;
    }

    deleteFlightsOfPlane(data, registrationNumber);
    saveFlights(data);
    savePassengers(data);

    cout << "Flights deleted successfully: " << flightCount << endl;
}

// & = reference to the real data, changes here change the original
void deleteFlightsBeforeDate(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > DELETE FLIGHTS > BY DEPARTURE DATE";
    cout << endl;

    Date date = readDate(ASK_USER_FOR_BEFORE_DATE);

    int flightCount = 0;
    int passengerCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        if (compareDates(data.flights[i].departureDate, date) < 0)
        {
            flightCount++;
            passengerCount += countPassengersOnFlight(data, data.flights[i].id);
        }
    }

    if (flightCount == 0)
    {
        cout << "No flights found" << endl;
        return;
    }

    if (!confirmDeleting(flightCount, passengerCount))
    {
        cout << "Nothing is deleted" << endl;
        return;
    }

    for (int i = data.flightCount - 1; i >= 0; i--)
    {
        if (compareDates(data.flights[i].departureDate, date) < 0)
        {
            deleteFlight(data, i);
        }
    }

    saveFlights(data);
    savePassengers(data);

    cout << "Flights deleted successfully: " << flightCount << endl;
}

// & = reference to the real data, changes here change the original
static void offerDeletingShownFlights(AirportData& data, const int indexes[], int indexCount)
{
    if (indexCount == 0)
    {
        cout << "No flights found" << endl;
        return;
    }

    int passengerCount = 0;

    for (int i = 0; i < indexCount; i++)
    {
        passengerCount += countPassengersOnFlight(data, data.flights[indexes[i]].id);
    }

    // cout << endl works as a \n
    cout << endl;
    cout << "Passengers on the shown flights: " << passengerCount;
    cout << endl;

    if (!readYesNo("Delete the shown flights?"))
    {
        cout << "Nothing is deleted" << endl;
        return;
    }

    deleteShownFlights(data, indexes, indexCount);
    cout << "Flights deleted successfully: " << indexCount << endl;
}

// & = reference to the real data, changes here change the original
void searchByDestination(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > SEARCH FLIGHTS > BY DESTINATION";
    cout << endl;

    char destination[MAX_DESTINATION_LENGTH + 1];
    readText(ASK_USER_FOR_SEARCH_DESTINATION, destination, MAX_DESTINATION_LENGTH);

    int indexes[MAX_FLIGHTS];
    int indexCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        if (containsTextIgnoreCase(data.flights[i].destination, destination))
        {
            indexes[indexCount] = i;
            indexCount++;
        }
    }

    if (indexCount > 0)
    {
        printFlightsTable(data, indexes, indexCount);
    }

    offerDeletingShownFlights(data, indexes, indexCount);
}

// & = reference to the real data, changes here change the original
void searchByPriceRange(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > SEARCH FLIGHTS > BY TICKET PRICE RANGE";
    cout << endl;

    double minPrice = readDouble(ASK_USER_FOR_MIN_PRICE, 0, MAX_TICKET_PRICE);
    double maxPrice = readDouble(ASK_USER_FOR_MAX_PRICE, minPrice, MAX_TICKET_PRICE);

    int indexes[MAX_FLIGHTS];
    int indexCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        double price = data.flights[i].ticketPrice;

        if (price >= minPrice && price <= maxPrice)
        {
            indexes[indexCount] = i;
            indexCount++;
        }
    }

    if (indexCount > 0)
    {
        printFlightsTable(data, indexes, indexCount);
    }

    offerDeletingShownFlights(data, indexes, indexCount);
}

// & = reference to the real data, changes here change the original
void searchByDate(AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > FLIGHTS > SEARCH FLIGHTS > BY DEPARTURE DATE";
    cout << endl;

    Date date = readDate(ASK_USER_FOR_SEARCH_DATE);

    int indexes[MAX_FLIGHTS];
    int indexCount = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        if (compareDates(data.flights[i].departureDate, date) == 0)
        {
            indexes[indexCount] = i;
            indexCount++;
        }
    }

    if (indexCount > 0)
    {
        printFlightsTable(data, indexes, indexCount);
    }

    offerDeletingShownFlights(data, indexes, indexCount);
}

// & = reference to the real data, changes here change the original
void deleteShownFlights(AirportData& data, const int indexes[], int indexCount)
{
    for (int i = indexCount - 1; i >= 0; i--)
    {
        deleteFlight(data, indexes[i]);
    }

    saveFlights(data);
    savePassengers(data);
}

// & = reference to the real first and second (no copy), const = read-only
static bool isInWrongOrder(const Flight& first, const Flight& second, FlightSortCriterion criterion)
{
    if (criterion == SORT_CRITERION_PRICE)
    {
        return first.ticketPrice > second.ticketPrice;
    }
    else if (criterion == SORT_CRITERION_DESTINATION)
    {
        return compareTextIgnoreCase(first.destination, second.destination) > 0;
    }
    else
    {
        return compareDateTime(first.departureDate, first.departureTime,
                               second.departureDate, second.departureTime) > 0;
    }
}

// bubble sort
// & = reference to the real data, changes here change the original
void sortFlights(AirportData& data, FlightSortCriterion criterion)
{
    for (int pass = 0; pass < data.flightCount - 1; pass++)
    {
        bool isSwapped = false;

        for (int i = 0; i < data.flightCount - 1 - pass; i++)
        {
            if (isInWrongOrder(data.flights[i], data.flights[i + 1], criterion))
            {
                Flight temporary = data.flights[i];
                data.flights[i] = data.flights[i + 1];
                data.flights[i + 1] = temporary;
                isSwapped = true;
            }
        }

        if (!isSwapped)
        {
            break;
        }
    }

    saveFlights(data);
}

// & = reference to the real data (no copy), const = read-only
static void showSortedFlights(const AirportData& data, const char title[])
{
    // cout << endl works as a \n
    cout << endl;
    cout << title;
    cout << endl;

    int indexes[MAX_FLIGHTS];

    for (int i = 0; i < data.flightCount; i++)
    {
        indexes[i] = i;
    }

    printFlightsTable(data, indexes, data.flightCount);
}

// & = reference to the real data, changes here change the original
void sortByPrice(AirportData& data)
{
    sortFlights(data, SORT_CRITERION_PRICE);
    showSortedFlights(data, "MAIN MENU > FLIGHTS > SORT FLIGHTS > BY TICKET PRICE");
}

// & = reference to the real data, changes here change the original
void sortByDestination(AirportData& data)
{
    sortFlights(data, SORT_CRITERION_DESTINATION);
    showSortedFlights(data, "MAIN MENU > FLIGHTS > SORT FLIGHTS > BY DESTINATION");
}

// & = reference to the real data, changes here change the original
void sortByDeparture(AirportData& data)
{
    sortFlights(data, SORT_CRITERION_DEPARTURE);
    showSortedFlights(data, "MAIN MENU > FLIGHTS > SORT FLIGHTS > BY DEPARTURE DATE AND TIME");
}
