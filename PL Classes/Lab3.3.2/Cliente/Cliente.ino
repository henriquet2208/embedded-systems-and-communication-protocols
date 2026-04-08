#include <WiFi.h>
#include <WiFiUdp.h>
#define LED_BUILTIN 2
  /* WiFi network name and password */
  const char * ssid = "tekdei"; // the SSID of the network
  const char * pwd = "#T3kD3i#"; // the password of the network

  // IP address to send UDP data to.
  // it can be ip address of the server or
  // a network broadcast address
  // here is broadcast address
  const char * udpAddress = "10.4.42.249"; //the address of the SRV01
  const int udpPort = 9999;
  //create UDP instance
  WiFiUDP udp;

void setup(){
   pinMode(LED_BUILTIN, OUTPUT);
  delay(2000);
  Serial.begin(9600);
  //Connect to the WiFi network
  Serial.println("Connecting to the WiFi network...");
  WiFi.begin(ssid, pwd);
  // Wait for connection
  while (WiFi.status() != WL_CONNECTED) {
  delay(500);
  Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop(){
 //data will be sent to server
 uint8_t buffer[50] = "hello world";

 Serial.println("initializing udp and transfer buffer...");
 Serial.print("IP address: ");
 Serial.println(udpAddress);
 Serial.print("Port: ");
 Serial.println(udpPort);
 //This initializes udp and transfer buffer
 udp.beginPacket(udpAddress, udpPort);
 udp.write(buffer, 11);
 udp.endPacket();
 memset(buffer, 0, 50);
 //processing incoming packet, must be called before reading the buffer
 udp.parsePacket();
 //receive response from server, it will be ....
 if(udp.read(buffer, 50) > 0){
    if(strcmp((char *)buffer, "LightON") == 0 ){
      Serial.println("Ativar Led");
      digitalWrite(LED_BUILTIN, HIGH);
     
    }else 
    digitalWrite(LED_BUILTIN, LOW);

  Serial.print("Server to client: ");
  Serial.println((char *)buffer);
 }
 //Wait for 5 second
 delay(1000);
}
