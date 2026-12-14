#ifndef CALCULATIONS_H
#define CALCULATIONS_H

struct AirportData;

void calculateAveragePrice(const AirportData& data);
void calculateFlightEarnings(const AirportData& data);
void calculateFlightOccupancy(const AirportData& data);
void printPlaneStatistics(const AirportData& data);

#endif
