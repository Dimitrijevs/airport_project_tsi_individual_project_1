#pragma once

#include "dataTypes.h"

int findPlane(const AirportData& data, const char registrationNumber[]);
void printPlanesTable(const AirportData& data);
void addPlane(AirportData& data);
void editPlane(AirportData& data);
void deletePlane(AirportData& data);
