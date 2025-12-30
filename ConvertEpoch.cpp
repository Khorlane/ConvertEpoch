// https://www.geeksforgeeks.org/convert-unix-timestamp-to-dd-mm-yyyy-hhmmss-format/
// https://www.epochconverter.com/
// Unix time is in seconds
// Convert to Month/Day/Year Hour:Minutes:Seconds
// Exact format: MM/DD/YYYY HH:MM:SS
// Start of Unix time: 01 Jan 1970, 00:00:00 (The Unix Epoch)

#include <ctime>
#include <iostream>
#include <string>

using namespace std;
string          ConvertUnixTime(long int seconds);
static long int GetUnixTime();
static long int AdjustUnixTimeToLocal(long int utcSeconds);

long int T1;
long int T2;
string   Answer1;
string   Answer2;

// Convert Unix Epoch
int main()
{
  T1 = 1694254210;
  T1 = 0;
  if (T1 == 0)
  {
    T1 = GetUnixTime();
  }
  Answer1 = ConvertUnixTime(T1);
  T2      = AdjustUnixTimeToLocal(T1);
  Answer2 = ConvertUnixTime(T2);
  // Print Unix Time
  cout << "UnixTime UTC:    " << T1 << "\n";
  cout << "UnixTime Local:  " << T2 << "\n";
  // Print time in format DD:MM:YYYY:HH:MM:SS
  cout << "Converted UTC:   " << Answer1 << "\n";
  cout << "Converted Local: " << Answer2 << "\n";
  // Return from main function
  return 0;
}

// Returns the current Unix time (seconds since 01 Jan 1970, 00:00:00 UTC)
static long int GetUnixTime()
{
  return static_cast<long int>(time(nullptr));
}

// Converts a given Unix time (UTC) to local time in seconds since the Unix epoch
static long int AdjustUnixTimeToLocal(long int utcSeconds)
{
  tm       localTm;
  tm       gmTm;
  time_t   utcTime;
  time_t   localEpoch;
  time_t   utcEpoch;
  long int offset;

  utcTime = static_cast<time_t>(utcSeconds);
  if (localtime_s(&localTm, &utcTime) != 0)
  {
    // Fallback: return input if conversion fails
    cout << "Error converting UTC to local time. Returning original value." << endl;
    return utcSeconds;
  }
  // Calculate the offset in seconds between UTC and local time
  if (gmtime_s(&gmTm, &utcTime) != 0)
  {
    cout << "Error converting UTC to gm time. Returning original value." << endl;
    return utcSeconds;
  }
  localEpoch = mktime(&localTm);
  utcEpoch   = mktime(&gmTm);
  offset     = static_cast<long int>(difftime(localEpoch, utcEpoch));
  return utcSeconds + offset;
}

// Function to convert unix time to MM/DD/YYYY HH:MM:SS format
string ConvertUnixTime(long int seconds)
{
  string Answer = "";  
  string Month;
  string Day;
  string Year;
  string Hour;
  string Minute;
  string Second;

  // Number of days in month in normal year
  int daysOfMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  // Variables to store
  long int currYear, daysTillNow, extraTime, extraDays,
           index, date, month, hours, minutes, secondss,
           flag = 0;
  // Calculate total days unix time T
  daysTillNow = seconds / (24 * 60 * 60);
  extraTime   = seconds % (24 * 60 * 60);
  currYear    = 1970;
  // Calculating current year
  while (true) {
    if (currYear % 400 == 0
      || (currYear % 4 == 0 && currYear % 100 != 0)) {
      if (daysTillNow < 366) {
        break;
      }
      daysTillNow -= 366;
    }
    else {
      if (daysTillNow < 365) {
        break;
      }
      daysTillNow -= 365;
    }
    currYear += 1;
  }
  // Updating extradays because it will give days till previous day and we have include current day
  extraDays = daysTillNow + 1;
  if (currYear % 400 == 0 || (currYear % 4 == 0 && currYear % 100 != 0))
    flag = 1;
  // Calculating MONTH and DATE
  month = 0, index = 0;
  if (flag == 1)
  {
    while (true)
    {
      if (index == 1)
      {
        if (extraDays - 29 < 0)
          break;
        month += 1;
        extraDays -= 29;
      }
      else
      {
        if (extraDays - daysOfMonth[index] < 0)
        {
          break;
        }
        month += 1;
        extraDays -= daysOfMonth[index];
      }
      index += 1;
    }
  }
  else
  {
    while (true)
    {
      if (extraDays - daysOfMonth[index] < 0)
      {
        break;
      }
      month += 1;
      extraDays -= daysOfMonth[index];
      index += 1;
    }
  }
  // Current Month
  if (extraDays > 0)
  {
    month += 1;
    date = extraDays;
  }
  else
  {
    if (month == 2 && flag == 1)
    {
      date = 29;
    }
    else
    {
      if (month > 0 && month <= 12)
        date = daysOfMonth[month - 1];
      else
        date = 1;
    }
  }
  // Calculating HH:MM:SS
  hours    =  extraTime / 3600;
  minutes  = (extraTime % 3600) / 60;
  secondss = (extraTime % 3600) % 60;
  // Converting to strings
  Month  = to_string(month);
  Day    = to_string(date);
  Year   = to_string(currYear);
  Hour   = to_string(hours);
  Minute = to_string(minutes);
  Second = to_string(secondss);
  // Adding leading zeros
  if (month    < 10) Month  = '0' + Month;
  if (date     < 10) Day    = '0' + Day;
  if (hours    < 10) Hour   = '0' + Hour;
  if (minutes  < 10) Minute = '0' + Minute;
  if (secondss < 10) Second = '0' + Second;
  // Forming the final string
  Answer  = Month;
  Answer += "/";
  Answer += Day;
  Answer += "/";
  Answer += Year;
  Answer += " ";
  Answer += Hour;
  Answer += ":";
  Answer += Minute;
  Answer += ":";
  Answer += Second;
  // Return the time
  return Answer;
}