

void sendingDefault485Data(int id, const char* DID, long lux, int hum, int temp, int temp_sht, int co2, int soilTemp) {
  /* Prepare the json to send the controller board via 485*/
  DynamicJsonDocument doc485(120);

  doc485["SID"] = id;
  doc485["R"] = "1";
  doc485["DN"] = DID;
  doc485["LUX"] = lux;
  doc485["ST"] = soilTemp;
  if (humidityComplete) {
    doc485["HUM"] = hum;
  }
  //  doc485["TEMP"] = temp_sht;
  doc485["TMP"] = temp;
  doc485["CO2"] = co2;
  if (debugall || debugmulti || debugdefault) {
    Serial.print(" Default sensor Name : ");
    Serial.println(DID);
  }
  digitalWrite(LEDGREEN, HIGH);
  digitalWrite(LEDRED, HIGH);
  com_485(1);
  serializeJson(doc485, Serial2);
  Serial2.println("");
  com_485(0);
  digitalWrite(LEDGREEN, LOW);
  digitalWrite(LEDRED, LOW);

  if (debugall || debugmulti || debugdefault) {
    serializeJson(doc485, Serial);
    Serial.println("");
  }
  doc485.clear();

}

void serialToPortal(String id, const char* DID,  float windDire, float windSpe, float RainRate, float Precipitation) {
  // Define the feedback array (or assume it's defined globally)
  Serial.println("---");
  size_t freeHeap = esp_get_free_heap_size();
  size_t minFreeHeap = esp_get_minimum_free_heap_size();
  Serial.print("Free Heap: ");
  Serial.print(freeHeap);
  Serial.println(" bytes");
  Serial.print("Min Free Heap: ");
  Serial.print(minFreeHeap);
  Serial.println(" bytes");
  // Buffer Sizes (Example: UART1 available bytes)
  Serial.print("UART WIND Available: ");
  size_t windSerialBuff = WindSerial.available();
  Serial.print(windSerialBuff);  // Adjust to your UART if needed
  Serial.print(" : UART RAIN Available: ");
  size_t RainSerialBuff = RainSerial.available();
  Serial.println(RainSerialBuff);  // Adjust to your UART if needed
  // Critical Parameters
  uint32_t cpuFreqMHz = getCpuFrequencyMhz();
  Serial.print("CPU Frequency: ");
  Serial.print(cpuFreqMHz);
  Serial.println(" MHz");
  // FreeRTOS Task Info (if using tasks)
  UBaseType_t taskCount = uxTaskGetNumberOfTasks();
  Serial.print("Active Tasks: ");
  Serial.println(taskCount);
  // Check for low RAM alert
  if (freeHeap < 20000) {  // Alert if <20KB free
    Serial.println("WARNING: Low RAM!");
    lowHeap = true;
  }

  Serial.println("---");



  /* Prepare the JSON for MQTT publishing (replacing RS485) */
  DynamicJsonDocument doc485(300); // For main sensor data
  doc485["DN"] = DID;
  doc485["CNID"] = id;
  doc485["WS"] = windSpe;
  doc485["WD"] = windDire;
  doc485["RR"] = RainRate;
  doc485["RAIN"] = Precipitation;
  doc485["TEM"] = temperatureDS;
  doc485["HUM"] = Humidity;
  doc485["FHEAP"] = freeHeap;
  doc485["MINHEAP"] = minFreeHeap;
  doc485["WBUF"] = windSerialBuff;
  doc485["RBUF"] = RainSerialBuff;
  doc485["Hz"] = cpuFreqMHz;
  doc485["LHT"] = lowHeap;
  // Serialize doc485 for MQTT
  String doc485Output = "";
  serializeJson(doc485, doc485Output);

  // MQTT topic for doc485 (customize as needed, e.g., based on current_node_id)
  String doc485Topic = "aigrowMQTT/DashboardSerial/" + String(current_node_id);
  const char* doc485Subtopic = doc485Topic.c_str();
  Serial.println(current_node_id);
  // Publish doc485 via MQTT if greenhouse_id is valid
  if (greenhouse_id != "0") {
    int msgLen = doc485Output.length();
    clientm.beginPublish(doc485Subtopic, msgLen, false);
    clientm.print(doc485Output);
    clientm.endPublish();
    //    if (debugall) {
    Serial.println("serial data published___");
    //      Serial.print(doc485Subtopic);
    //      Serial.print(": ");
    //      Serial.println(doc485Output);
    //    }
  }

  // Debug output for doc485
  if (debugall || debugmulti || debugdefault) {
    Serial.print(" serial to portal : ");
    Serial.println(DID);
    serializeJson(doc485, Serial);
    Serial.println("");
  }

  // Clear JSON documents
  doc485.clear();
}
/*___________________________________________________________END_________________________________________________________________*/
