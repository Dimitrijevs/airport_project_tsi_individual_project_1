#ifndef FILEMANAGER_H
#define FILEMANAGER_H

struct AirportData;

void loadAllData(AirportData& data);
void savePlanes(const AirportData& data);
void saveFlights(const AirportData& data);
void savePassengers(const AirportData& data);

#endif
