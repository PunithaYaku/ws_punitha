

//void initOLED() {
//
//  Wire.begin();
//
//  // Initialize the OLED display
//  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
//    Serial.println(F("SSD1306 allocation failed"));
//  }
//  else {
//    Serial.println("SSD1306 Successs");
//    display.clearDisplay();
//    display.setTextSize(2); // Text size
//    display.setTextColor(WHITE); // Text color
//    display.setCursor(30, 30); // Set text position
//    display.println("AiGROW");
//    display.display();disconnectMQTT
//  }
//
//}

//bool OLEDSHIFTREADY = false;

//void sendDataToDisplay() {
//  unsigned long currentOLED1 = millis();
//  if (!apStarted && currentOLED1 - previousMilliOLED >= intervalOLED) {
//    previousMilliOLED1 = currentOLED1;
//    //    Serial.println(" == OLE ACTIVE ==");
//    display.clearDisplay();
//    display.setTextSize(2); // Text size
//    display.setTextColor(WHITE); // Text color
//    display.setCursor(3, 10); // Set text position
//    display.print("RH : ");
//    display.println(HumidityONLINE);
//    display.setCursor(3, 40); // Set text position
//    display.print("TM : ");
//    display.println(temperatureDSONLINE);
//    display.display();
//    OLEDSHIFTREADY = true;
//  }
  //  unsigned long currentOLED2 = millis();
  //  if (currentOLED2 - previousMilliOLED1 >= intervalOLED1 && OLEDSHIFTREADY) {
  //    previousMilliOLED1 = currentOLED2;
  //    OLEDSHIFT = true;
  //    OLEDSHIFTREADY = false;
  //  }
  //  if (OLEDSHIFT) {
  //    //    Serial.println(" == OLE ACTIVE ==");
  //    display.clearDisplay();
  //    display.setTextSize(2); // Text size
  //    display.setTextColor(WHITE); // Text color
  //    display.setCursor(3, 10); // Set text position
  //    display.print("ST : ");
  //    display.println(soilTempDSONLINE);
  //    display.setCursor(3, 40); // Set text position
  //    display.print("Lu : ");
  //    display.println(Lux);
  //    display.display();
  //    OLEDSHIFT = false;
  //  }

//}

//void displaywifiStatus() {
//
//  display.clearDisplay();
//  display.setTextSize(2); // Text size
//  display.setTextColor(WHITE); // Text color
//  display.setCursor(40, 10); // Set text position
//  display.println("WiFi");
//  display.setTextSize(1); // Text size
//  display.setTextColor(WHITE); // Text color
//  display.setCursor(3, 40); // Set text position
//  display.println(apname2);
//  display.display();
//}
/*___________________________________END_____________________________________-*/
