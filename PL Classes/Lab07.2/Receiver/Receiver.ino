#include "driver/gpio.h"
#include "driver/twai.h"
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
BLEServer *pServer = NULL;
BLECharacteristic *pSensorCharacteristic = NULL;
BLECharacteristic *pLedCharacteristic = NULL;
bool deviceConnected = false;
bool oldDeviceConnected = false;
uint32_t value = 0;
const int ledPin = 2; // Use the appropriate GPIO pin for your setup
float temp = 0;

#define SERVICE_UUID "19b10000-e8f2-537e-4f6c-d104768a1214"
#define SENSOR_CHARACTERISTIC_UUID "19b10001-e8f2-537e-4f6c-d104768a1214"
#define LED_CHARACTERISTIC_UUID "19b10002-e8f2-537e-4f6c-d104768a1214"

class MyServerCallbacks : public BLEServerCallbacks
{
    void onConnect(BLEServer *pServer)
    {
        deviceConnected = true;
        value = 0;
    };
    void onDisconnect(BLEServer *pServer)
    {
        deviceConnected = false;
    }
};
class MyCharacteristicCallbacks : public BLECharacteristicCallbacks
{
    void onWrite(BLECharacteristic *pLedCharacteristic)
    {
        String svalue = String(pLedCharacteristic->getValue().c_str());
        Serial.print("Characteristic event, written: ");
        Serial.println(svalue);
        Serial.print("Characteristic event, written: ");
        Serial.println(static_cast<int>(svalue[0])); // Print the integer value 
        //int receivedValue = static_cast<int>(svalue[0]);
          /*if (receivedValue == 1)
          {
            digitalWrite(ledPin, HIGH);
          }
          else
          {
            digitalWrite(ledPin, LOW);
            value = 0;
          }*/
    }
};

void setup() {
  // put your setup code here, to run once:
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(ledPin, OUTPUT);
  delay(5000);

  Serial.begin(9600);

  // Initialize configuration structures using macro initializers
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_5, GPIO_NUM_4, TWAI_MODE_NORMAL);
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  // Install TWAI driver
  if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK) {
    Serial.printf("Driver installed\n");
  } else {
    Serial.printf("Failed to install driver\n");
  }

  // Start TWAI driver
  if (twai_start() == ESP_OK) {
    // Your code to run after starting the TWAI driver goes here
  
    Serial.printf("Driver started\n");
  } else {
    Serial.printf("Failed to start driver\n");
  }

  // Create the BLE Device
    BLEDevice::init("comcs2324cagg10");
    // Create the BLE Server
    pServer = BLEDevice::createServer();
    pServer->setCallbacks(new MyServerCallbacks());
    // Create the BLE Service
    BLEService *pService = pServer->createService(SERVICE_UUID);
    // Create a BLE Characteristic
    pSensorCharacteristic = pService->createCharacteristic(
            SENSOR_CHARACTERISTIC_UUID,
            BLECharacteristic::PROPERTY_READ |
            BLECharacteristic::PROPERTY_WRITE |
            BLECharacteristic::PROPERTY_NOTIFY |
            BLECharacteristic::PROPERTY_INDICATE);

    // Create the ON button Characteristic
    pLedCharacteristic = pService->createCharacteristic(
            LED_CHARACTERISTIC_UUID,
            BLECharacteristic::PROPERTY_WRITE);
    // Register the callback for the ON button characteristic
    pLedCharacteristic->setCallbacks(new MyCharacteristicCallbacks());
    //https:www.bluetooth.com/specifications/gatt/viewer?attributeXmlFile=org.bluetooth.descriptor.gatt.client_characteristic_configuration.xml
    // Create a BLE Descriptor
    pSensorCharacteristic->addDescriptor(new BLE2902());
    pLedCharacteristic->addDescriptor(new BLE2902());
    // Start the service
    pService->start();
    // Start advertising
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
    pAdvertising->addServiceUUID(SERVICE_UUID);
    pAdvertising->setScanResponse(false);
    pAdvertising->setMinPreferred(0x0); // set value to 0x00 to not advertise this parameter
    BLEDevice::startAdvertising();
    Serial.println("Waiting a client connection to notify...");
}

void loop() {
  // put your main code here, to run repeatedly:
  
  // Wait for message to be received
  twai_message_t message;
  if (twai_receive(&message, pdMS_TO_TICKS(10000)) == ESP_OK) {
    Serial.printf("Message received ");
    digitalWrite(ledPin, HIGH); // turn the LED on (HIGH is the voltage level)
  } else {
    Serial.printf("Failed to receive message\n");
    return;
  }

  // Process received message
  if (message.extd) {
    Serial.printf("Message is in Extended Format");
  } else {
    Serial.printf("Message is in Standard Format");
  }
  Serial.printf(" ID is 0x%lX", static_cast<unsigned long>(message.identifier));
  uint32_t value = 0;

  if (!(message.rtr)) {
    memcpy(&temp, message.data, sizeof(float));
    Serial.printf("Temperature received: %.2f\n", temp);
    if (deviceConnected)
    {
        pSensorCharacteristic->setValue(String(temp).c_str());
        pSensorCharacteristic->notify();
        Serial.print("New value notified: ");
        Serial.println(value);
        delay(1000); // bluetooth stack will go into congestion, if too many packets are sent, in 6 hours test i was able to go as low as 3ms
    }
  }
  digitalWrite(ledPin, LOW); // turn the LED off by making the voltage LOW

    // disconnecting
    if (!deviceConnected && oldDeviceConnected)
    {
        Serial.println("Device disconnected.");
        delay(500);                  // give the bluetooth stack the chance to get things ready
        pServer->startAdvertising(); // restart advertising
        Serial.println("Start advertising");
        oldDeviceConnected = deviceConnected;
    }
    // connecting
    if (deviceConnected && !oldDeviceConnected)
    {
        // do stuff here on connecting
        oldDeviceConnected = deviceConnected;
        Serial.println("Device Connected");
    }

    if(value == 10)
    {
      ledON();
    }
}

bool ledON()
{
  digitalWrite(ledPin, HIGH);
  delay(5000);
  digitalWrite(ledPin, LOW);
  value = 0;

  return 0;
}