
void preTransmission() {
  digitalWrite(MAX485_DE_RE, HIGH);
  delay(1);
}

void postTransmission() {
  digitalWrite(MAX485_DE_RE, LOW);
  delay(1);
}

String getCurrentDate() {
  timeClient.update();
  unsigned long epochTime = timeClient.getEpochTime();
  time_t signedEpoch = (time_t)epochTime;  // Cast to signed time_t
  struct tm *ptm = gmtime(&signedEpoch);   // Use localtime() if you set timezone
  char dateStr[11];
  sprintf(dateStr, "%04d-%02d-%02d", ptm->tm_year + 1900, ptm->tm_mon + 1, ptm->tm_mday);
  return String(dateStr);
}

void Begings() { /* All the begining Functions call inside this function*/

  Serial.begin(115200);
  Serial.println("Modbus Multi-Sensor Reader");
  Serial2.begin(4800, SERIAL_8N1, 16, 17);

  interuptConfig();
  Serial.println();
  Serial.println("_________Welcome to Aigrow Weather-station LoRa________");
  Serial.println();
  PinModes();
  prefs.begin("sensor", false);
  for ( int i = 0; i < 5; i++) {
    ledIndicator(LEDGREEN, 200, 200);
  }
  esp_read_mac(mac, ESP_MAC_WIFI_STA);
  Serial.print("Device mac : ");
  Serial.printf("MAC Address: %02X:%02X:%02X:%02X:%02X:%02X\n", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
  Serial.println();
  sprintf(deviceName, "CS%02X%02X%02X%02X", mac[2], mac[3], mac[4], mac[5]);
  loadSPIFF(); // read spiff save datas

  xTaskCreatePinnedToCore(taskCore0, "TaskCore0", 42 * 1024, NULL, 1, &Task0Handle, 0); /* Core 0 setup */
  xTaskCreatePinnedToCore(taskCore1, "TaskCore1", 5 * 1024, NULL, 1, &Task1Handle, 1); /* Core 1 setup */
}


void PinModes() {
  pinMode(LEDRED, OUTPUT);
  pinMode(LEDGREEN, OUTPUT);
  pinMode(LEDBLUE, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(enable485, OUTPUT);
  //  Serial.println("                                                      LED SETUP           ");
}


void StandAlongCheck() {  // Note: Typo? "StandaloneCheck"?
  Serial.println("StandAlongCheck start");
  if (standAlongMode) {
    Serial.println("Conditions met—calling initWiFi()");
    wifiResult = initWiFi();
    wifiLoopConnection = wifiResult;
    Serial.print("initWiFi() returned: ");
    Serial.println(wifiResult ? "TRUE" : "FALSE");  // This will show the truth!

    if (wifiResult) {  // Use == true is fine, but explicit bool is clearer
      delay(500);
      Serial.println("StandAlongCheck: WiFi OK—proceeding");
      getApiNodeIniUpdate();

      timeClient.begin();
      timeClient.setTimeOffset(19800);
      timeClient.update();
      start_time = getTime();
      currentDateWeather = getCurrentDate();
      Serial.println(currentDateWeather);
      prefs.begin("weather-station", false);  // Add begin() if not already
      prefs.putString("lastReset", currentDateWeather);
      Serial.print("Saved last reset date: ");
      lastResetDate = prefs.getString("lastReset", "");
      Serial.println(lastResetDate);
      //      prefs.end();  // Good practice
      clientm.setServer(brokerHost.c_str(), brokerPort);  // Use brokerHost/brokerPort consistently
      clientm.setCallback(mqttcallback);
      clientm.setBufferSize(12000);
      apiclientValidate();
      delay(1000);
    } else {
      Serial.println("StandAlongCheck: WiFi failed—skipping MQTT/etc.");
    }
  } else {
    Serial.println("StandAlongCheck: Skipped (AP started or not standalone)");
  }
  Serial.println("StandAlongCheck end");

  checkFlageOnce = true;
}

void multiSensor_485() {
  serial2Read();
  if (!standAlongMode && dataReadyToSend && MSmode) {
    sendingDefault485Data(SensorID, deviceName, Lux, Humidity, temperatureDS, SHTtemperature, co2, soilTemperature);
    dataReadyToSend = 0;
  }
}

void responseFor485(String income) {
  DynamicJsonDocument docReceived(50);
  DeserializationError error = deserializeJson(docReceived, income);
  serializeJson(docReceived, Serial);   //print json
  Serial.println("");
  Serial.println("overFlow docReceived: " + String(docReceived.overflowed()));
  if (error) {
    Serial.print(F("deserializeJson() failed Multi: "));
    Serial.println(error.f_str());
  }
  else {
    JsonObject obj = docReceived.as<JsonObject>();
    if (obj["RID"] == SensorID) {
      Serial.println("                          RID OK                             ");
      dataReadyToSend = 1;
    }
  }
}

void com_485(bool DE) {
  if (DE == true) {
    digitalWrite(enable485, HIGH);
  }
  if (DE == false) {
    delay(100);
    digitalWrite(enable485, LOW);
  }
}

void serial2Read() {
  if (MSmode) {
    while (Serial2.available()) {
      String income = Serial2.readStringUntil('*');
      responseFor485(income);
      Serial.println(income);
    }
  }
}


void establishTheStandAloneMode() {
  //  Serial.println("___establishTheStandAloneMode()___");
  if (checkFlageOnce) {
    if ( wifiLoopConnection == 1) {
      //      wificonError = false;
      if (!clientm.connected()) {
        connec_ok = false;
        mqttconError = true;
        wifiConnection = 0;
        if (MQTT_STATUS == 2) {
          StandAlongCheck();
        }
        mqttreconnect();
      }
      else {
        wifiConnection = 1;
        connec_ok = true;
        mqttconError = false;
        wiFiMode = true;
        clientm.loop();
      }
    }
    else if (wifiLoopConnection == 0) {
      Serial.println("Connection error............");
      wifi_reconnect();
      Serial.println("wifi reconnect");
      Serial.println();
      wiFiMode = false;
      wifiConnection = 0;
      ledIndicator(LEDRED, 1000, 500);
    }

    if (wifiConnection == 1) {
      //unsigned long currentMillis = millis();
      
      if (!docx.overflowed() && mqttRequest || millis() - previousMilliMQTT >= intervalMqttPublish) {  //|| currentMillis - previousMilliMQTT >= intervalMqttPublish
        mqttpublishdata();
//
//        Serial.println("MQTT debug");
//        Serial.print("mqttRequest : "); Serial.println(mqttRequest);
//        Serial.print("previousMilliMQTT : "); Serial.println(previousMilliMQTT);
//        Serial.print("intervalMqttPublish : "); Serial.println(intervalMqttPublish);
        //Serial.println("MQTT Published __________");
        mqttRequest = false;
        previousMilliMQTT = millis();
        //        mqttPublishLocal();
      }
      //      unsigned long previousMillilocal;
      if ( millis() - previousMillilocal >= intervalMqttlocal) {  //|| currentMillis - previousMilliMQTT >= intervalMqttPublish
        //        mqttPublishLocal();
        //Serial.println("MQTT Published __________");
        previousMillilocal = millis();

      }
    }
  }
}

void DefaultRs485Send() {

  if (RS485LineOn) {
    unsigned long currentMillis = millis();
    if (currentMillis - previousMilli485 >= interval485) {
      Serial.println("DefaultRs485Send()");
      previousMilli485 = currentMillis;
      sendingDefault485Data(0, deviceName, Lux, Humidity, temperatureDS, SHTtemperature, co2, soilTemperature);
      //      print_memory_info();
    }
  }
}

void i2cScanner() {
  byte error, address;
  int deviceCount = 0;

  Serial.println("Scanning...");

  for (address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);
      Serial.println();
      deviceCount++;
    } else if (error == 4) {
      Serial.print("Unknown error at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (deviceCount == 0) {
    Serial.println("No I2C devices found");
  } else {
    Serial.println("Scanning complete");
  }
}

void checkHTMLrequirments() {

  if (checkHTMLdata || OTP || checkFlageOnce) {
    modeI = readFile(SPIFFS, modePath);
    sensorNum = readFile(SPIFFS, sensorPath);
    if (modeI == "modeS") {
      standAlongMode = true;
      RS485LineOn = false;
      MSmode = false;

    }
    else if (modeI == "s485") {
      RS485LineOn = true;
      standAlongMode = false;
      MSmode = false;

    }
    else if (modeI == "MS") {

      MSmode = true;
      RS485LineOn = false;
      standAlongMode = false;
      if (sensorNum == "sensor1") {
        SensorID = 1;
      } else if (sensorNum == "sensor2") {
        SensorID = 2;
      } else if (sensorNum == "sensor3") {
        SensorID = 3;
      } else if (sensorNum == "sensor4") {
        SensorID = 4;
      }
    }
    else if (modeI == "as") {

      standAlongMode = true;
      RS485LineOn = true;
      MSmode = false;
    }
    Serial.print(" Sensor mode selected to : ");
    Serial.print(modeI);
    Serial.println();
    Serial.println("-------------------------- ");
    checkHTMLdata = false;
    OTP = false;
    checkFlageOnce = false;

    for (int i = 0; i < 3; i++) {
      digitalWrite(LEDBLUE, HIGH);
      digitalWrite(LEDRED, HIGH);
      delay(300);
      digitalWrite(LEDBLUE, LOW);
      digitalWrite(LEDRED, LOW);
      delay(300);
      //      Serial.print("                                        LED FUNCTIONING  ");
    }

  }
}

void SPIinitiate() {

  SPI.begin(18, 19, 23, 5);
  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(BAND)) {
    Serial.println("LoRa init failed!");
    while (1);
  }

  // Long range stable setup
  LoRa.setSpreadingFactor(9);
  LoRa.setSignalBandwidth(125E3);
  LoRa.setCodingRate4(7);
  LoRa.setSyncWord(0x12);
  LoRa.enableCrc();

  LoRa.receive();   // Always in RX mode

  Serial.println("MASTER READY - Listening...");

}

/*___________________________________________________________END_________________________________________________________________*/
