#include "secrets.h"
#include "SparkFun_SGP30_Arduino_Library.h"  // Click here to get the library: http://librarymanager/All#SparkFun_SGP30
#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels
#include <WiFi.h>
#include <ArduinoMqttClient.h>


const char *ssid = SECRET_WIFI_SSID;
const char *password = SECRET_WIFI_PASS;
const char broker[] = "broker.freemqtt.com";
int port = 1883;
const char *brokerUser = "freemqtt";
const char *brokerPass = "public";
const char *topic = "jindra/sgp30";

SGP30 mySensor;  //create an object of the SGP30 class
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int counter = 0;
WiFiClient wifiClient;
MqttClient mqttClient(wifiClient);


void setup() {
  Serial.begin(9600);
  Wire.begin(SDA, SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  // Address 0x3D
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }
  delay(2000);
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0, 30);
  // Display static text
  display.println("AHOJ! :)");
  display.display();
  delay(100);

  //Initialize sensor
  if (mySensor.begin() == false) {
    Serial.println("No SGP30 Detected. Check connections.");
    while (1);
  }
  //Initializes sensor for air quality readings
  //measureAirQuality should be called in one second increments after a call to initAirQuality
  mySensor.initAirQuality();

  Serial.println();
  Serial.println("******************************************************");
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  Serial.print("Attempting to connect to the MQTT broker: ");
  Serial.println(broker);
  mqttClient.setUsernamePassword(brokerUser, brokerPass);
  if (!mqttClient.connect(broker, port)) {
    Serial.print("MQTT connection failed! Error code = ");
    Serial.println(mqttClient.connectError());

    while (1);
  }

  Serial.println("You're connected to the MQTT broker!");
  Serial.println();

  // mqttClient.beginMessage(topic);
  // mqttClient.print("hello ");
  // mqttClient.endMessage();

}

void loop() {
  //First fifteen readings will be
  //CO2: 400 ppm  TVOC: 0 ppb
  delay(1000);  //Wait 1 second
  counter++;

  //measure CO2 and TVOC levels
  mySensor.measureAirQuality();
  Serial.print("CO2: ");
  Serial.print(mySensor.CO2);
  Serial.print(" ppm\tTVOC: ");
  Serial.print(mySensor.TVOC);
  Serial.println(" ppb");

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("CO2");
  display.setTextSize(3);
  display.println(mySensor.CO2);
  display.setTextSize(1);
  display.println("TVOC");
  display.setTextSize(3);
  display.println(mySensor.TVOC);
  display.display();

  //Send messages to MQTT
  if (counter % 60 == 0) {
    mqttClient.beginMessage(String(topic) + "/co2");
    mqttClient.print(mySensor.CO2);
    mqttClient.endMessage();

    mqttClient.beginMessage(String(topic) + "/tvoc");
    mqttClient.print(mySensor.TVOC);
    mqttClient.endMessage();
  }
}