#include "utils.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>

using namespace std;

const int INPUT_BUFFER_SIZE = 256;
const char ASK_USER_FOR_CHOICE[] = "Your choice: ";
const char ASK_USER_TO_ENTER[] = "Press Enter to continue...";

const int MIN_YEAR = 2000;
const int MAX_YEAR = 2100;
const int MONTHS_IN_YEAR = 12;
const int MAX_HOURS = 23;
const int MAX_MINUTES = 59;
const int FEBRUARY = 2;
const int LEAP_YEAR_STEP = 4;
const int CENTURY_YEARS = 100;
const int LEAP_CENTURY_STEP = 400;
const int DATE_PART_COUNT = 3;
const int TIME_PART_COUNT = 2;
const int FEBRUARY_LEAP_DAYS = 29;
const int DAYS_IN_MONTH[MONTHS_IN_YEAR] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

static void skipRestOfLine()
{
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static bool isBlank(const char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (!isspace(static_cast<unsigned char>(text[i])))
        {
            return false;
        }
    }

    return true;
}

// reads the whole line, also an empty one (when the user only presses Enter)
// cin >> would skip empty lines and wait, so the user would get no message
static void readLine(char buffer[])
{
    cin.getline(buffer, INPUT_BUFFER_SIZE);

    if (cin.fail())
    {
        cin.clear();
        skipRestOfLine();
        buffer[0] = '\0';
    }
}

// & = reference to the real value, changes here change the original
// turns the text into a whole number, for example "220" -> 220
// returns false if the text is empty, has letters or extra symbols (for example "", "abc", "22x")
static bool parseLong(const char text[], long& value)
{
    // strtol = string to long, 10 = normal numbers (digits 0-9)
    // strtol stops at the first non-digit and puts in end the place where it stopped
    char* end;
    value = strtol(text, &end, 10);

    // end == text = no digits were read, *end != '\0' = there is extra text after the number
    return end != text && *end == '\0';
}

int readMenuChoice(int maxItem)
{
    cout << ASK_USER_FOR_CHOICE;

    char buffer[INPUT_BUFFER_SIZE];
    readLine(buffer);

    long choice;

    if (!parseLong(buffer, choice) || choice < 0 || choice > maxItem)
    {
        return INVALID_CHOICE;
    }

    return static_cast<int>(choice);
}

int readInt(const char prompt[], int minValue, int maxValue)
{
    while (true)
    {
        cout << prompt;

        char buffer[INPUT_BUFFER_SIZE];
        readLine(buffer);

        long value;

        if (!parseLong(buffer, value))
        {
            cout << "Please enter a number" << endl;
        }
        else if (value < minValue || value > maxValue)
        {
            cout << "Please enter a number from " << minValue << " to " << maxValue << endl;
        }
        else
        {
            return static_cast<int>(value);
        }
    }
}

void readText(const char prompt[], char result[], int maxLength)
{
    while (true)
    {
        cout << prompt;

        char buffer[INPUT_BUFFER_SIZE];
        cin.getline(buffer, INPUT_BUFFER_SIZE);

        bool isTooLong = cin.fail();

        if (isTooLong)
        {
            cin.clear();
            skipRestOfLine();
        }

        if (isTooLong || static_cast<int>(strlen(buffer)) > maxLength)
        {
            cout << "The text is too long. Maximum length is " << maxLength << " characters" << endl;
        }
        else if (isBlank(buffer))
        {
            cout << "The value cannot be empty" << endl;
        }
        else if (strchr(buffer, FIELD_SEPARATOR) != nullptr)
        {
            cout << "The symbol '" << FIELD_SEPARATOR << "' is not allowed" << endl;
        }
        else
        {
            strcpy(result, buffer);
            return;
        }
    }
}

double readDouble(const char prompt[], double minValue, double maxValue)
{
    while (true)
    {
        cout << prompt;

        char buffer[INPUT_BUFFER_SIZE];
        readLine(buffer);

        // strtod = string to double, for example "120.50" -> 120.5
        // strtod stops at the first letter that is not part of a number and puts in end the place where it stopped
        char* end;
        double value = strtod(buffer, &end);

        // end == buffer = no number was read, *end != '\0' = there is extra text after the number
        bool isNumber = end != buffer && *end == '\0';

        if (!isNumber)
        {
            cout << "Please enter a number, for example, 120.50" << endl;
        }
        else if (value < minValue || value > maxValue)
        {
            cout << "Please enter a number from " << minValue << " to " << maxValue << endl;
        }
        else
        {
            return value;
        }
    }
}

Date readDate(const char prompt[])
{
    while (true)
    {
        cout << prompt;

        char buffer[INPUT_BUFFER_SIZE];
        readLine(buffer);

        Date date;
        char extraSymbol;
        int readCount = sscanf(buffer, "%d.%d.%d%c", &date.day, &date.month, &date.year, &extraSymbol);

        if (readCount == DATE_PART_COUNT && isValidDate(date))
        {
            return date;
        }

        cout << "Please enter a correct date in format dd.mm.yyyy (years " << MIN_YEAR << "-" << MAX_YEAR << ")" << endl;
    }
}

Time readTime(const char prompt[])
{
    while (true)
    {
        cout << prompt;

        char buffer[INPUT_BUFFER_SIZE];
        readLine(buffer);

        Time time;
        char extraSymbol;
        int readCount = sscanf(buffer, "%d:%d%c", &time.hours, &time.minutes, &extraSymbol);

        bool isCorrect = readCount == TIME_PART_COUNT
            && time.hours >= 0 && time.hours <= MAX_HOURS
            && time.minutes >= 0 && time.minutes <= MAX_MINUTES;

        if (isCorrect)
        {
            return time;
        }

        cout << "Please enter a correct time in format hh:mm (hours 0-23, minutes 0-59)" << endl;
    }
}

bool readYesNo(const char prompt[])
{
    while (true)
    {
        cout << prompt << " (y/n): ";

        char buffer[INPUT_BUFFER_SIZE];
        cin.getline(buffer, INPUT_BUFFER_SIZE);

        if (cin.fail())
        {
            cin.clear();
            skipRestOfLine();
        }

        char answer = static_cast<char>(tolower(static_cast<unsigned char>(buffer[0])));

        if (strlen(buffer) == 1 && answer == 'y')
        {
            return true;
        }

        if (strlen(buffer) == 1 && answer == 'n')
        {
            return false;
        }

        cout << "Please enter 'y' or 'n'" << endl;
    }
}

void convertToUpperCase(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        text[i] = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
    }
}

static char toLowerCase(char symbol)
{
    return static_cast<char>(tolower(static_cast<unsigned char>(symbol)));
}

bool containsTextIgnoreCase(const char text[], const char part[])
{
    for (int start = 0; text[start] != '\0'; start++)
    {
        int i = 0;

        while (part[i] != '\0' && text[start + i] != '\0'
            && toLowerCase(text[start + i]) == toLowerCase(part[i]))
        {
            i++;
        }

        if (part[i] == '\0')
        {
            return true;
        }
    }

    return false;
}

int compareTextIgnoreCase(const char first[], const char second[])
{
    int i = 0;

    while (first[i] != '\0' && toLowerCase(first[i]) == toLowerCase(second[i]))
    {
        i++;
    }

    return toLowerCase(first[i]) - toLowerCase(second[i]);
}

static bool isLeapYear(int year)
{
    return (year % LEAP_YEAR_STEP == 0 && year % CENTURY_YEARS != 0) || year % LEAP_CENTURY_STEP == 0;
}

// & = reference to the real date (no copy), const = read-only
bool isValidDate(const Date& date)
{
    if (date.year < MIN_YEAR || date.year > MAX_YEAR)
    {
        return false;
    }

    if (date.month < 1 || date.month > MONTHS_IN_YEAR)
    {
        return false;
    }

    int daysInMonth = DAYS_IN_MONTH[date.month - 1];

    if (date.month == FEBRUARY && isLeapYear(date.year))
    {
        daysInMonth = FEBRUARY_LEAP_DAYS;
    }

    return date.day >= 1 && date.day <= daysInMonth;
}

// & = reference to the real first and second (no copy), const = read-only
int compareDates(const Date& first, const Date& second)
{
    if (first.year != second.year)
    {
        return first.year - second.year;
    }

    if (first.month != second.month)
    {
        return first.month - second.month;
    }

    return first.day - second.day;
}

// & = reference to the real firstDate, firstTime, secondDate and secondTime (no copy), const = read-only
int compareDateTime(const Date& firstDate, const Time& firstTime, const Date& secondDate, const Time& secondTime)
{
    int dateDifference = compareDates(firstDate, secondDate);

    if (dateDifference != 0)
    {
        return dateDifference;
    }

    if (firstTime.hours != secondTime.hours)
    {
        return firstTime.hours - secondTime.hours;
    }

    return firstTime.minutes - secondTime.minutes;
}

// & = reference to the real date (no copy), const = read-only
void formatDate(const Date& date, char result[])
{
    snprintf(result, DATE_TEXT_SIZE, "%02d.%02d.%04d", date.day, date.month, date.year);
}

// & = reference to the real time (no copy), const = read-only
void formatTime(const Time& time, char result[])
{
    snprintf(result, TIME_TEXT_SIZE, "%02d:%02d", time.hours, time.minutes);
}

void printLine(int length)
{
    for (int i = 0; i < length; i++)
    {
        cout << '-';
    }
    cout << endl;
}

void waitForEnter()
{
    // cout << endl works as a \n
    cout << endl;
    cout << ASK_USER_TO_ENTER;
    skipRestOfLine();
}
