#ifndef PLANES_H
#define PLANES_H

struct AirportData;

int findPlane(const AirportData& data, const char registrationNumber[]);
void printPlanesTable(const AirportData& data);
void addPlane(AirportData& data);
void editPlane(AirportData& data);
void deletePlane(AirportData& data);

#endif
