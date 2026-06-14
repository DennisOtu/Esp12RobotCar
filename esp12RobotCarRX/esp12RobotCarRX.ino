#include <ESP8266WiFi.h>
#include <espnow.h>

const int IN1 = D3; 
const int IN2 = D2;
const int IN3 = D5;
const int IN4 = D7;
const int enA = D4;
const int enB = D1;
//const int engineSpeed = 128;

// Structure example to receive data
// Must match the sender structure
typedef struct struct_message {
  int message;
} struct_message;

// Create a struct_message called myData
struct_message myData;

void Foreward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN3, LOW);
}

void Reverse() {
  digitalWrite(IN2, HIGH);
  digitalWrite(IN1, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void TurnLeft() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);  
}

void TurnRight() {
  digitalWrite(IN2, HIGH);
  digitalWrite(IN1, LOW);
  digitalWrite(IN4, HIGH);
  digitalWrite(IN3, LOW);  
}

// Callback function that will be executed when data is received
void OnDataRecv(uint8_t * mac, uint8_t *incomingData, uint8_t len) {
  memcpy(&myData, incomingData, sizeof(myData));
}
 
void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  // Enable both motors
  digitalWrite(enA, HIGH);
  digitalWrite(enB, HIGH);
  // Initialize Serial Monitor
  Serial.begin(115200);
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);
  // Init ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(OnDataRecv);
}

void loop() {
  Serial.println(myData.message);

 // Foreward
  if (myData.message == 1) {
    Foreward();    
  }
  // Reverse
  if (myData.message == 2) {
    Reverse();
  } 
  // Turn Left
  if (myData.message == 3) {
    TurnLeft();
  }
  // Turn Right
  if (myData.message == 4) {
    TurnRight();
  }
  // Do nothing
  if (myData.message == 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
  delay(10);
}


