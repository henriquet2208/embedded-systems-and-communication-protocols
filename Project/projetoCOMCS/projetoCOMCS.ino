#include <WiFi.h>
#include <WiFiUdp.h>
#include "DHT.h"
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 18
#define DHTTYPE DHT11
#define SERVICE_UUID "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define MSG_BUFFER_SIZE (50)
#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 16
#define LCD_ROWS 2

DHT dht(DHTPIN, DHTTYPE);
unsigned long lastTemperaturePrintTime = 0;
unsigned long lastHumidityPrintTime = 0;
unsigned long lastTemperaturePrintTime_ble = 0;
unsigned long lastHumidityPrintTime_ble = 0;

char acknowledgmentBuffer[10];

const char *ssid = "wifi";
const char *pwd = "password";

const char *udpAddress = "10.4.45.52";  //Change the ADRESS
const int udpPort = 9999;
WiFiUDP udp;

//---- MQTT Broker settings
const char *mqtt_server = ""; //MQTT server URL

const char *mqtt_username = "username";    //replace with your broker id
const char *mqtt_password = "password";  //replace with your broker password
const int mqtt_port = 8883;

WiFiClientSecure espClient;
PubSubClient client(espClient);

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

BLEServer *pServer = NULL;
BLEService *pService = NULL;
BLECharacteristic *pCharacteristic = NULL;
bool deviceConnected = false;
bool oldDeviceConnected = false;
uint32_t value = 0;

unsigned long lastMsg = 0;

int qosLevel;
int clientId;
int o;
int i;
int m;
int qos_sent;

char msg[MSG_BUFFER_SIZE];
char st[50];
char data2[100];
int value1 = 0;

static const char *root_ca PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)EOF";

float lastSentTemperature = 0;
float lastSentHumidity = 0;
bool isConnectedToServer = false;

void sendQoSToUDPServer(int &qosLevel) {
  if (qos_sent) {
    return;
  }

  Serial.println("Enter QoS level (0 or 1) in the Serial Monitor:");

  while (!Serial.available()) {
    delay(100);
  }

  String userInput = Serial.readStringUntil('\n');
  if (userInput.equals("QoS 0") || userInput.equals("qos 0")) {
    qosLevel = 0;
    lcd.setCursor(0, 0);
    lcd.print("QoS 0");
  } else if (userInput.equals("QoS 1") || userInput.equals("qos 1")) {
    qosLevel = 1;
    lcd.setCursor(0, 0);
    lcd.print("QoS 1");
  }

  char buffer[50];
  snprintf(buffer, sizeof(buffer), "Starting QoS %d", qosLevel);

  // Ensure qosLevel is within the valid range (0 or 1)
  qosLevel = (qosLevel != 0) ? 1 : 0;

  udp.beginPacket(udpAddress, udpPort);
  udp.write(reinterpret_cast<const uint8_t *>(buffer), strlen(buffer));
  udp.write('\0');
  udp.endPacket();

  Serial.println("Data sent to UDP server: " + String(buffer));
  qos_sent = 1;
}

void setup_wifi() {
  Serial.println("Connecting to the WiFi network...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, pwd);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  randomSeed(micros());
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  while (!Serial) delay(1);
  espClient.setCACert(root_ca);
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback); 
}

void setup_BLE() {
  Serial.println("Starting BLE...");

  BLEDevice::init("comcs2324m1ag00");
  pServer = BLEDevice::createServer();
  pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_INDICATE);

  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  BLEDevice::startAdvertising();

  if (pServer->getConnectedCount() == 0) {
    Serial.println("Error: BLE initialization failed because no client was connected.");
  } else if (pServer->getConnectedCount() == 1) {
    Serial.println("Client connected! BLE initialized.");
  }
}

void reconnect() {
  // Loop until we’re reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection…");
    String clientId = "ESP32-G10-";
    clientId += String(random(0xffff), HEX);

    // Attempt to connect
    if (client.connect(clientId.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("connected");
      client.subscribe("/comcs/g10/commands");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

// This void is called every time we have a message from the broker
void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Callback - ");
  Serial.print("Message:");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
    st[i] = (char)payload[i];
  }
  st[length] = '\0';
  if (strcmp(st, "start") == 0) {
    o = 1;
  } else if (strcmp(st, "stop") == 0) {
    o = 0;
  }
  Serial.println("");
}

void setup() {
  delay(2000);
  Serial.begin(9600);
  dht.begin();
  setup_wifi();
  setup_BLE();
  lcd.init();                    
  lcd.backlight();
}

void sendBLENotification(float data, const char *dataType) {
  String message = dataType + String(" = ") + String(data, 2);
  char bleMessage[50];
  message.toCharArray(bleMessage, 50);
  pCharacteristic->setValue(bleMessage);
  pCharacteristic->notify(true);
  Serial.println("BLE Notification sent: " + message);
}

void sendDataToUDPServer(float data, const char *dataType) {
  char buffer[50];
  sprintf(buffer, "%s = %.2f", dataType, data);
  udp.beginPacket(udpAddress, udpPort);
  udp.write(reinterpret_cast<const uint8_t *>(buffer), strlen(buffer));
  udp.endPacket();
  Serial.println("Data sent to UDP server: " + String(buffer));
  if (strcmp(dataType, "Temperatura") == 0) {
    lastSentTemperature = data;
  } else if (strcmp(dataType, "Humidade") == 0) {
    lastSentHumidity = data;
  }
}

void receiveAcknowledgment() {
  unsigned long startTime = millis();
  unsigned long timeout = 6000;  // Tempo limite em milissegundos para aguardar o acknowledge
  bool acknowledgmentReceived = false;

  while (!acknowledgmentReceived && (millis() - startTime < timeout)) {
    if (udp.parsePacket()) {
      int acknowledgmentLength = udp.readBytes(acknowledgmentBuffer, sizeof(acknowledgmentBuffer) - 1);
      acknowledgmentBuffer[acknowledgmentLength] = '\0';
      Serial.println("Received acknowledgment from server: " + String(acknowledgmentBuffer));

      acknowledgmentReceived = true;

      if (strcmp(acknowledgmentBuffer, "ACK") != 0) {
        Serial.println("Error: No acknowledgment received from server within the timeout period.");
        Serial.println("Resending last values...");
        sendDataToUDPServer(lastSentTemperature, "Temperatura");
        sendDataToUDPServer(lastSentHumidity, "Humidade");
      }
    }
    delay(100);
  }

  if (!acknowledgmentReceived) {
    Serial.println("Missing connection with the server.");
  }
}

void publishMessage(const char *topic, String payload, boolean retained) {
  if (client.publish(topic, payload.c_str(), true)) {
    Serial.println("Message publised [" + String(topic) + "]: " + payload);
  }
}

void sendTemperatureHumidity_qos0() {

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  unsigned long currentTime = millis();
  
  if (lastTemperaturePrintTime == 0) {
    lastTemperaturePrintTime = currentTime;
    sendDataToUDPServer(temperature, "Temperatura");
   
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print(" C");
    
    if (o == 1) {
      publishMessage("/comcs/g10/temperature", String(temperature), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(temperature, "Temperatura");
    }
  }

  if (lastHumidityPrintTime == 0) {
    lastHumidityPrintTime = currentTime;
    sendDataToUDPServer(humidity, "Humidade");

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(humidity);
    lcd.print(" %");
    
    if (o == 1) {
      publishMessage("/comcs/g10/humidity", String(humidity), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(humidity, "Humidade");
    }
  }

  if (currentTime - lastTemperaturePrintTime >= 10000) {
    lastTemperaturePrintTime = currentTime;
    sendDataToUDPServer(temperature, "Temperatura");

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print(" C");
  
    if (o == 1) {
      publishMessage("/comcs/g10/temperature", String(temperature), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(temperature, "Temperatura");
    }
  }

  if (currentTime - lastHumidityPrintTime >= 15000) {
    lastHumidityPrintTime = currentTime;
    sendDataToUDPServer(humidity, "Humidade");

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(humidity);
    lcd.print(" %");

    if (o == 1) {
      publishMessage("/comcs/g10/humidity", String(humidity), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(humidity, "Humidade");
    }
  }
}

void sendTemperatureHumidity_qos1() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  unsigned long currentTime = millis();
  
  if (lastTemperaturePrintTime == 0) {
    lastTemperaturePrintTime = currentTime;
    sendDataToUDPServer(temperature, "Temperatura");
    receiveAcknowledgment();
    
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print(" C");
    
    if (o == 1) {
      publishMessage("/comcs/g10/temperature1", String(temperature), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(temperature, "Temperatura");
    }
  }

  if (lastHumidityPrintTime == 0) {

    lastHumidityPrintTime = currentTime;
    sendDataToUDPServer(humidity, "Humidade");
    receiveAcknowledgment();

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(humidity);
    lcd.print(" %");
    
    if (o == 1) {
      publishMessage("/comcs/g10/humidity1", String(humidity), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(humidity, "Humidade");
    }
  }

  if (currentTime - lastTemperaturePrintTime >= 10000) {
    lastTemperaturePrintTime = currentTime;
    sendDataToUDPServer(temperature, "Temperatura");
    receiveAcknowledgment();

    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print(" C");
    
    if (o == 1) {
      publishMessage("/comcs/g10/temperature1", String(temperature), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(temperature, "Temperatura");
    }
  }

  if (currentTime - lastHumidityPrintTime >= 15000) {

    lastHumidityPrintTime = currentTime;
    sendDataToUDPServer(humidity, "Humidade");
    receiveAcknowledgment();

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(humidity);
    lcd.print(" %");
    
    if (o == 1) {
      publishMessage("/comcs/g10/humidity1", String(humidity), true);
    }

    if (pServer->getConnectedCount() == 0) {
      Serial.println("Error: BLE initialization failed because no client was connected.");
    } else if (pServer->getConnectedCount() == 1) {
      sendBLENotification(humidity, "Humidade");
    }
  }
}

void loop() {
  
  if (!qos_sent) {
    sendQoSToUDPServer(qosLevel);
    if (qosLevel == 1) {
      receiveAcknowledgment();
    }
  } else if (qos_sent == 1) {

    if (!client.connected())
    reconnect();
    client.loop();

    if (qosLevel == 1) {
      sendTemperatureHumidity_qos1();
    } else if (qosLevel == 0) {
      sendTemperatureHumidity_qos0();
    }
    delay(1000);
  }
}

