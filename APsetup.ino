//
//class CaptiveRequestHandler : public AsyncWebHandler {
//  public:
//    CaptiveRequestHandler() {}
//    virtual ~CaptiveRequestHandler() {}
//
//    bool canHandle(AsyncWebServerRequest *request) {
//      return true; // Capture all requests
//    }
//
//    void handleRequest(AsyncWebServerRequest *request) {
//      File file = SPIFFS.open("/wifimanager.html", "r");
//      if (!file) {
//        Serial.println("Failed to open HTML file");
//        request->send(500, "text/plain", "Internal Server Error");
//        return;
//      }
//
//      // Read file content into a string
//      String htmlContent;
//      while (file.available()) {
//        htmlContent += (char)file.read();
//      }
//      file.close();
//
//      // Send the HTML page
//      request->send(200, "text/html", htmlContent);
//    }
//};
//
//
//void createAP() {
//  apModebegin = true;
//  Serial.println("Setting AP (Access Point)...");
//
//  // Initialize SPIFFS for file serving
//  if (!SPIFFS.begin(true)) {
//    Serial.println("Failed to mount SPIFFS");
//    return;
//  }
//
//  // Set up ESP32 as an Access Point
//  String apname = "Weather-Station" ;
//  WiFi.softAP(apname.c_str(), NULL);
//  apname2 = apname;
//  IPAddress IP = WiFi.softAPIP();
//  Serial.print("AP IP address: ");
//  Serial.println(IP);
//
//  // Serve the Wi-Fi manager page
//  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
//    request->send(SPIFFS, "/wifimanager.html", "text/html");
//    Serial.println("Client Connected");
//  });
//
//  server.serveStatic("/", SPIFFS, "/");
//
//  // Handle Wi-Fi credentials from the HTML page
//  server.on("/save-wifi", HTTP_POST, [](AsyncWebServerRequest * request) {},
//  NULL,
//  [](AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total) {
//    StaticJsonDocument<200> doc;
//    DeserializationError error = deserializeJson(doc, data);
//
//    if (error) {
//      request->send(400, "text/plain", "JSON Parse Failed");
//      return;
//    }
//
//    // Extract values from the JSON payload
//    if (doc.containsKey("ssid")) {
//      ssid = doc["ssid"].as<String>();
//      pass = doc["pass"].as<String>();
//      writeFile(SPIFFS, ssidPath, ssid.c_str());
//      writeFile(SPIFFS, passPath, pass.c_str());
//      checkHTMLdata = true;
//    }
//    if (doc.containsKey("mode")) {
//      modeI = doc["mode"].as<String>();
//      writeFile(SPIFFS, modePath, modeI.c_str());
//      checkHTMLdata = true;
//    }
//    if (doc.containsKey("sensor")) {
//      sensorNum = doc.containsKey("sensor") ? doc["sensor"].as<String>() : "N/A";
//      writeFile(SPIFFS, sensorPath, sensorNum.c_str());
//      checkHTMLdata = true;
//    }
//
//    Serial.println("Received Wi-Fi Credentials:");
//    Serial.println("SSID: " + ssid);
//    Serial.println("Password: " + pass);
//    Serial.println("Mode: " + modeI);
//    Serial.println("Sensor: " + sensorNum);
//    Serial.println("--------------------------------");
//    checkHTMLdata = true;
//    // Respond to client before restarting
//    request->send(SPIFFS, "/msg.html", "text/html");
//
////    delay(3000);
//    ESP.restart();
//  });
//
//  // Start Captive Portal
//  Serial.println("Starting DNS Server...");
//  dnsServer.start(53, "*", WiFi.softAPIP());
//  server.addHandler(new CaptiveRequestHandler()).setFilter(ON_AP_FILTER);
//
//  // Start the Async Web Server
//  server.begin();
//  Serial.println("ESP32 AP Mode Ready!");
//  apMode = false;
//}

// Add these includes if not present

class CaptiveRequestHandler : public AsyncWebHandler {
  public:
    CaptiveRequestHandler() {}
    virtual ~CaptiveRequestHandler() {}

    bool canHandle(AsyncWebServerRequest *request) {
      // Handle all requests not explicitly defined
      return true;  // Revert to true for broader capture; specific handlers will override
    }

    void handleRequest(AsyncWebServerRequest *request) {
      Serial.printf("Captive handler for URL: %s\n", request->url().c_str());
      // Redirect to the main page instead of serving directly
      request->redirect("/");
    }
};

Ticker restartTimer;

void scheduleRestart() {
  ESP.restart();
}

void createAP() {
  apModebegin = true;
  Serial.println("Setting AP (Access Point)...");

  if (!SPIFFS.begin(true)) {
    Serial.println("Failed to mount SPIFFS");
    return;
  }

  String apname = "Weather-Station";
  WiFi.softAP(apname.c_str(), NULL);
  apname2 = apname;
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  // Main page handler
  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
    Serial.println("Serving /wifimanager.html");
    request->send(SPIFFS, "/wifimanager.html", "text/html");
  });

  // Probe handlers - Redirect or serve HTML to trigger captive portal
  server.on("/generate_204", HTTP_GET, [](AsyncWebServerRequest * request) {
    Serial.println("Android/Windows probe: /generate_204");
    request->redirect("/");  // Redirect to trigger captive
  });

  server.on("/hotspot-detect.html", HTTP_GET, [](AsyncWebServerRequest * request) {
    Serial.println("Apple probe: /hotspot-detect.html");
    request->send(SPIFFS, "/wifimanager.html", "text/html");  // Serve directly
  });

  // Additional common probes (for Windows/Microsoft)
  server.on("/ncsi.txt", HTTP_GET, [](AsyncWebServerRequest * request) {
    Serial.println("Windows probe: /ncsi.txt");
    request->redirect("/");
  });

  server.on("/connecttest.txt", HTTP_GET, [](AsyncWebServerRequest * request) {
    Serial.println("Windows probe: /connecttest.txt");
    request->redirect("/");
  });

  // Static file serving (for JS/CSS if any in your HTML)
  server.serveStatic("/", SPIFFS, "/");

  // Save handler (unchanged, but ensure no blocking)
  server.on("/save-wifi", HTTP_POST, [](AsyncWebServerRequest * request) {},
  NULL,
  [](AsyncWebServerRequest * request, uint8_t *data, size_t len, size_t index, size_t total) {
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, data);

    if (error) {
      request->send(400, "text/plain", "JSON Parse Failed");
      return;
    }

    // Extract and save credentials (your code here)
    if (doc.containsKey("ssid")) {
      ssid = doc["ssid"].as<String>();
      pass = doc["pass"].as<String>();
      writeFile(SPIFFS, ssidPath, ssid.c_str());
      writeFile(SPIFFS, passPath, pass.c_str());
      checkHTMLdata = true;
    }
   if (doc.containsKey("mode")) {
      modeI = doc["mode"].as<String>();
      writeFile(SPIFFS, modePath, modeI.c_str());
      checkHTMLdata = true;
    }
    // ... (rest unchanged)

    Serial.println("Received Wi-Fi Credentials...");
    // ...

    request->send(SPIFFS, "/msg.html", "text/html");
    restartTimer.once(3, scheduleRestart);  // Schedule restart after 3s
  });

  Serial.println("Starting DNS Server...");
  dnsServer.start(53, "*", WiFi.softAPIP());

  // Add captive handler last (it will catch any unmatched URLs)
  server.addHandler(new CaptiveRequestHandler()).setFilter(ON_AP_FILTER);

  server.begin();
  Serial.println("ESP32 AP Mode Ready!");
  apMode = false;
}

// In your loop() function, add this if not already present:
//void loop() {
//  dnsServer.processNextRequest();  // Essential for DNS redirection
//  // Other loop code...
//}
