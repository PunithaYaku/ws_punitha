void interuptConfig() {

  Timer0_Cfg = timerBegin(0, 80, true);
  timerAttachInterrupt(Timer0_Cfg, &Timer0_ISR, true);
  timerAlarmWrite(Timer0_Cfg, 1000000, true);
  timerAlarmEnable(Timer0_Cfg);

}

//String lastResetDate = ""; // Store the date of the last reset
//unsigned long lastCheckMillis = 0; // Store the time of the last time check
//const unsigned long checkInterval = 300000UL; // 5 minutes in milliseconds
//
//// Function to check time every 5 minutes and set reset flag for rain gauge
//void checkRainGaugeResetTime() {
//  // Check if 5 minutes have passed since the last check
//  unsigned long currentMillis = millis();
//  if (currentMillis - lastCheckMillis < checkInterval) {
//    return; // Not enough time has passed, skip check
//  }
//
//  // Update last check time
//  lastCheckMillis = currentMillis;
//
//  // Get current time (e.g., "2025-08-07 00:05:00")
//  String currentTime = getTime();
//  if (currentTime == "") {
//    resetRainGaugeFlag = false;
//    if (mqttdebug || debugall) {
//      Serial.println("checkRainGaugeResetTime: Invalid time from getTime()");
//    }
//    return;
//  }
//
//  // Extract date and time components
//  String currentDate = currentTime.substring(0, 10); // e.g., "2025-08-07"
//  String currentHour = currentTime.substring(11, 13); // e.g., "00"
//  String currentMinute = currentTime.substring(14, 16); // e.g., "05"
//
//  // Check if time is within 00:00:00 to 00:10:00 and it's a new day
//  if (currentHour == "00" && currentMinute.toInt() <= 10 && currentDate != lastResetDate) {
//    resetRainGaugeFlag = true; // Set flag to trigger reset
//    lastResetDate = currentDate; // Update last reset date
//    if (mqttdebug || debugall) {
//      Serial.println("Reset window (00:00:00–00:10:00) reached, resetRainGaugeFlag set to true. Time: " + currentTime);
//    }
//  } else {
//    resetRainGaugeFlag = false; // No reset needed
//    if (mqttdebug || debugall) {
//      Serial.println("No reset needed. Current time: " + currentTime + ", Last reset date: " + lastResetDate);
//    }
//  }
//}

//void resetRainGauge() {
//  // Modbus RTU command: 0x01 0x06 0x00 0x00 0x00 0x5A 0x09 0xF1
//  uint8_t command[] = {0x01, 0x06, 0x00, 0x00, 0x00, 0x5A, 0x09, 0xF1};
//  // Ensure Serial1 is initialized (e.g., 9600 baud, 8N1, adjust as needed)
//  // Send the command
//  sensor3.preTransmission(preTransmission);
//  Serial1.write(command, sizeof(command));
//  Serial1.flush(); // Wait for transmission to complete
//  delay(1000);
//  sensor3.postTransmission(postTransmission);
//  if (mqttdebug || debugall) {
//    Serial.println("Rain gauge reset command sent: 0x01 0x06 0x00 0x00 0x00 0x5A 0x09 0xF1");
//  }
//
//  // Optional: Read response if the rain gauge sends one (Modbus RTU typically echoes the command)
//  if (Serial1.available()) {
//    uint8_t response[8];
//    int bytesRead = Serial1.readBytes(response, sizeof(response));
//    if (mqttdebug || debugall) {
//      Serial.print("Rain gauge response: ");
//      for (int i = 0; i < bytesRead; i++) {
//        Serial.print("0x");
//        Serial.print(response[i], HEX);
//        Serial.print(" ");
//      }
//      Serial.println();
//    }
//  }
//
//  // Reset lastRainfall to 0 since the gauge is reset
//  lastRainfall = 0.0;
//}

/*___________________________________________________________END_________________________________________________________________*/
