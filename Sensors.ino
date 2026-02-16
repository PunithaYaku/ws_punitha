

void getWeatherData() {
  unsigned long current = millis();


  if (!apStarted && current - previousMilliCo2 >= intervalC02) {
    previousMilliCo2 = current;

    if (wiFiMode) {
      String currentDate = getCurrentDate();
      currentDateWeather = currentDate;
      lastResetDate = prefs.getString("lastReset", "");
      if (currentDate != lastResetDate) {
        prefs.putString("lastReset", currentDateWeather);
        Serial.print("Date changed to: ");
        Serial.println(currentDate);
        Serial.println("Sending rain reset...");
        byte sensorZero[] = {0x0A, 0x06, 0x60, 0x02, 0x00, 0x5A, 0xB7, 0x4A}; // Read 10 registers
        Serial2.write(sensorZero, sizeof(sensorZero));
        Serial2.flush();
        delay(500);
        byte response1[10];
        int len = Serial2.readBytes(response1, 10);
        Serial.println(len, HEX);
        byte readRain[] = {0x0A, 0x03, 0x02, 0x01, 0x00, 0x01, 0xD5, 0x09};
        Serial2.write(readRain, sizeof(readRain));
        Serial2.flush();
        delay(500);
        byte response2[10];
        int len2 = Serial2.readBytes(response2, 10);
        Serial.println(len2, HEX);
        Serial.println("Rain reset command sent");
        Serial.println("---");
      }
    }


    readAllSensors();

    // Output results (adjust rain parsing if needed, e.g., float rain_mm = rain_raw / 10.0;)
    Serial.print(" Wind Speed: ");
    Serial.print(wind_speed, 2);
    Serial.println(" m/s");

    Serial.print(" Wind Direction: ");
    Serial.print(wind_dir, 1);
    Serial.println(" °");

    Serial.print(" Rain Value: ");
    Serial.print(rainValue);
    Serial.println("");

    Serial.print(" Current Date: ");
    Serial.println(currentDateWeather);

    Serial.print(" Last Date: ");
    Serial.println(lastResetDate);

    Serial.println("---");
  }
  //  delay(1000);
}

float runningRainRateSum = 0.0;
unsigned long minuteStartTime = 0;
unsigned long lastSampleTime = 0;
float lastRainfallForInstant = 0.0;

// Function to calculate rain rate based on rainfall over a time period
float calculateRainRate(float currentRainfall) {
  unsigned long currentTime = millis() / 1000; // Current time in seconds
  float rainRate = runningRainRateSum;  // Default to current running sum

  // Check if a new minute has started (reset if >=60 seconds from minute start)
  if (currentTime - minuteStartTime >= rainPeriodSeconds) {
    // Reset for new minute
    runningRainRateSum = 0.0;
    minuteStartTime = currentTime;
    lastSampleTime = currentTime;
    lastRainfallForInstant = currentRainfall;
    rainRate = 0.0;  // Start with 0 for the new minute

    if (mqttdebug || debugall) {
      Serial.println("New minute started: Rain rate sum reset to 0 mm/h");
    }
  } else {
    // Calculate time elapsed since last sample
    unsigned long dt = currentTime - lastSampleTime;

    if (dt > 0) {
      // Calculate rainfall delta since last sample
      float rainfallDelta = currentRainfall - lastRainfallForInstant;
      if (rainfallDelta < 0) {
        rainfallDelta = currentRainfall;  // Handle reset or overflow
      }

      // Calculate instant rain rate for this interval: (mm / seconds) * 3600 to mm/h
      float instantRate = (rainfallDelta / dt) * 3600.0;

      // Add to running sum
      runningRainRateSum += instantRate;
      rainRate = runningRainRateSum;

      // Update for next sample
      lastRainfallForInstant = currentRainfall;
      lastSampleTime = currentTime;

      if (mqttdebug || debugall) {
        Serial.print("Instant rate added: ");
        Serial.print(instantRate);
        Serial.print(" mm/h (");
        Serial.print(rainfallDelta);
        Serial.print(" mm over ");
        Serial.print(dt);
        Serial.println(" seconds)");
        Serial.print("Running rain rate sum: ");
        Serial.print(rainRate);
        Serial.print(" mm/h (");
        Serial.print(currentTime - minuteStartTime);
        Serial.println(" seconds into current minute)");
      }
    } else {
      // No time elapsed (first call or simultaneous); keep current sum
      if (mqttdebug || debugall) {
        Serial.print("Rain rate sum: ");
        Serial.print(rainRate);
        Serial.println(" mm/h (no new sample)");
      }
    }
  }
  return rainRate;
}



/*___________________________________________________________END_________________________________________________________________*/
