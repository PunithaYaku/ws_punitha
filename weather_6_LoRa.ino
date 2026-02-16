/* Aigrow Climate Sensor code*/
/*OLED Support I2C*/
/*All three sensor calibration via AiGROW portal*/
/*---------------------------------------------------------*/

//#include <Wire.h> // i2c library
//#include <DS18B20.h> //Ds18b20 temperature Sensor library
//#include "Adafruit_SHT31.h"  // SHT30 sensor library
//#include "SparkFun_SCD4x_Arduino_Library.h" // SCD41 Co2 sensor
//#include "Adafruit_VEML7700.h" // LUX sensor
#include "SPIFFS.h" // esp flash library
#include <ArduinoJson.h>
#include <Arduino.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <PubSubClient.h>
#include <esp_heap_caps.h>
#include <esp_system.h>
#include <SPI.h>
#include <LoRa.h>

/*below Libraries use for Wifi communication and captive web*/

#include <DNSServer.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include "ESPAsyncWebServer.h"
#include <WiFiUdp.h>

/*below libraries use for Network security */

#include <AESLib.h>
#include <base64.h>
#include <WiFiClientSecure.h>
#include <ArduinoBearSSL.h>


#include <ModbusMaster.h>
#include <Preferences.h>
#include <time.h>

// Create ModbusMaster instances
HardwareSerial WindSerial(2);
ModbusMaster WindNode;

// Rain sensor: UART1 (RX=21, TX=22), enable pin=23
HardwareSerial RainSerial(1);
ModbusMaster RainNode;

/*OLED*/
//#include <Wire.h>
#include <Adafruit_GFX.h>
//#include <Adafruit_SSD1306.h>

#include <Ticker.h>
//#include <esp_task_wdt.h>

/*Definisions*/

#define LEDGREEN 18
#define LEDBLUE 25
#define LEDRED 26
#define buttonPin 27
#define enable485 19
#define temperatureID 18
#define HumidityID 7
#define LuxID 9
#define SHTtempID 6
#define Co2ID 8
#define maxStruckTime 30
#define Hardware_Version "2.0"
#define Software_Version "1.2"
#define Node_Version "2.0"
#define Char_Size "30"
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SS    5
#define RST   14
#define DIO0  26
#define BAND  433E6

#define RXD2 16
#define TXD2 17

// === RS485 manual bus for rain sensor (Serial1) ===
#define RXD1 21
#define TXD1 22
#define MAX485_DE_RE 23  // DE+RE control for rain sensor

String hardwareVersion = Hardware_Version;
String softwareVersion = Software_Version;
String nodeVersion = Node_Version;
String charLimit = Char_Size;


uint8_t slaveMAC[] = {0xE0, 0xE2, 0xE6, 0x3B, 0x9B, 0x30};
/*initializations*/

//Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
//Adafruit_SHT31 SHT31 = Adafruit_SHT31();
//SCD4x Co2Sensor;
//DS18B20 ds(23); // initialize the onewire pin for ds18 sensor
//DS18B20 dsSoil(13);
TaskHandle_t Task0Handle, Task1Handle; // initialize the task handlers
//Adafruit_VEML7700 luxSens = Adafruit_VEML7700();
DNSServer dnsServer; // Create AsyncWebServer object on port 80
AsyncWebServer server(80);
AESLib aesLib;
WiFiClientSecure clients;
WiFiClient wiFiClient;
PubSubClient clientm(wiFiClient);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000);
const size_t iniMemorySize = 12000;
StaticJsonDocument<iniMemorySize> docx;//(iniMemorySize);  //api 60 KB
Preferences prefs;

/*variables*/

float SHTtemperature = 0; // SHT sensor temperature readings
float Humidity = 0; //Humidity readings
float temperatureDS = 0; // Temperature readings
float soilTemperature = 0; // Temperature readings
float co2 = 0; // Co2 readings
float Lux; // LUX readings
float humidityBuff[10]; //  Humidity raw data
float Calib_slop = 1;
float Calib_intercept = 0;
float HumidityONLINE = 0; //Humidity readings standalone
float temperatureDSONLINE = 0; // Temperature readings standalone
float co2ONLINE = 0; // Co2 readings standalone
float LuxONLINE; // LUX standalone
float luxCorFact[] = {0.75, 0.64, 0.61, 0.57, 0.55, 0.50, 0.48, 0.45, 0.40, 0.37, 0.35, 0.32, 0.28, 0.25, 0.20};
float calibLux = 1; //Lux Calibration
float calibTemp = 1; //Lux Calibration
float calibLuxOffset = 0; //Lux Calibration
float calibTempOffset = 0; //Lux Calibration
float calibTime = 1; //Lux Calibration
float Co2Offset = 0; //Lux Calibration
float soilTempDSONLINE = 0; // Temperature readings standalone
float rain_rate = 0;
//float precipitation = 0;
//float wind_direction = 0;
//float wind_speed = 0;
float wind_speed = 0.0;
float wind_dir = 0.0;
float rainValue = 0;
uint16_t rain_raw = 0;

//bool weatherDataFail = false;

uint8_t mac[6]; // save the device mac address here
unsigned long previousMillis = 0;
unsigned long previousMilli485 = 0;
unsigned long previousMilliMQTT = 0;
unsigned long previousMillilocal = 0;
unsigned long previousMilliEspnow = 0;
unsigned long previousMilliCo2 = 0;
unsigned long previousMilliRH = 0;
unsigned long mqttLocalMills = 0;
unsigned long previousMilliOLED1 = 0;
unsigned long lastSoilReq = 0;
unsigned long healthTimer = 0;
//unsigned long rainPeriodSeconds = 5; // Fixed 5-second period for rain rate
//int dipstatus = 0; // dip switch value
int SensorID = 0; // sensor address between 1 - 4
int WifiReconectCount = 0; //take a count of reconnection
int brokerPort = 0;
int Mqttcontrycount = 0;
int apicallcount = 0;
int testcounter = 0;
int numStored = 0;
int intervalMqttPublish = 3000;
int intervalMqttlocal = 5000;
int intervalEspnow = 6000;
int lastButtonState = 1;
int MQTT_STATUS = 0;
char deviceName[15]; // device name
char sensorBuffer[8];

bool dataReadyToSend = 0; //when 485 data ready to send
bool wifiConnection = false; // to check the wifi connection
bool apMode = false; // use to establish the sensor access point
bool standAlongMode = true;  // use to change the communication status between wifi and rs485
bool printApi = true;
bool ComingWelcomeMsg = true;
bool apiCalled = false;
bool getInIApi = false;
bool connec_ok = false;
bool apModebegin = false;
bool mqttPublished = false;
bool mqttconError = false ;
bool RS485LineOn  = false;
bool creatAP = false;
bool wiFiMode = false;
bool mqttRequest = false;
bool checkFlageOnce = false;
bool debugall = true;
bool debugdefault = true;
bool debugmulti = true;
bool debugstan = true;
bool sensorDataDebug = true;
bool mqttdebug = true;
bool checkHTMLdata = false;
bool OTP = true;
bool MSmode = false;
bool apStarted = false;
bool luxAvailable = false;
bool readSensorsFlage = true;
bool humidityComplete = false;
bool OLEDSHIFT = false;
bool resetRainGaugeFlag = false;
bool weatherDataFail = false;
bool lowHeap = false;
bool espNowReady = false;
bool wifiResult = false;
bool wifiLoopConnection = false;


String modeI;
String sensorNum ;
String topic = "";
String listeningTopic = "";
String key = "";
String farmTopic = "";
String farmKey = "";
String Username = "";
String Password = "";
String welcomeMsg = "";
String node_id = "0";
String current_node_id = "0";
String greenhouse_id = "0";
String nodetype_id = "0";
String start_time = "";
String receivedSerialData = "";
String ApCheck = "0";
String apname2;
String weatherID = "W1M";
String currentDateWeather;
String lastResetDate;

String ssid = "honor1"; //variable to save the values from HTML
String pass = "12345678";


const char* ssidPath = "/ssid.txt"; // File paths to save input values permanently
const char* passPath = "/pass.txt";
const char* modePath = "/mode.txt";
const char* sensorPath = "/sensorPath.txt";
const char* host = "portal.aigrow.lk";
const char* apCheckpath = "/sensorPath.txt";
const char* local_mqtt_client_id = "RainGaugeLocalPublisher";
const char* mqtt_server = "portal.aigrow.lk";
const int mqtt_port = 1883;
//const char* local_mqtt_topic = "weather/local/rainfall";
String local_mqtt_topic = "weather/local/rainfall"; // New local topic

uint8_t  mqttSensorDataPublishCounter = 0;

const long intervaltask1 = 10000;
const long intervaltask2 = 2000;
const long interval485 = 2000;
const long interval = 5000;  //
const int  httpsPort = 12000;
const long intervalC02 = 4000;  //
const long intervalRH = 6000;  //
const long intervalOLED = 2000;  //
const long intervalOLED1 = 4000;  //
const unsigned long mqttConnectInterval = 5000UL;
const unsigned long SOIL_INTERVAL = 10000;
float previousValueWD = 0;
float lastRainRate = 0.0;
const int rainPeriodSeconds = 60;
String brokerHost = "";

const char* test_root_ca = \
                           "-----BEGIN CERTIFICATE-----\n" \
                           "MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF\n" \
                           "ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6\n" \
                           "b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL\n" \
                           "MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv\n" \
                           "b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj\n" \
                           "ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM\n" \
                           "9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw\n" \
                           "IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6\n" \
                           "VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L\n" \
                           "93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm\n" \
                           "jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC\n" \
                           "AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA\n" \
                           "A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI\n" \
                           "U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs\n" \
                           "N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv\n" \
                           "o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU\n" \
                           "5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy\n" \
                           "rqXRfboQnoZsG4q5WTP468SQvvG5\n" \
                           "-----END CERTIFICATE-----\n";

IPAddress localIP;
//IPAddress localIP(192, 168, 1, 200); // hardcoded
IPAddress localGateway;
//IPAddress localGateway(192, 168, 1, 1); //hardcoded
IPAddress Subnet;
//IPAddress subnet(255, 255, 0, 0);
IPAddress Dns;

hw_timer_t* Timer0_Cfg = NULL;
uint8_t tasck1StruckCount, tasck2StruckCount, apModeCount;

void IRAM_ATTR Timer0_ISR() {
  tasck1StruckCount++;
  tasck2StruckCount++;
  apModeCount++;
  //Serial.println("Struck Count: " + String(tasck1StruckCount) + "," + String(tasck2StruckCount));
  if (tasck1StruckCount > maxStruckTime || tasck2StruckCount > maxStruckTime) {
    Serial.println("___Hey buddy I'm struck :( ");
    ESP.restart();
  }
}



/*________________________________________________________*/

void setup() {
  Begings(); /* setup the code*/
  start_time = getTime();
  SPIinitiate();
  delay(1000);
  StandAlongCheck(); /* check the Button status to switch between re485 and wifi*/
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(2));
}
/*_________________________Core 0_________________________*/

void taskCore0(void *parameter) {
  while (1) {
    establishTheStandAloneMode(); /*  work in standalong mode (MQTT) */
    tasck2StruckCount = 0;
    vTaskDelay(pdMS_TO_TICKS(2));
  }
}

/*_________________________Core 1_________________________*/

void taskCore1(void *parameter) {
  while (1) {
    getWeatherData();
    Lorareceive();
    tasck1StruckCount = 0;
    vTaskDelay(pdMS_TO_TICKS(2));

  }
}

/*__________________________END____________________________*/
