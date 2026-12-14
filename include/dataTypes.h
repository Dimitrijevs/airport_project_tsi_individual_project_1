#ifndef DATATYPES_H
#define DATATYPES_H

const int MAX_REGISTRATION_LENGTH = 10;
const int MAX_MODEL_LENGTH = 30;
const int MAX_DESTINATION_LENGTH = 30;
const int MAX_NAME_LENGTH = 30;

const int MAX_PLANES = 100;
const int MAX_FLIGHTS = 500;
const int MAX_PASSENGERS = 5000;

const int FIRST_ID = 1;
const int MAX_ID = 999999;

const int PRICE_PRECISION = 2;
const char FIELD_SEPARATOR = ';';
const int DECIMAL_BASE = 10;

struct Date
{
    int day;
    int month;
    int year;
};

struct Time
{
    int hours;
    int minutes;
};

struct Plane
{
    char registrationNumber[MAX_REGISTRATION_LENGTH + 1];
    char model[MAX_MODEL_LENGTH + 1];
    int seatCount;
};

struct Flight
{
    int id;
    char destination[MAX_DESTINATION_LENGTH + 1];
    Date departureDate;
    Time departureTime;
    char planeRegistration[MAX_REGISTRATION_LENGTH + 1];
    double ticketPrice;
};

struct Passenger
{
    int id;
    char name[MAX_NAME_LENGTH + 1];
    char surname[MAX_NAME_LENGTH + 1];
    int flightId;
};

struct AirportData
{
    Plane planes[MAX_PLANES];
    int planeCount;

    Flight flights[MAX_FLIGHTS];
    int flightCount;

    Passenger passengers[MAX_PASSENGERS];
    int passengerCount;
};

#endif
