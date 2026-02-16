
void getApiNodeIniUpdate() {
  String mainJsonline = "";
  Serial.println("getApiNodeIni1");
  clients.setInsecure();
  if (!clients.connect(host, httpsPort, 30000)) {
    Serial.println("Connection failed!");
    Serial.print("Connection failed! Error code: ");
    Serial.println(clients.getWriteError());
    ESP.restart();
    //apifalidCount++;
  }
  else {
    Serial.println("Connected to server!");
    
    //apipassCount++;
    //    String nodeVersion = "5.0";
    //    String hardwareVersion = "5.00";
    //    String softwareVersion = "1.00";
    //    String metertype = "ClimateSenz V5";


    const char* node_idChar2 = "";
    String tokenString2 = String(WiFi.macAddress());
    node_idChar2 = tokenString2.c_str();
    String token = printSHA1(node_idChar2);

    if (printApi) {
      Serial.print("token :");
      Serial.println(token);
    }
    String PostData = "mac=" + String(WiFi.macAddress()) + "&token=" + token + "&hardwareVersion=" + hardwareVersion + "&softwareVersion=" + softwareVersion + "&nodeVersion=" + nodeVersion + "&msgCharLimit=" + charLimit;
    // Make a HTTP request:
    if (printApi) {
      Serial.print("PostData :");
      Serial.println(PostData);
    }
    clients.println(String("POST ") + "/SmartSensController.asmx/GetNodeIniLitebyMac" + " HTTP/1.1\r\n" +
                    "Host: " + host + "\r\n" +
                    "Content-Type: application/x-www-form-urlencoded");
    clients.println("Cache-Control: no-cache");
    clients.print("Content-Length: ");
    clients.println(PostData.length());
    clients.println();
    clients.println(PostData);
    while (clients.connected()) {
      String line = clients.readStringUntil('\n');
      if (line == "\r") {
        Serial.println("headers received");
        break;
      }
    }
    // if there are incoming bytes available
    // from the server, read them and print them:
    unsigned long startTime = millis(); // Record the start time
    while (clients.available() || millis() - startTime < 5000) { // Adjust the timeout as needed (5 seconds in this example)
      if (clients.available()) {
        mainJsonline = clients.readStringUntil('\n');
        Serial.print("Return data: ");
        Serial.println(mainJsonline);
      }
    }
    Serial.println("ResJsonObj .....");
    if (mainJsonline.length() == 0) {
      Serial.println("!!No JSON data received or timeout occurred.!!");
    }
    else {
      //Serial.print("Received JSON data: ");
      //Serial.println(mainJsonline);
      deserializeJson(docx, mainJsonline);
      Serial.println("\nConfiguration file to api json");
      //writeJsonToFile(JSON_MAIN_CONFIG_FILE, docx); //TODO
      delay(2000);
    }
    JsonObject ResJsonObj = docx.as<JsonObject>();
    //writeJsonToFile(JSON_MAIN_CONFIG_FILE, docx); //TODO
    //delay(2000);
    //Serial.println("ResJsonObj .....");

    if (ResJsonObj.containsKey("welcomeMsg")) {
      welcomeMsg = ResJsonObj["welcomeMsg"].as<String>();
      Serial.print("WelcomeMsg:");
      Serial.println(welcomeMsg);
      ComingWelcomeMsg = true;
    }

    /* Update the MQTT publishing intervel*/
    if (ResJsonObj.containsKey("MQTTUpdateFrequency")) {
      intervalMqttPublish = ResJsonObj["MQTTUpdateFrequency"].as<String>().toInt();
      //intervalMqttPublish = intervalMqttPublish / 1000;
      Serial.println();
      Serial.println();
      Serial.print ("MQTT publish intervel                          : ");
      Serial.println(intervalMqttPublish);
    }

    if (ResJsonObj.containsKey("current_node_id")) {

      node_id = ResJsonObj["node_id"].as<String>();
      current_node_id = ResJsonObj["current_node_id"].as<String>();
      nodetype_id = ResJsonObj["node_type_id"].as<String>();
      greenhouse_id = ResJsonObj["greenhouse_id"].as<String>();
      // current_node_id = tp_nodeid.toInt();
      if (printApi) {
        Serial.println("current_node_id " + String(current_node_id) + " nodetype_id " + String(nodetype_id) + " greenhouse_id " + String(greenhouse_id));
      }
    }
    if (ResJsonObj.containsKey("sensorArray")) {
      JsonArray SensorArray = ResJsonObj["sensorArray"].as<JsonArray>();
      int c = 0;
      for (JsonObject at : SensorArray) {

        int sensorID = ResJsonObj["sensorArray"][c]["type_id"].as<String>().toInt();
        String sensorid = "sensorArray " + String(c) + "= " + "sensorID " + String(sensorID) ;
        //const char* subt = sensorid.c_str();
        Serial.println(sensorid);
        c++;
      }
    }
    if (ResJsonObj.containsKey("Mqtt")) {
      //const char* mqtt_server = ResJsonObj["Mqtt"]["type_id"].as<String>();
      topic = ResJsonObj["Mqtt"]["topic"].as<String>();
      listeningTopic = ResJsonObj["Mqtt"]["listeningTopic"].as<String>();
      key = ResJsonObj["Mqtt"]["key"].as<String>();
      farmTopic = ResJsonObj["Mqtt"]["farmTopic"].as<String>();
      farmKey = ResJsonObj["Mqtt"]["farmKey"].as<String>();
      Username = ResJsonObj["Mqtt"]["Username"].as<String>();
      Password = ResJsonObj["Mqtt"]["Password"].as<String>();
      brokerPort = ResJsonObj["Mqtt"]["brokerPort"].as<String>().toInt();
      brokerHost = ResJsonObj["Mqtt"]["brokerHost"].as<String>();

      Serial.println("\n____________________________________________________________________________________");
      Serial.println("topic          : " + topic);
      Serial.println("listeningTopic : " + listeningTopic);
      Serial.println("key            : " + key);
      Serial.println("farmTopic      : " + farmTopic);
      Serial.println("farmKey        : " + farmKey);
      Serial.println("Username       : " + Username);
      Serial.println("Password       : " + Password);
      Serial.println("brokerPort     : " + String(brokerPort));
      Serial.println("brokerHost     : " + brokerHost);
      Serial.println("____________________________________________________________________________________\n");
      apiCalled = true;

    }

    else {
      Serial.println("api json faield");
      apiCalled = false;
    }
    clients.stop();
    //lastSerialtoUpdate();
    token = "";
    PostData = "";
    mainJsonline = "";
    getInIApi = false;
    //    Serial.println(">>>> MQTT Update :                               GETUPDATEINI [ok]");
    //    ReSchedule(DeviceArray);
  }
}

void apiclientValidate() {
  clients.setCACert(test_root_ca);
  clients.setTimeout(30000);
}
