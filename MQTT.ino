void mqttcallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  String commandString = "";
  for (int i = 0; i < length; i++) {
    commandString += (char)payload[i];
    Serial.print((char)payload[i]);
  }
  Serial.println();
  commandString = decrypt(commandString, key);
  mqttCommandHandle(commandString);
}

void mqttCommandHandle(String commandString) {
  DynamicJsonDocument docmqtt(12500);
  deserializeJson(docmqtt, commandString);
  JsonObject SjsonObj = docmqtt.as<JsonObject>();
  if (SjsonObj.containsKey("command")) {
    Serial.println(">>>>MQTT Update :                               Command Available!");
    if (SjsonObj["command"] == "GETUPDATEINI") {
      Serial.println(">>>>MQTT Update :                               GETUPDATEINI [Available]");
      getInIApi = true ;
      apiCalled = false;
      ESP.restart();
    } else if (SjsonObj["command"] == "RESET" || SjsonObj["command"] == "REBOOT") {
      Serial.println("REBOOTING........");
      delay(2000);
      Serial.println("Bye Bye!");
      ESP.restart();
    }
    else if (SjsonObj["command"] == "GETMQTT") {
      apiCalled = false;
      //getApiNodeIniUpdate();
      //mqttpublishdata();
      mqttRequest = true;
      Serial.println(">>>>MQTT Update :                               GETMQTT [ok]");
    }
  }
}

unsigned long lastMqttAttemptTime = 0;
const unsigned long mqttRetryInterval = 5000; // 5 seconds between tries
int reconnectcount = 0;

void mqttreconnect() {
  // Do nothing if already connected
  if (clientm.connected()) return;
  // Don't attempt reconnection if AP mode is active
  if (apModebegin) return;
  unsigned long nowtime = millis();
  if (nowtime - lastMqttAttemptTime < mqttRetryInterval) return;
  lastMqttAttemptTime = nowtime;
  reconnectcount++;
  Mqttcontrycount++;

  Reconnectetting();  // Still okay to call this
  Serial.print("Mqttcontrycount: ");
  Serial.println(Mqttcontrycount);


  if (Mqttcontrycount > 25) {
    Serial.print("Climate sensor restarting : Error code : MQTT FAILIER ");
    ESP.restart();
  }
  Serial.println("Attempting MQTT connection...");
  String mqttClientId = "relaynodeClient" + String(node_id) + "_" + String(WiFi.macAddress());
  const char* subtClientId = mqttClientId.c_str();
  clientm.setKeepAlive(90);

  if (clientm.connect(subtClientId, Username.c_str(), Password.c_str())) {
    Serial.println("mqtt connected");

    clientm.publish("outTopic", "start mqtt");

    const char* subt = listeningTopic.c_str();

    //    clientm.subscribe(subt);
    //    clientm.publish("mel5405/2020AE16", subt);

    Serial.print("mqtt subscribe: ");
    Serial.println(subt);


    connec_ok = true;
    wifiConnection = 1;
    reconnectcount = 0; // Reset count on success
  } else {
    Serial.print("mqtt failed, rc=");
    MQTT_STATUS = clientm.state();
    Serial.print(clientm.state());
    Serial.println(" will try again later...");
  }
  if (reconnectcount >= 5) {
    Serial.println("Too many failed reconnects. Will back off.");
    // Optional: back-off logic or enter safe mode
    reconnectcount = 0;
  }
}



void mqttpublishdata() {
  serialToPortal(current_node_id, deviceName, wind_dir, wind_speed, rain_rate, rain_raw );

  JsonObject ResJsonObj = docx.as<JsonObject>();
  JsonArray SensorArrayt = ResJsonObj["sensorClimateControllerArray"].as<JsonArray>();

  int c = 0;

  // Iterate through each sensor object in the sensorClimateControllerArray
  for (JsonObject sensor : SensorArrayt) {
    int ID = sensor["type_id"].as<String>().toInt();

    // Handle Rainfall sensor (ID 38)
    if (ID == 38) {
      //      precipitation = readSensor(sensor3, 3, "Rainfall", 0.1); // e.g., mm/
      delay(150);

      rain_rate = calculateRainRate(rainValue);
      float rain11 = rainValue;
      String RainPre = String(rain11, 2);

      // Assign sensorValue to the specific sensor object
      sensor["sensorValue"] = RainPre;

      if (mqttdebug || debugall) {
        Serial.print("precipitation : ");
        Serial.print(RainPre);
        Serial.print("\t");
      }
      memset(sensorBuffer, 0, sizeof(sensorBuffer));

    }
    if (ID == 18) {
      //      precipitation = readSensor(sensor3, 3, "Rainfall", 0.1); // e.g., mm/
      delay(150);
      Serial.print("    TEMPERATURE ON AIR :");
      // Assign sensorValue to the specific sensor object
      String t_val = String(temperatureDS, 2);
      sensor["sensorValue"] = t_val;
      memset(sensorBuffer, 0, sizeof(sensorBuffer));
      Serial.println(t_val);

    }

    if (ID == 7) {
      //      precipitation = readSensor(sensor3, 3, "Rainfall", 0.1); // e.g., mm/
      delay(150);
      Serial.print("    HUMIDITY ON AIR :");

      String valuH = String(Humidity, 2);
      sensor["sensorValue"] = valuH;
      Serial.println(valuH);
      memset(sensorBuffer, 0, sizeof(sensorBuffer));

    }
    // Handle Rain Rate sensor (ID 121)
    else if (ID == 121) {
      calibTime = sensor["sensorADC_EMPTY"];
      String RRate_val = String(rain_rate, 0);

      // Assign sensorValue to the specific sensor object
      sensor["sensorValue"] = RRate_val;

      if (mqttdebug || debugall) {
        Serial.print("Rain rate : ");
        Serial.print(RRate_val);
        Serial.print("\t");
      }
      memset(sensorBuffer, 0, sizeof(sensorBuffer));
    }
    // Handle Wind Speed sensor (ID 36) - Convert m/s to km/h
    else if (ID == 36) {
      String windS = String(wind_speed * 3.6, 1); // Convert m/s to km/h

      // Assign sensorValue to the specific sensor object
      sensor["sensorValue"] = windS;

      if (mqttdebug || debugall) {
        Serial.print("Wind speed (km/h): ");
        Serial.print(windS);
        Serial.print("\t");
      }
    }
    // Handle Wind Direction sensor (ID 37)
    else if (ID == 37) {
      //      delay(1000);
      //      wind_direction = readSensor(sensor1, 1, "Wind Direction", 1.0); // e.g., degrees
      delay(200);
      //      Serial.print("  Weather flag : ");
      //      Serial.println(weatherDataFail);

      if (weatherDataFail) {
        String WindD = String(wind_dir, 2);
        // Assign sensorValue to the specific sensor object
        sensor["sensorValue"] = WindD;

        if (mqttdebug || debugall) {
          Serial.print("Wind Direction: ");
          Serial.print(WindD);
          Serial.print("\t");
        }
        previousValueWD = wind_dir;
        weatherDataFail = false;
      }
      else {
        String WindD = String(previousValueWD, 2);
        sensor["sensorValue"] = WindD;
        Serial.print("Wind Direction: ");
        Serial.print(WindD);
        Serial.print("\t");
      }
    }
    // Handle unknown sensor IDs
    else {
      if (mqttdebug || debugall) {
        //        Serial.println("sensor id not found!");
      }
    }
    c++;
  }

  // Add metadata to the root JSON object
  ResJsonObj["SensorID"] = String(deviceName);
  ResJsonObj["currentTime"] = getTime();
  ResJsonObj["Esp Start time"] = start_time;
  ResJsonObj["wifissid"] = String(WiFi.SSID());
  ResJsonObj["password"] = String(WiFi.psk());
  ResJsonObj["RSSI"] = String(WiFi.RSSI());
  ResJsonObj["MAC"] = String(WiFi.macAddress());
  ResJsonObj["Document Size"] = String(docx.memoryUsage());
  ResJsonObj["FreeHeap"] = String(ESP.getFreeHeap());
  ResJsonObj["HeapSize"] = String(ESP.getHeapSize());
  ResJsonObj["MaxAllocHeap"] = String(ESP.getMaxAllocHeap());
  ResJsonObj["FlashChipSize"] = String(ESP.getFlashChipSize());
  ResJsonObj["FreeSketchSpace"] = String(ESP.getFreeSketchSpace());

  // Remove unnecessary fields from the JSON object
  ResJsonObj.remove("Mqtt");
  ResJsonObj.remove("dataBusAddress");
  ResJsonObj.remove("success");
  ResJsonObj.remove("message");
  ResJsonObj.remove("errorMessage");
  ResJsonObj.remove("errorCode");
  ResJsonObj.remove("welcomeMsg");
  ResJsonObj.remove("FirmwareURL");
  ResJsonObj.remove("MQTTUpdateFrequency");
  ResJsonObj.remove("sensorReadFrequency");
  ResJsonObj.remove("cloudSendFrequency");

  // Clean up JSON document memory
  docx.garbageCollect();

  // Serialize JSON to string for publishing
  String recordList = "";
  serializeJson(ResJsonObj, recordList);

  // Encrypt the JSON string
  String templinef = "";
  serializeJson(ResJsonObj, templinef);
  templinef = encrypt(templinef, key);
  templinef = "<START>" + templinef + "<END>";
  const char* subt = templinef.c_str();

  // Check if the message length is valid
  if (strlen(subt) <= 100) {
    apiCalled = false;
  }

  // Publish to MQTT topic
  String publishaddress = topic;
  const char* subtopic = publishaddress.c_str();
  if (mqttdebug || debugall) {
    Serial.println("\nMQTT Published >>>");
  }
  mqttPublished = true;
  if (greenhouse_id != "0") {
    clientm.publish(subtopic, subt, strlen(subt));
  }
//  mqttFarmTopicPublication();
  if (lowHeap) {
    Serial.println("___LOW HEAP TRIGGERED RESTART THE SYSTEM___ ");
    ESP.restart();
  }
}


void mqttFarmTopicPublication() {
  // Ensure WiFi is connected (assumes WiFi is managed by mqttpublishdata)

  if (WiFi.status() != WL_CONNECTED) {
    if (mqttdebug || debugall) {
      Serial.println("WiFi not connected, skipping Farm Topic");
    }
    return;
  }

  // Connect to MQTT broker
  //  connectMQTT();

  // Create lightweight JSON document
  StaticJsonDocument<220> localDoc;
  JsonObject localObj = localDoc.to<JsonObject>();
  // Add sensor data
  localObj["currentNodeId"] = current_node_id;
  localObj["node_id"] = node_id;
  localObj["node_type_id"] = nodetype_id;
  localObj["greenhouse_id"] = greenhouse_id;
  localObj["WID"] = deviceName;
  localObj["PR"] = String(rainValue, 2); // Rainfall in mm
  localObj["RR"] = String(rain_rate, 0); // Rain rate in mm/h
  localObj["WS"] = String(wind_speed * 3.6, 1); // Wind speed in km/h
  localObj["WD"] = String(previousValueWD, 2); // Wind direction in degrees
  localObj["TEM"] = String(temperatureDS, 2); // Rain rate in mm/h
  localObj["HUM"] = String(Humidity, 2); // Wind speed in km/h

  // Serialize JSON to string
  String payload;
  serializeJson(localObj, payload);
  // Publish to local topic
  if (clientm.publish(farmTopic.c_str(), payload.c_str(), payload.length())) {
    Serial.println("Published to Farm Topic " );
  } else {
    Serial.println("Failed to publish to Farm topic ");
  }

  // Maintain MQTT connection
  clientm.loop();
}


void Reconnectetting() {
  Serial.println("Reconnecting");
  timeClient.begin();
  timeClient.setTimeOffset(19800);
  timeClient.update();
  int currentYear = 0;
  getTime();
  clientm.setServer(mqtt_server, mqtt_port);
  clientm.setServer(brokerHost.c_str(), brokerPort);
  clientm.setCallback(mqttcallback);
  clientm.setBufferSize(12000);
  apiclientValidate();
  clientm.setServer(mqtt_server, mqtt_port);
}

void disconnectMQTT() {
  Serial.println("Disconnecting from MQTT broker...");
  clientm.disconnect();  // Properly disconnects from the broker
  WiFi.disconnect();    // (Optional) Disconnect WiFi if needed
}

/*___________________________________________________________END_________________________________________________________________*/
