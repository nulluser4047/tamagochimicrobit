/*
  Primera carita del Tamagotchi: sonrisa y parpadeo.
  Placa: Arduino Uno compatible.
  Pantalla: OLED I2C SSD1306, 128 x 64 pixeles.

  Montaje utilizado: modulo OLED anunciado para 3,3 a 5 V y
  compatible con Arduino Uno R3.
  Hacer el cableado con el USB desconectado.

  Conexiones del montaje probado:
    OLED GND -> Arduino GND
    OLED SDA -> Arduino A4
    OLED SCL -> Arduino A5
    OLED VCC -> Arduino 5V (para el modulo de este montaje)

  Bibliotecas del gestor de Arduino IDE:
    Adafruit SSD1306 y Adafruit GFX Library, con sus dependencias.

  Este programa comprueba las direcciones 0x3C y 0x3D.
  El monitor serie utiliza 9600 baudios para mostrar los mensajes.
  Primera carita visible confirmada en la placa y en la pantalla recibidas.
*/

#include <Wire.h>               // Comunicacion I2C.
#include <Adafruit_GFX.h>       // Funciones para dibujar.
#include <Adafruit_SSD1306.h>   // Control de una pantalla SSD1306.

Adafruit_SSD1306 screen(128, 64, &Wire, -1);

bool deviceResponds(uint8_t address) {
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;
}

void stopWithBlink() {
  // Un error deja un aviso en el monitor serie y hace parpadear el LED L.
  while (true) {
    digitalWrite(LED_BUILTIN, HIGH);
    delay(200);
    digitalWrite(LED_BUILTIN, LOW);
    delay(200);
  }
}

void drawFace(bool eyesClosed) {
  screen.clearDisplay();

  if (eyesClosed) {
    // Ojos cerrados: dos lineas cortas y gruesas.
    screen.fillRoundRect(24, 27, 24, 4, 2, SSD1306_WHITE);
    screen.fillRoundRect(80, 27, 24, 4, 2, SSD1306_WHITE);
  } else {
    // Ojos abiertos: dos rectangulos con esquinas redondeadas.
    screen.fillRoundRect(24, 14, 24, 26, 7, SSD1306_WHITE);
    screen.fillRoundRect(80, 14, 24, 26, 7, SSD1306_WHITE);
  }

  // Sonrisa formada por tres trazos.
  screen.drawLine(54, 46, 61, 51, SSD1306_WHITE);
  screen.drawLine(61, 51, 67, 51, SSD1306_WHITE);
  screen.drawLine(67, 51, 74, 46, SSD1306_WHITE);
  screen.display();  // Envia el dibujo completo a la pantalla.
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
  Wire.begin();

  uint8_t address = 0;
  if (deviceResponds(0x3C)) {
    address = 0x3C;
  } else if (deviceResponds(0x3D)) {
    address = 0x3D;
  }

  if (address == 0) {
    Serial.println(F("No responde ninguna pantalla en 0x3C ni 0x3D."));
    Serial.println(F("Desconecta el USB antes de revisar el cableado."));
    stopWithBlink();
  }

  if (!screen.begin(SSD1306_SWITCHCAPVCC, address)) {
    Serial.println(F("No se pudo reservar memoria para la pantalla."));
    stopWithBlink();
  }

  Serial.print(F("Dispositivo I2C detectado en 0x"));
  Serial.println(address, HEX);
  Serial.println(F("Iniciando carita. Comprueba el resultado en la OLED."));
  drawFace(false);
}

void loop() {
  delay(2500);       // Mantiene los ojos abiertos durante 2,5 segundos.
  drawFace(true);   // Cierra los ojos.
  delay(150);       // El parpadeo dura 150 milisegundos.
  drawFace(false);  // Vuelve a abrir los ojos.
}
