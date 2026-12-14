#ifndef PASSENGERS_H
#define PASSENGERS_H

struct AirportData;

int findPassenger(const AirportData& data, int passengerId);
int getNextPassengerId(const AirportData& data);
int countPassengersOnFlight(const AirportData& data, int flightId);
void printPassengersTable(const AirportData& data);
void addPassenger(AirportData& data);
void editPassenger(AirportData& data);
void deletePassenger(AirportData& data);
void deletePassengersOfFlight(AirportData& data, int flightId);

#endif
