#include <Arduino.h>

void miFuncion();

void setup() {
  Serial.begin(115200);

    for (int i = 0; i < 5; i++) {
        Serial.println("Inicio...");
        delay(500);
    }

  Serial.println("Este es el serial print");

  miFuncion();
}

void loop() {
}

void miFuncion() {
    Serial.println("Hola desde mi funcion");
}