#include "BluetoothSerial.h"
#include "WiFi.h"
#include <WiFiClient.h>
#define LED_BUILTIN 2

const char *ssid = "NOS-BC16"; //mudar para "tekdei"
const char *password = "7VSMQW29"; //mudar para "#T3kD3i#"
const char *serverIP = "192.168.1.180"; //mudar para o ip adress do tekdei
const int serverPort = 9999;

BluetoothSerial SerialBT;

const byte MAX_STRING_LEN = 40;
char inputString[MAX_STRING_LEN];
byte strLen = 0;

boolean processSerial() {
  while (SerialBT.available()) {
    char inChar = (char)SerialBT.read();

    // We are done receiving the string if we received a return (or line feed)
    if (inChar == '\n' || inChar == '\r') {
      return true;
    }

    // Add it to the inputString if we have room
    if (strLen < (MAX_STRING_LEN - 1)) {
      inputString[strLen++] = inChar;
      inputString[strLen] = '\0';
    }
  }
  return false;
}

void setup() {
  delay(5000);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  
  if (!SerialBT.begin("comcs2324m1ag10")) {
    Serial.println("An error occurred");
  } else {
    Serial.println("Bluetooth has been initialized");
  }
  Serial.println("Bluetooth has started");

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi");
}

void loop() {
  if (SerialBT.available()) {
    if (processSerial()) {
      Serial.println(inputString);

      if (strcmp(inputString, "on") == 0 || strcmp(inputString, "ON") == 0 || strcmp(inputString, "On") == 0) {
        digitalWrite(LED_BUILTIN, HIGH);
        SerialBT.println("The led has been turned ON");
        sendLedStatusToServer("on");
  
      } else if (strcmp(inputString, "off") == 0 || strcmp(inputString, "OFF") == 0 || strcmp(inputString, "Off") == 0) {
        digitalWrite(LED_BUILTIN, LOW);
        SerialBT.println("The led has been turned OFF");
        sendLedStatusToServer("off");
      }

      // Clear the inputString
      inputString[0] = '\0';
      strLen = 0;
    }
  }
}

void sendLedStatusToServer(const char* status) {
  WiFiClient client;
  
  if (client.connect(serverIP, serverPort)) {
    client.println(status);
    client.stop();
  } else {
    Serial.println("Unable to connect to server");
  }
}

