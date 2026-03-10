// Smart Irrigation Monitoring System - Client Node
// This ESP32 code collects sensor data (temperature, humidity, soil moisture, pH)
// and sends it to the server node via WiFi

#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"
// #include <RH_ASK.h>
//  #include <RCSwitch.h>
#include <SPI.h> 

// DHT22 Sensor Configuration
#define DHTPIN 15     // Digital pin where DHT22 is connected
#define DHTTYPE DHT22   // Sensor type

// Soil Moisture Sensor Configuration
const int SOIL_MOISTURE_PIN = 2; 

// pH Sensor Configuration  
const int PH_ANALOG_PIN = 13; 

// WiFi Credentials
const char* ssid = "abcd";
const char* password = "password";

// Server Configuration
const char* serverNameHumi = "http://192.168.4.1/humidity";

// Objects and Variables
DHT dht(DHTPIN, DHTTYPE);
int sensorValue = 0; 
unsigned long int avgValue; 
float b;
int buf[10], temp;
String data;
float h;  // Humidity
float t;  // Temperature in Celsius
float f;  // Temperature in Fahrenheit
float hic; // Heat Index in Celsius
float hif; // Heat Index in Fahrenheit

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  
  // Initialize DHT22 sensor
  dht.begin();
  
  // Initialize RF communication (commented out)
  // rf_driver.init();
  // mySwitch.enableTransmit(0);  
  
  Serial.println("Smart Irrigation Client Node Initialized");
}

void loop() {
  Serial.println("=== Reading Sensor Data ===");
  
  // Read temperature and humidity from DHT22
  h = dht.readHumidity();
  t = dht.readTemperature();
  f = dht.readTemperature(true);

  // Check if sensor readings are valid
  if (isnan(h) || isnan(t) || isnan(f)) {
      Serial.println("Failed to read from DHT sensor!");
      delay(2000);
      return;
    }
    
  // Calculate heat index values
  hif = dht.computeHeatIndex(f, h);
  hic = dht.computeHeatIndex(t, h, false);

  // Read soil moisture sensor
  value = analogRead(SOIL_MOISTURE_PIN);
  value = map(value, 550, 0, 0, 100);  // Map analog reading to percentage
  Serial.print("Soil Moisture: ");
  Serial.print(value);
  Serial.println("%");
  // Read pH sensor (average of 10 readings for stability)
  for(int i = 0; i < 10; i++) { 
    buf[i] = analogRead(PH_ANALOG_PIN);
    delay(100);
  }
  
  // Sort the readings to remove outliers
  for(int i = 0; i < 9; i++) {
    for(int j = i + 1; j < 10; j++) {
      if(buf[i] > buf[j]) {
        temp = buf[i];
        buf[i] = buf[j];
        buf[j] = temp;
      }
    }
  }
  
  // Calculate average of middle 6 readings
  avgValue = 0;
  for(int i = 2; i < 8; i++)
    avgValue += buf[i];
    
  // Convert to pH value
  float pHVol = (float)avgValue * 5.0 / 1024 / 6;
  float phValue = -5.70 * pHVol + 8.65;
  // Prepare data string for transmission
  data = String(h) + " " + String(t) + " " + String(f) + " " + 
         String(t) + " " + String(hic) + " " + String(hif) + "\r " + 
         String(value) + " " + String(phValue);
         
  Serial.print("Prepared data: ");
  Serial.println(data);

  // Connect to WiFi and send data to server
  WiFiClient client;
  const char* host = "192.168.4.1";
  const int httpPort = 80;
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.println("Connecting to WiFi...");
  
  int connectionAttempts = 0;
  while(WiFi.status() != WL_CONNECTED && connectionAttempts < 20) { 
    delay(500);
    Serial.print(".");
    connectionAttempts++;
  }
  
  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFailed to connect to WiFi");
    delay(2000);
    return;
  }
  
  Serial.println("\nConnected to WiFi network!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

 
   
  
  // Connect to server and send data
  if (!client.connect(host, httpPort)) {
    Serial.println("Connection to server failed");
  } else { 
    Serial.println("Connected to server successfully");
    client.println(data);
    Serial.println("Data sent to server");
  }
  
  client.stop();
  delay(2000);  // Wait before next reading

 /*   HTTPClient http;
    String serverPath = "http://192.168.4.1:80/humidity" ;
    http.begin(serverPath.c_str());
          int httpResponseCode = http.GET();
      
      if (httpResponseCode>0) {
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
        String payload = http.getString();
        Serial.println(payload);
      }
      else {
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
      }
      // Free resources
      http.end();

  }
*/
 //client.print(String("GET ") + /

delay (2000);

}