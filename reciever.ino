
#include <WiFi.h>
#include <esp_now.h>

//reciever MAC address
uint8_t broadcastAddress[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

int xPIN = 13;
int yPIN = 12;

// Structure example to send data
// Must match the receiver structure
typedef struct struct_message {
  int v1;
  int v2;
} struct_message;

// Create a struct_message called myData
struct_message myData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
 
void setup() {
  // Init Serial Monitor
  Serial.begin(9600);

  pinMode(xPIN, INPUT);
  pinMode(yPIN, INPUT);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}
 
void loop() {
  int xAxis = analogRead(xPIN);
  int yAxis = analogRead(yPIN);

  xAxis = 255*(xAxis-1945)/1945;
  yAxis = 255*(yAxis-1945)/1945;

  xAxis = (xAxis > 255) ? 255 : xAxis;
  yAxis = (yAxis > 255) ? 255 : yAxis;

  int m1 = xAxis - yAxis;
  int m2 = xAxis + yAxis;

  // Set values to send
  myData.v1 = m1;
  myData.v2 = m2;

  Serial.print("xAxis: ");
  Serial.print(xAxis);
  Serial.print(", yAxis: ");
  Serial.print(yAxis);
  Serial.print(", m1: ");
  Serial.print(m1);
  Serial.print(", m2: ");
  Serial.println(m2);
  
  // // Send message via ESP-NOW
  // esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  // if (result == ESP_OK) {
  //   Serial.println("Sent with success");
  // }
  // else {
  //   Serial.println("Error sending the data");
  // }
  delay(500);
}