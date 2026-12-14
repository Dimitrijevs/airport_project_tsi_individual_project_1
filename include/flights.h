#ifndef FLIGHTS_H
#define FLIGHTS_H

struct AirportData;

enum FlightSortCriterion
{
    SORT_CRITERION_PRICE,
    SORT_CRITERION_DESTINATION,
    SORT_CRITERION_DEPARTURE
};

int findFlight(const AirportData& data, int flightId);
int getNextFlightId(const AirportData& data);
int readExistingFlight(const AirportData& data);
int getSeatCountOfFlight(const AirportData& data, int flightIndex);
void printFlightsTable(const AirportData& data, const int indexes[], int indexCount);
void printAllFlights(const AirportData& data);
void addFlight(AirportData& data);
void editFlight(AirportData& data);

int countFlightsOfPlane(const AirportData& data, const char registrationNumber[]);
int countPassengersOfPlane(const AirportData& data, const char registrationNumber[]);
int getMaxPassengersOnFlightOfPlane(const AirportData& data, const char registrationNumber[]);
void deleteFlight(AirportData& data, int index);
void deleteFlightsOfPlane(AirportData& data, const char registrationNumber[]);

void deleteFlightById(AirportData& data);
void deleteFlightsByPlane(AirportData& data);
void deleteFlightsBeforeDate(AirportData& data);

void searchByDestination(AirportData& data);
void searchByPriceRange(AirportData& data);
void searchByDate(AirportData& data);
void deleteShownFlights(AirportData& data, const int indexes[], int indexCount);

void sortFlights(AirportData& data, FlightSortCriterion criterion);
void sortByPrice(AirportData& data);
void sortByDestination(AirportData& data);
void sortByDeparture(AirportData& data);

#endif
