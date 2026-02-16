int16_t readSigned16(uint8_t highByte, uint8_t lowByte) {
  return (int16_t)((highByte << 8) | lowByte);
}

uint16_t readUnsigned16(uint8_t highByte, uint8_t lowByte) {
  return (highByte << 8) | lowByte;
}

// Function to read both wind and rain data using ModbusMaster
void readAllSensors() {

  byte request[] = {0x0A, 0x03, 0x01, 0xF4, 0x00, 0x10, 0x05, 0x73}; // Read 10 registers
  Serial2.write(request, sizeof(request));
  Serial2.flush();
  delay(500);
  byte response[100];
  int len = Serial2.readBytes(response, 88);


  if (len >= 25) {
    // Parse based on software capture
    weatherDataFail = true;
    uint16_t windSpeedRaw    = readUnsigned16(response[3], response[4]);  // reg1
    uint16_t windForce     = readUnsigned16(response[5], response[6]);  // reg2
    uint16_t windDirRaw07      = readUnsigned16(response[7], response[8]);  // reg2
    uint16_t windDirRaw360      = readUnsigned16(response[9], response[10]);  // reg2
    uint16_t humidityRaw     = readUnsigned16(response[11], response[12]); // reg5
    int16_t temperatureRaw   = readSigned16(response[13], response[14]);  // reg6
    uint16_t noiseVal     = readUnsigned16(response[15], response[16]); // reg7
    uint16_t pm25     = readUnsigned16(response[17], response[18]); // reg7
    uint16_t pm10     = readUnsigned16(response[19], response[20]); // reg7
    uint16_t pressure     = readUnsigned16(response[21], response[22]); // reg7
    uint16_t HighluxVal     = readUnsigned16(response[23], response[24]); // reg7
    uint16_t lowluxVal     = readUnsigned16(response[25], response[26]); // reg7
    uint16_t lightVal     = readUnsigned16(response[27], response[28]); // reg7
    uint16_t rainfallRaw     = readUnsigned16(response[29], response[30]); // reg7
    uint16_t Compass     = readUnsigned16(response[31], response[32]); // reg7
    uint16_t SolarRad     = readUnsigned16(response[33], response[34]); // reg7

    wind_speed = windSpeedRaw / 100.0;
    wind_dir = windDirRaw360;
    Humidity = humidityRaw / 10.0;
    temperatureDS = temperatureRaw / 10.0;
    rainValue = rainfallRaw / 10.0;
    delay(200);
    Serial.println("---- Weather Data ----");
    Serial.print("Temperature: "); Serial.print(temperatureDS); Serial.println(" °C");
    Serial.print("Humidity: "); Serial.print(Humidity); Serial.println(" %");
    Serial.print("Wind Speed: "); Serial.print(wind_speed); Serial.println(" m/s");
    Serial.print("Wind Direction: "); Serial.print(wind_dir); Serial.println(" °");
    Serial.print("Rainfall: "); Serial.print(rainValue); Serial.println(" mm");
    Serial.println("----------------------");
  } else {
    weatherDataFail = false;
    Serial.println("No valid response received");
  }

}


int buttonStatus() {
  int Bstatus;
  Bstatus = digitalRead(buttonPin);
  return Bstatus;
}

void buttonControl() {  /* Define buttonStatus according to Dip switch */
  if (debugall) {
    //    Serial.print("Push button status : ");
    //    Serial.println(buttonStatus());
    //    Serial.print("standAlong Mode : ");
    //    Serial.println(standAlongMode);
  }
  if (buttonStatus() == 0) {
    apMode = true;
    if (debugall) {

    }
  } else {
  }
}

void ledIndicator(int light, uint8_t highTime, uint8_t lowTime) {

  digitalWrite(light, HIGH);
  delay(highTime);
  digitalWrite(light, LOW);
  delay(lowTime);

}

void LEDFunction() {

  if (mqttPublished) {
    ledIndicator(LEDGREEN, 500, 100);
    ledIndicator(LEDGREEN, 500, 100);
    mqttPublished = false;
  }
  if (checkHTMLdata || OTP) {
    for (int i = 0; i < 3; i++) {
      digitalWrite(LEDBLUE, HIGH);
      digitalWrite(LEDRED, HIGH);
      delay(200);
      digitalWrite(LEDBLUE, LOW);
      digitalWrite(LEDRED, LOW);
      delay(100);
      //      Serial.println("                                                 LED FUNCTIONING           ");
    }
  }
}

int buttonPressCount = 0;
unsigned long lastButtonPressTime = 0;
unsigned long lastDebounceTime = 0;

const unsigned long debounceDelay = 200;
const unsigned long pressTimeout = 4000; // 4 seconds

void toggleApMode() {
  static bool buttonPreviouslyPressed = false;

  bool currentButtonState = (buttonStatus() == 0); // Assuming 0 means pressed

  // Debounce logic
  if (currentButtonState && !buttonPreviouslyPressed && (millis() - lastDebounceTime > debounceDelay)) {
    lastDebounceTime = millis();

    // If time since last press > 4 seconds, reset count
    if (millis() - lastButtonPressTime > pressTimeout) {
      buttonPressCount = 0;
    }

    buttonPressCount++;
    lastButtonPressTime = millis();

    Serial.print("Button pressed. Count: ");
    Serial.println(buttonPressCount);

    if (buttonPressCount == 2) {
      if (!apStarted) {
        disconnectMQTT();
        standAlongMode = false;
        RS485LineOn = false;
        MSmode = false;
        readSensorsFlage = false;
        Serial.println("________Creative OFFLINE  access point ______");
        createAP();
        apStarted = true;
        digitalWrite(LEDGREEN, HIGH);
        delay(100);
        //        displaywifiStatus();
        delay(100);
      } else {
        apStarted = false;
        readSensorsFlage = true;
        Serial.println("______FLAGE RESTART_____");
        WiFi.softAPdisconnect(true);
        delay(500);
        Serial.println("AP stopped. DNS is off.");
        digitalWrite(LEDGREEN, LOW);
        WiFi.mode(WIFI_STA);
        checkFlageOnce = true;

        ESP.restart();
      }

      buttonPressCount = 0; // Reset after toggling
    }
  }

  // If 4 seconds passed without second press, reset counter
  if (buttonPressCount == 1 && millis() - lastButtonPressTime > pressTimeout) {
    Serial.println("Timeout exceeded. Resetting button count.");
    buttonPressCount = 0;
  }

  buttonPreviouslyPressed = currentButtonState;
}
//float readSensor(ModbusMaster &node, uint8_t id, const String &label, float scale = 1.0) {
//  Serial.print("Sensor [ID ");
//  Serial.print(id);
//  Serial.print("] - ");
//  Serial.print(label);
//  Serial.print(": ");
//  float value = 0;
//  uint8_t result = node.readHoldingRegisters(0x0000, 1);
//
//  if (result == node.ku8MBSuccess) {
//    uint16_t raw = node.getResponseBuffer(0);
//    value = raw * scale;
//    Serial.println(value);
//    weatherDataFail = true;
//  } else {
//    Serial.print("Error (code ");
//    Serial.print(result);
//    Serial.println(")");
//    weatherDataFail = false;
//  }
//  return value;
//}

/*___________________________________________________________END_________________________________________________________________*/
