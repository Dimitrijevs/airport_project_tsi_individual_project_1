#ifndef MENU_H
#define MENU_H

struct AirportData;

enum MainMenuItem
{
    MAIN_EXIT = 0,
    MAIN_PLANES = 1,
    MAIN_FLIGHTS = 2,
    MAIN_PASSENGERS = 3,
    MAIN_CALCULATIONS = 4
};

enum DataMenuItem
{
    DATA_RETURN = 0,
    DATA_VIEW = 1,
    DATA_ADD = 2,
    DATA_EDIT = 3,
    DATA_DELETE = 4,
    DATA_SEARCH = 5,
    DATA_SORT = 6
};

enum DeleteFlightsMenuItem
{
    DELETE_RETURN = 0,
    DELETE_BY_ID = 1,
    DELETE_BY_PLANE = 2,
    DELETE_BEFORE_DATE = 3
};

enum SearchFlightsMenuItem
{
    SEARCH_RETURN = 0,
    SEARCH_BY_DESTINATION = 1,
    SEARCH_BY_PRICE_RANGE = 2,
    SEARCH_BY_DATE = 3
};

enum SortFlightsMenuItem
{
    SORT_RETURN = 0,
    SORT_BY_PRICE = 1,
    SORT_BY_DESTINATION = 2,
    SORT_BY_DEPARTURE = 3
};

enum CalculationsMenuItem
{
    CALCULATIONS_RETURN = 0,
    CALCULATIONS_AVERAGE_PRICE = 1,
    CALCULATIONS_FLIGHT_EARNINGS = 2,
    CALCULATIONS_FLIGHT_OCCUPANCY = 3,
    CALCULATIONS_PLANE_STATISTICS = 4
};

void showWrongChoice();
void showMainMenu();
void planesMenu(AirportData& data);
void flightsMenu(AirportData& data);
void passengersMenu(AirportData& data);
void calculationsMenu(AirportData& data);
void deleteFlightsMenu(AirportData& data);
void searchFlightsMenu(AirportData& data);
void sortFlightsMenu(AirportData& data);

#endif
