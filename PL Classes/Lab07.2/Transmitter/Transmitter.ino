#include "driver/gpio.h"
#include "driver/twai.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include "DHT.h"

#define DHTTYPE DHT11
DHT dht(21, DHTTYPE);
#define LED_BUILTIN 2

float value;
float t;


void setup() {
  // Initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  delay(5000);
  dht.begin();
  
  Serial.begin(9600);

  // Initialize configuration structures using macro initializers.
  twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(GPIO_NUM_5, GPIO_NUM_4, TWAI_MODE_NORMAL);
  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  // Install TWAI driver.
  if (twai_driver_install(&g_config, &t_config, &f_config) == ESP_OK) {
    Serial.printf("Driver installed\n");
  } else {
    Serial.printf("Failed to install driver\n");
  }

  // Start TWAI driver.
  if (twai_start() == ESP_OK) {
    Serial.printf("Driver started\n");
  } else {
    Serial.printf("Failed to start driver\n");
  }
}

void loop() {
  // Turn the LED on (HIGH is the voltage level).
  digitalWrite(LED_BUILTIN, HIGH);
  DHTLOOP();
  value = t;
  // Configure message to transmit.
  digitalWrite(LED_BUILTIN, LOW);

sendTemperature();
  delay(1000);
}

float DHTLOOP() {
  // Put your main code here, to run repeatedly:
  delay(1000);

   t = dht.readTemperature();

  
  Serial.print(" % - ");
  Serial.print(t);
  Serial.print(" ºC - ");
 
  
  return t;
  
} 


void sendTemperature() {

  twai_message_t message;
  message.identifier = 0xAAAA;  // Replace with your desired CAN ID
  message.data_length_code = sizeof(float);
  memcpy(message.data, &value, sizeof(float));
  message.extd = 0;  // Standard frame format
  message.rtr = 0;   // Data frame

  if (twai_transmit(&message, portMAX_DELAY) == ESP_OK) {
    Serial.println("Temperature sent successfully");
  } else {
    Serial.println("Failed to send temperature");
  }
}

