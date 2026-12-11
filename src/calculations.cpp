#include "calculations.h"
#include "flights.h"
#include "passengers.h"
#include "utils.h"

#include <iomanip>
#include <iostream>

using namespace std;

const int PERCENT_PRECISION = 1;
const double PERCENT = 100.0;

const int REGISTRATION_COLUMN_WIDTH = 14;
const int MODEL_COLUMN_WIDTH = 32;
const int FLIGHTS_COLUMN_WIDTH = 9;
const int PASSENGERS_COLUMN_WIDTH = 12;
const int TABLE_WIDTH = REGISTRATION_COLUMN_WIDTH + MODEL_COLUMN_WIDTH + FLIGHTS_COLUMN_WIDTH + PASSENGERS_COLUMN_WIDTH;

// & = reference to the real data (no copy), const = read-only
void calculateAveragePrice(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > CALCULATIONS > AVERAGE TICKET PRICE";
    cout << endl;

    if (data.flightCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    double priceSum = 0;

    for (int i = 0; i < data.flightCount; i++)
    {
        priceSum += data.flights[i].ticketPrice;
    }

    double averagePrice = priceSum / data.flightCount;

    cout << fixed << setprecision(PRICE_PRECISION);
    cout << "Number of flights: " << data.flightCount << endl;
    cout << "Average ticket price: " << averagePrice << " EUR" << endl;
}

// & = reference to the real data (no copy), const = read-only
void calculateFlightEarnings(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > CALCULATIONS > TOTAL EARNINGS FOR A FLIGHT";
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

    // & = reference to the real flight in the list (no copy), const = read-only
    const Flight& flight = data.flights[index];
    int passengerCount = countPassengersOnFlight(data, flight.id);
    double earnings = flight.ticketPrice * passengerCount;

    cout << fixed << setprecision(PRICE_PRECISION);
    cout << "Flight " << flight.id << " to " << flight.destination << endl;
    cout << "Ticket price: " << flight.ticketPrice << " EUR" << endl;
    cout << "Passengers: " << passengerCount << endl;
    cout << "Total earnings: " << earnings << " EUR" << endl;
}

// & = reference to the real data (no copy), const = read-only
void calculateFlightOccupancy(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > CALCULATIONS > OCCUPANCY OF A FLIGHT";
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

    // & = reference to the real flight in the list (no copy), const = read-only
    const Flight& flight = data.flights[index];
    int passengerCount = countPassengersOnFlight(data, flight.id);
    int seatCount = getSeatCountOfFlight(data, index);

    if (seatCount == 0)
    {
        cout << "The plane of this flight is not found" << endl;
        return;
    }

    double occupancy = passengerCount * PERCENT / seatCount;

    cout << "Flight " << flight.id << " to " << flight.destination
         << " (plane " << flight.planeRegistration << ")" << endl;
    cout << "Passengers: " << passengerCount << " of " << seatCount << " seats" << endl;
    cout << "Occupancy: " << fixed << setprecision(PERCENT_PRECISION) << occupancy << "%" << endl;
}

// & = reference to the real data (no copy), const = read-only
void printPlaneStatistics(const AirportData& data)
{
    // cout << endl works as a \n
    cout << endl;
    cout << "MAIN MENU > CALCULATIONS > FLIGHTS AND PASSENGERS FOR EACH PLANE";
    cout << endl;

    if (data.planeCount == 0)
    {
        cout << "No data" << endl;
        return;
    }

    printLine(TABLE_WIDTH);
    // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
    cout << setw(REGISTRATION_COLUMN_WIDTH) << "Registration"
         << setw(MODEL_COLUMN_WIDTH) << "Model"
         << setw(FLIGHTS_COLUMN_WIDTH) << "Flights"
         << setw(PASSENGERS_COLUMN_WIDTH) << "Passengers" << endl;
    printLine(TABLE_WIDTH);

    for (int i = 0; i < data.planeCount; i++)
    {
        // & = reference to the real plane in the list (no copy), const = read-only
        const Plane& plane = data.planes[i];

        // setw(n) = next item takes n characters in width, filled with spaces (only for the next item)
        cout << setw(REGISTRATION_COLUMN_WIDTH) << plane.registrationNumber
             << setw(MODEL_COLUMN_WIDTH) << plane.model
             << setw(FLIGHTS_COLUMN_WIDTH) << countFlightsOfPlane(data, plane.registrationNumber)
             << setw(PASSENGERS_COLUMN_WIDTH) << countPassengersOfPlane(data, plane.registrationNumber) << endl;
    }

    printLine(TABLE_WIDTH);
    cout << "Total: " << data.flightCount << " flights, " << data.passengerCount << " passengers" << endl;
}
