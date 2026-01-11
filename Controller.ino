// Controller code for WiFi RC Car
// Reads joystick input and sends motor commands to ESP32 car via HTTP


#include <WiFiS3.h>  
#include <ArduinoHttpClient.h>  
#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>

#define JOYS_VRX_DIO A0 
#define JOYS_VRY_DIO A1
#define JOYS_SW_DIO 2

const char* ssid = "YOUR_ESP32_SSID";  // Replace with your ESP32's access point name
const char* password = "YOUR_PASSWORD";  // Replace with your password

ArduinoLEDMatrix matrix;

uint8_t frame[8][12];

WiFiClient wifiClient;
HttpClient httpClient(wifiClient, "192.168.4.1", 80); //default IP

void setup() {
  Serial.begin(9600);
  pinMode(JOYS_SW_DIO, INPUT_PULLUP);
  digitalWrite(JOYS_SW_DIO, HIGH);
  matrix.begin();
  
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Soft AP");
}

void clearFrame() {
  for (int row = 0; row < 8; row++) {
    for (int col = 0; col < 12; col++) {
      frame[row][col] = 0;
    }
  }
}


void loop() {

  float xValue = analogRead(JOYS_VRX_DIO);
  float yValue = analogRead(JOYS_VRY_DIO);
  
  

  xValue = 255*(xValue-512)/512;
  yValue = 255*(yValue-512)/512;

  int v1 = (int)(xValue-yValue);
  int v2 = (int)(xValue+yValue);

  Serial.print("X axis: ");
  Serial.println(v1);
  
  Serial.print("Y axis: ");
  Serial.println(v2);
  

  clearFrame();
  //player();
  matrix.renderBitmap(frame, 8, 12);

  
 if (WiFi.status() == WL_CONNECTED) {
    //URL with values
  
    String url1 = "/drive?slider1=" + String(v1) + "&slider2=" + String(v2);
    
    Serial.println("Requesting: " + url1);
   
    
    httpClient.get(url1); 
    int httpCode = httpClient.responseStatusCode();
    
    Serial.print("HTTP Response Code: ");
    Serial.println(httpCode);
    
    if (httpCode > 0) {
        String payload = httpClient.responseBody();
        Serial.println("Server Response: " + payload);
    } else {
        Serial.println("Error on HTTP request");
    }
  }
  
}
