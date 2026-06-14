#include <ESP8266WiFi.h>
#include <espnow.h>

const int fwdBtn = D3;
const int rvrsBtn = D2;
const int leftBtn = D5;
const int rightBtn = D6;

int fwdBtnState;
int rvrsBtnState;
int leftBtnState;
int rightBtnState;

// REPLACE WITH RECEIVER MAC Address
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// Structure example to send data
// Must match the receiver structure
typedef struct struct_message {
  int message;
} struct_message;

// Create a struct_message called myData
struct_message myData;

unsigned long lastTime = 0;  
unsigned long timerDelay = 2000;  // send readings timer

// Callback when data is sent
/*void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus) {
  Serial.print("Last Packet Send Status: ");
  if (sendStatus == 0){
    Serial.println("Delivery success");
  }
  else{
    Serial.println("Delivery fail");
  }
}*/
 
void setup() {
  pinMode(fwdBtn, INPUT_PULLUP);
  pinMode(rvrsBtn, INPUT_PULLUP);
  pinMode(leftBtn, INPUT_PULLUP);
  pinMode(rightBtn, INPUT_PULLUP);

  // Init Serial Monitor
  Serial.begin(115200);
 
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for Send CB to
  // get the status of Trasnmitted packet
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  //esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  esp_now_add_peer(broadcastAddress, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);

}
 
void loop() {
  /*if ((millis() - lastTime) > timerDelay) {
    // Set values to send
    myData.message = 1111;

    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));

    lastTime = millis();
  }*/

  while (digitalRead(fwdBtn) == LOW) {
    myData.message = 1;
    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    Serial.println(myData.message);
    delay(10);

    while (digitalRead(leftBtn) == LOW) {
      myData.message = 5;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }

    while (digitalRead(rightBtn) == LOW) {
      myData.message = 6;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }
  } 

  while (digitalRead(rvrsBtn) == LOW) {
    myData.message = 2;
    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    Serial.println(myData.message);
    delay(10);

    while (digitalRead(leftBtn) == LOW) {
      myData.message = 7;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }

    while (digitalRead(rightBtn) == LOW) {
      myData.message = 8;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }
  } 

  while (digitalRead(leftBtn) == LOW) {
    myData.message = 3;
    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    Serial.println(myData.message);
    delay(10);

    while (digitalRead(fwdBtn) == LOW) {
      myData.message = 5;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }

    while (digitalRead(rvrsBtn) == LOW) {
      myData.message = 7;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }   
  }

  while (digitalRead(rightBtn) == LOW) {
    myData.message = 4;
    // Send message via ESP-NOW
    esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
    Serial.println(myData.message);
    delay(10);

    while (digitalRead(fwdBtn) == LOW) {
      myData.message = 6;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }

    while (digitalRead(rvrsBtn) == LOW) {
      myData.message = 8;
      // Send message via ESP-NOW
      esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
      Serial.println(myData.message);
      delay(10);   
    }
  }

  myData.message = 0;
  // Send message via ESP-NOW
  esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
  Serial.println("no button pressed");
  delay(10);  
}

