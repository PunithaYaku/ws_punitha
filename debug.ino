void print_memory_info() {
  // Get heap information
  size_t total_heap = heap_caps_get_total_size(MALLOC_CAP_8BIT);
  size_t free_heap = heap_caps_get_free_size(MALLOC_CAP_8BIT);
  size_t minimum_heap = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);

  // Print memory information
  printf("Total heap size: %u bytes\n", total_heap);
  printf("Free heap size: %u bytes\n", free_heap);
  printf("Minimum free heap size ever: %u bytes\n", minimum_heap);
}


void serialEvent() {

  while (Serial.available()) {
    receivedSerialData = Serial.readStringUntil('\n');
    Serial.print("You entered: ");
    Serial.println(receivedSerialData);
  }
}

void serial_debug() {

  if (receivedSerialData == "OPEN") {
    debugall = true;
    Serial.println("                                    OPEN ALL DEBUG ACCESSES                                       OPEN ALL DEBUG ACCESSES");
  }
  else if (receivedSerialData == "STANDALONE") {
    debugstan = true;
    Serial.println("                                          STANDALONE DEBUG                                         STANDALONE DEBUG   ");
  }
  else if (receivedSerialData == "MULTI") {
    debugmulti = true;
    Serial.println("                                          MULTI SENSOR DEBUG                                          MULTI SENSOR DEBUG  ");
  }
  else if (receivedSerialData == "DEFAULT") {
    debugdefault = true;
    Serial.println("                                        RS485 DEBUG                                               RS485 DEBUG  ");
  }
  else if (sensorDataDebug = "SENSOR") {
    sensorDataDebug = true;
    Serial.println("                                       DEBUG SENSORS                                           DEBUG SENSORS ");
  }
  else if (sensorDataDebug = "MQTT") {
    mqttdebug = true;
    Serial.println("                               MQTT DEBUG                              MQTT DEBUG                                  MQTT DEBUG  ");
  }
  else if ("CLOSE ALL") {
    debugall = false;
    debugstan = false;
    debugmulti = false;
    debugdefault = false;
    sensorDataDebug = false;
    mqttdebug = false;
    Serial.println("                                     DEBUG PORT CLOSED                DEBUG PORT CLOSED                     DEBUG PORT CLOSED  ");
  }
}

void shutdownOperationModes() {
  standAlongMode = false;
  RS485LineOn = false;
  MSmode = false;
}

/*___________________________________________________________END_________________________________________________________________*/
