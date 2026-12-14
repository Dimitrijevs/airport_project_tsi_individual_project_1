#ifndef UTILS_H
#define UTILS_H

struct Date;
struct Time;

const int INVALID_CHOICE = -1;
const int NOT_FOUND = -1;
const int DATE_TEXT_SIZE = 11;
const int TIME_TEXT_SIZE = 6;

int readMenuChoice(int maxItem);
int readInt(const char prompt[], int minValue, int maxValue);
double readDouble(const char prompt[], double minValue, double maxValue);
Date readDate(const char prompt[]);
Time readTime(const char prompt[]);
void readText(const char prompt[], char result[], int maxLength);
bool readYesNo(const char prompt[]);
void convertToUpperCase(char text[]);
bool containsTextIgnoreCase(const char text[], const char part[]);
int compareTextIgnoreCase(const char first[], const char second[]);
bool isValidDate(const Date& date);
int compareDates(const Date& first, const Date& second);
int compareDateTime(const Date& firstDate, const Time& firstTime, const Date& secondDate, const Time& secondTime);
void formatDate(const Date& date, char result[]);
void formatTime(const Time& time, char result[]);
void printLine(int length);
void waitForEnter();

#endif
