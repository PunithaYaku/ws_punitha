String getTime() {
   // do NTP
    int currentHour = timeClient.getHours();
    int currentMinute = timeClient.getMinutes();
    int currentSecond = timeClient.getSeconds();

    time_t epochTime = timeClient.getEpochTime();
    struct tm *ptm = gmtime ((time_t *)&epochTime);

    int monthDay = ptm->tm_mday;
    int currentMonth = ptm->tm_mon + 1;
    int currentYear = ptm->tm_year + 1900;
    String currentMonthS = String(currentMonth);
    String monthDayS = String(monthDay);

    struct tm tm_newtime;
    tm_newtime.tm_year = currentYear - 1900;
    tm_newtime.tm_mon = currentMonth - 1;
    tm_newtime.tm_mday = monthDay;
    tm_newtime.tm_hour = currentHour;
    tm_newtime.tm_min = currentMinute;
    tm_newtime.tm_sec = currentSecond;
    tm_newtime.tm_isdst = 0;

#if defined(ESP8266) || defined(ESP32)
    timeval tv = { mktime(&tm_newtime), 0 };
    settimeofday(&tv, nullptr);
#elif defined(__AVR__)
    set_zone(0);
    set_dst(0);
    set_system_time( mktime(&tm_newtime) );
#endif

    String ampm = "am";
    if (currentHour > 11) {
      ampm = "pm";
    }
    if (currentHour > 12) {
      currentHour = currentHour % 12;
    }
    if (currentHour == 0) {
      currentHour = 12;
    }

    String monthDayString = String(monthDay);
    if (monthDay < 10) {
      monthDayString = "0" + monthDayString;
    }

    String currentMonthString = String(currentMonth);
    if (currentMonth < 10) {
      currentMonthString = "0" + currentMonthString;
    }

    String HourString = String(currentHour);
    if (currentHour < 10) {
      HourString = "0" + String(currentHour);
    }
    String MinuteString = String(currentMinute);
    if (currentMinute < 10) {
      MinuteString = "0" + String(currentMinute);
    }
    String SecondString = String(currentSecond);
    if (currentSecond < 10) {
      SecondString = "0" + String(currentSecond);
    }
    //"yyyy/mm/dd HH:MM:ss TT"
    String currentDate = String(currentYear) + "/" + currentMonthString + "/" + monthDayString + " " + HourString + ":" + MinuteString + ":" + SecondString + " " + ampm ;
    return currentDate;
  
  
}

/*___________________________________________________________END_________________________________________________________________*/
