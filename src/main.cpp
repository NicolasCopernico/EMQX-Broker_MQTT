#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>


// WIFI
const char *ssid ="Claroadriana";           //Enter your WiFi name
const char *password = "supernova24";       // Enter WiFi password

// MQTT Broker
const char *mqtt_broker = "serviciosiot.ar";
const char *topic = "esp32/test";
const char *mqtt_username = "emqx";
const char *mqtt_password = "public";
const int mqtt_port = 1883;

#define MQTT_MAX_MESSAGE_SIZE 1024

WiFiClient mqttEmqx;
PubSubClient client(mqttEmqx);

//Declaracion de Funciones
void callback(char *topic, byte *payload, unsigned int Length);

void setup() {
  // put your setup code here, to run once:
  // put your main code here, to run repeatedly:
  //Set software serial baud to 115200
  Serial.begin(115200);
  for (int i = 0; i < 10; i++) {
        Serial.println("Inicio...");
        delay(500);
    }
  Serial.println("Este es el serial print");
  // connecting to a WiFi network
  WiFi.begin(ssid, password);
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to the WiFi network");

  //Connecting to a mqtt broker
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);

  while(!client.connected()){
    String client_id = "esp32-client-";
    client_id += String(WiFi.macAddress());

    Serial.printf("The client %s connects to de public mqtt broker\n", client_id.c_str());
    if(client.connect(client_id.c_str(), mqtt_username, mqtt_password)){
      Serial.println("Public emqx mqtt broker connected");
    } else {
      Serial.print("failed with state ");
      Serial.print(client.state());
      delay(2000);
    }
    // publish and subscribe
    client.publish(topic, "Hi EMQ X I'm ESP32 ^^");
    client.subscribe(topic);
    Serial.print("topic: ");
    Serial.println(topic);
    
  }
}  
  

void loop() {
  client.loop();
}


void callback(char *topic, byte *payload, unsigned int Length ) {
    Serial.print("Message arrived in topic: ");
    Serial.println(topic);
    Serial.print("Message:");
    for(int i=0; i < Length; i++) {
      Serial.print((char) payload[i]);
    }
    Serial.println();
    Serial.println("-----------------------------");
  }

