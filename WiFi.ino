

void wifi_reconnect() {
  unsigned long currentMillis = millis();
  // if WiFi is down, try reconnecting every CHECK_WIFI_TIME seconds
  if ((WiFi.status() != WL_CONNECTED) && (currentMillis - previousMillis >= interval)) {
    Serial.println("Reconnecting to WiFi...");
    WiFi.disconnect();
    WiFi.reconnect();
    previousMillis = currentMillis;
    ledIndicator(LEDRED, 50, 50);
    ledIndicator(LEDRED, 50, 50);
  }
}


bool check_wifi() {

  //  WiFi.begin();
  //  delay(2000);
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("                                                         Connected   ");
    apMode = false;

    apModebegin = false;
    return true;
  }
  else {
    Serial.println("                                                         Not Connected   ");
    wiFiMode = false;
    return false;
    //    createAP();
  }
}


bool initWiFi() {  // Initialize WiFi
  String ssid1 = "honor1"; //variable to save the values from HTML
  String pass1 = "12345678";

  if (ssid1 == "" || pass1 == "") {  // Check both SSID and password
    Serial.println("Undefined SSID or password.");
    return false;
  }

  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);  // Clean up any previous connections
  WiFi.begin(ssid1.c_str(), pass1.c_str());
  Serial.print("Connecting to WiFi ");
  Serial.println(ssid);

  unsigned long startAttemptTime = millis();
  const unsigned long connectionTimeout = 30000;  // 30 seconds timeout for initial connect
  int reconnectAttempts = 0;
  const int maxReconnectAttempts = 3;  // Limit reconnects to prevent infinite loops

  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < connectionTimeout) {
    delay(500);  // Short delay to prevent busy-waiting
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected successfully!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.println("\nWiFi connected");
    Serial.print("WiFi Channel: ");
    Serial.println(WiFi.channel());
    wifiConnection = true;
    WifiReconectCount = 0;  // Reset global counter
    return true;
  }

  // Initial connect failed; start reconnect attempts
  Serial.println("\nInitial connection failed. Starting reconnects...");
  while (reconnectAttempts < maxReconnectAttempts && !apStarted) {
    reconnectAttempts++;
    Serial.print("Reconnect attempt ");
    Serial.print(reconnectAttempts);
    Serial.print("/");
    Serial.println(maxReconnectAttempts);

    WiFi.disconnect(true);
    delay(1000);  // Brief pause before reconnect
    WiFi.reconnect();
    startAttemptTime = millis();  // Reset timeout for this attempt

    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < connectionTimeout) {
      if (apStarted) break;  // Bail if AP mode started
      delay(500);
      Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
      Serial.println("\nReconnected successfully!");
      Serial.print("IP address: ");
      Serial.println(WiFi.localIP());
      wifiConnection = true;
      WifiReconectCount = reconnectAttempts;  // Update global counter

      return true;
    }
  }

  // All attempts failed
  Serial.println("\nAll WiFi connection attempts failed.");
  wifiConnection = false;
  WifiReconectCount = maxReconnectAttempts;  // Set global for tracking

  // Optional: Start AP fallback (uncomment if needed)
  // createAP();

  // Optional: Restart after failure (with delay to avoid rapid reboots)
  if (!apStarted) {
    Serial.println("Restarting ESP in 10 seconds... (No WiFi, no fun ;)");
    delay(10000);
    ESP.restart();
  }

  return false;
}

void toggleWiFiMode(bool enableAP) {
  if (!enableAP) {
    // Start Hotspot
    WiFi.mode(WIFI_AP);
    Serial.println("Hotspot Enabled!");
    String apname = "ClimateSenz_" + String(deviceName);
    WiFi.softAP(apname.c_str(), NULL);
    createAP() ;
  } else {
    // Disable Hotspot & Connect to Wi-Fi
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid.c_str(), pass.c_str());
    Serial.println("Hotspot Disabled, Connecting to WiFi...");
    //    esp_wifi_set_ps(WIFI_PS_NONE);
  }
}

void Lorareceive() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {

    String received = "";

    while (LoRa.available()) {
      received += (char)LoRa.read();
    }

    Serial.println("Received: " + received);
    Serial.print("RSSI: ");
    Serial.println(LoRa.packetRssi());
    Serial.print("SNR: ");
    Serial.println(LoRa.packetSnr());

    LoRa.receive();  // Ensure stay in RX
  }

  // Health check every 15 sec
  if (millis() - healthTimer > 15000) {
    healthTimer = millis();

    Serial.println("Radio health check");

    LoRa.sleep();
    delay(5);

    LoRa.begin(BAND);
    LoRa.receive();
  }

  delay(1);

}
/*___________________________________________________________END_________________________________________________________________*/
