/*
  TAMAGOTCHI: GALERIA DE 20 CARITAS
  Recorre todas las expresiones automaticamente y vuelve a empezar.
  Solo muestra dibujos: no necesita botones ni reproduce sonidos.

  Uso el mismo montaje en el que ya vi la primera carita:
    OLED GND -> Arduino GND
    OLED VCC -> Arduino 5V (mi modulo esta anunciado para 3,3 a 5 V)
    OLED SCL -> Arduino A5
    OLED SDA -> Arduino A4

  Placa seleccionada en Arduino IDE: Arduino Uno.
  Puerto utilizado en mi primera prueba: COM3; puede cambiar.
  Bibliotecas: Adafruit SSD1306 y Adafruit GFX Library.

  Los comentarios que empiezan con // explican el codigo.
  Los comentarios no aparecen en la pantalla ni cambian el programa.

  PEQUENA GUIA PARA LEERLO:
    const: un valor que el programa no modifica mientras esta funcionando.
    uint8_t: un numero entero pequeno, de 0 a 255.
    uint16_t: un numero entero de 0 a 65535; se usa para los tiempos.
    int8_t / int16_t: numeros enteros que tambien pueden ser negativos.
    bool: un valor que solo puede ser true (verdadero) o false (falso).
    void: esta funcion realiza una tarea sin devolver un resultado.
    if: ejecuta una parte solamente si se cumple su condicion.
    for: repite instrucciones; aqui recorre las expresiones o traza figuras.
    Las llaves { } agrupan instrucciones y ; termina una instruccion.
*/

#include <Wire.h>              // Permite enviar datos por I2C.
#include <Adafruit_GFX.h>      // Proporciona las herramientas de dibujo.
#include <Adafruit_SSD1306.h>  // Controla la OLED que utilice en mi primer montaje.

// Cambio este numero si quiero ver cada expresion durante mas tiempo.
// Los tiempos estan en milisegundos: 1000 ms = 1 segundo.
const uint16_t FACE_TIME_MS = 2500;  // Cada carita permanece 2,5 segundos.
const uint16_t BLINK_TIME_MS = 120;  // Pausa con los ojos cerrados entre caras.

// Dimensiones de la pantalla: 128 pixeles de ancho y 64 de alto.
// &Wire elige I2C; -1 indica que no hay un pin RESET separado para la OLED.
Adafruit_SSD1306 screen(128, 64, &Wire, -1);

// Estos nombres identifican las expresiones; NO son textos para la pantalla.
// enum les asigna numeros consecutivos, comenzando en cero.
enum Face {
  FACE_HAPPY,        // 0: contento, parecido a la primera carita.
  FACE_VERY_HAPPY,   // 1: muy feliz, con los ojos arqueados.
  FACE_LAUGH,        // 2: riendose, con la boca abierta.
  FACE_WINK,         // 3: guinando un ojo.
  FACE_SURPRISED,    // 4: sorprendido, con la boca en forma de O.
  FACE_LOOK_LEFT,    // 5: mirando a la izquierda.
  FACE_LOOK_RIGHT,   // 6: mirando a la derecha.
  FACE_CURIOUS,      // 7: curioso, con una ceja levantada.
  FACE_SHY,          // 8: timido, con marcas en las mejillas.
  FACE_LOVE,         // 9: enamorado, con ojos de corazon.
  FACE_KISS,         // 10: mandando un beso.
  FACE_CONFUSED,     // 11: confundido, con ojos diferentes.
  FACE_SILLY,        // 12: sacando la lengua.
  FACE_ANGRY,        // 13: enojado, con los ojos inclinados.
  FACE_FURIOUS,      // 14: furioso, mostrando los dientes.
  FACE_SAD,          // 15: triste, con la sonrisa invertida.
  FACE_CRYING,       // 16: llorando, con lagrimitas.
  FACE_SLEEPY,       // 17: con sueno, con los ojos entrecerrados.
  FACE_ASLEEP,       // 18: dormido, con un pequeno simbolo de sueno.
  FACE_DIZZY,        // 19: mareado, con ojos en forma de X.
  FACE_COUNT         // Vale 20: permite saber cuando termina la secuencia.
};

// En las coordenadas de la OLED, (0, 0) esta arriba a la izquierda.
// x crece hacia la derecha; y crece hacia abajo.
// Una coordenada es simplemente la posicion de un punto del dibujo.

void curve(int16_t x0, int16_t y0, int16_t xc, int16_t yc,
           int16_t x1, int16_t y1, uint16_t color) {
  // Traza una curva mediante 16 pequenos segmentos rectos.
  // (x0,y0) es el inicio; (x1,y1), el final; (xc,yc), el punto de control.
  // Acercar el punto de control hacia arriba o abajo modifica la curvatura.
  int16_t previousX = x0;  // Guarda la posicion anterior del lapiz.
  int16_t previousY = y0;

  for (int16_t step = 1; step <= 16; step++) {
    const int16_t remaining = 16 - step;  // Cuanto falta para llegar al final.
    // La L hace que las multiplicaciones usen numeros de 32 bits en el Uno.
    // Dividir entre 256 normaliza las posiciones: 16 por 16 = 256.
    const int16_t x = (1L * remaining * remaining * x0
                      + 2L * remaining * step * xc + 1L * step * step * x1) / 256;
    const int16_t y = (1L * remaining * remaining * y0
                      + 2L * remaining * step * yc + 1L * step * step * y1) / 256;
    screen.drawLine(previousX, previousY, x, y, color);  // Une ambos puntos.
    previousX = x;  // El nuevo punto sera el anterior en la siguiente vuelta.
    previousY = y;
  }
}

void smile() {
  // Dos curvas cercanas forman una sonrisa que se ve con claridad.
  curve(52, 45, 64, 61, 76, 45, SSD1306_WHITE);
  curve(52, 46, 64, 62, 76, 46, SSD1306_WHITE);
}

void frown() {
  // El punto de control va hacia arriba: la boca queda triste o enojada.
  curve(52, 53, 64, 37, 76, 53, SSD1306_WHITE);
  curve(52, 54, 64, 38, 76, 54, SSD1306_WHITE);
}

void openEyes(int8_t lookX, int8_t lookY, bool withPupils) {
  // fillRoundRect(x, y, ancho, alto, radio, color) dibuja una figura rellena.
  screen.fillRoundRect(24, 14, 24, 26, 7, SSD1306_WHITE);  // Ojo izquierdo.
  screen.fillRoundRect(80, 14, 24, 26, 7, SSD1306_WHITE);  // Ojo derecho.

  if (withPupils) {  // true agrega pupilas negras; false deja los ojos blancos.
    // lookX y lookY desplazan las pupilas para simular que mira a otro lugar.
    screen.fillRoundRect(32 + lookX, 22 + lookY, 8, 10, 3, SSD1306_BLACK);
    screen.fillRoundRect(88 + lookX, 22 + lookY, 8, 10, 3, SSD1306_BLACK);
  }
}

void closedEyes() {
  // Los ojos cerrados son dos lineas cortas con las puntas redondeadas.
  screen.fillRoundRect(24, 27, 24, 4, 2, SSD1306_WHITE);
  screen.fillRoundRect(80, 27, 24, 4, 2, SSD1306_WHITE);
}

void happyEyes() {
  // Dos arcos altos forman los ojos de una sonrisa muy grande.
  curve(24, 30, 36, 9, 48, 30, SSD1306_WHITE);
  curve(24, 31, 36, 10, 48, 31, SSD1306_WHITE);
  curve(80, 30, 92, 9, 104, 30, SSD1306_WHITE);
  curve(80, 31, 92, 10, 104, 31, SSD1306_WHITE);
}

void angryEyes() {
  openEyes(0, 0, false);  // Primero dibuja los ojos completos.
  // Los triangulos NEGROS borran partes de los ojos e inclinan sus bordes.
  screen.fillTriangle(20, 8, 52, 8, 52, 28, SSD1306_BLACK);
  screen.fillTriangle(76, 8, 108, 8, 76, 28, SSD1306_BLACK);
}

void cheeks() {
  // Tres rayitas a cada lado representan el rubor de las mejillas.
  for (int8_t i = 0; i < 3; i++) {
    screen.drawLine(13 + i * 4, 40, 10 + i * 4, 45, SSD1306_WHITE);
    screen.drawLine(108 + i * 4, 40, 105 + i * 4, 45, SSD1306_WHITE);
  }
}

void heartEye(int16_t centerX) {
  // Dos circulos y un triangulo se unen para formar un corazon.
  screen.fillCircle(centerX - 6, 20, 7, SSD1306_WHITE);
  screen.fillCircle(centerX + 6, 20, 7, SSD1306_WHITE);
  screen.fillTriangle(centerX - 13, 22, centerX + 13, 22,
                      centerX, 38, SSD1306_WHITE);
}

void tear(int16_t centerX) {
  // La parte puntiaguda de la gota se une a su extremo redondeado.
  screen.fillTriangle(centerX, 34, centerX - 4, 43,
                      centerX + 4, 43, SSD1306_WHITE);
  screen.fillCircle(centerX, 43, 4, SSD1306_WHITE);
}

void drawExpression(uint8_t expression) {
  screen.clearDisplay();  // Limpia el dibujo anterior antes de hacer otro.

  // switch elige UN caso segun el numero de expresion que recibe la funcion.
  // break termina cada caso para que no se mezclen varias caritas.
  switch (expression) {
    case FACE_HAPPY:
      openEyes(0, 0, false);  // Ojos blancos, como en el primer programa.
      smile();               // Sonrisa curva.
      break;

    case FACE_VERY_HAPPY:
      happyEyes();  // Ojos arqueados por la sonrisa.
      smile();
      cheeks();     // Mejillas sonrojadas.
      break;

    case FACE_LAUGH:
      happyEyes();
      screen.fillRoundRect(50, 40, 28, 17, 7, SSD1306_WHITE);  // Boca abierta.
      screen.fillRoundRect(53, 41, 22, 9, 3, SSD1306_BLACK);   // Interior oscuro.
      break;

    case FACE_WINK:
      screen.fillRoundRect(24, 14, 24, 26, 7, SSD1306_WHITE);  // Ojo abierto.
      curve(80, 30, 92, 18, 104, 30, SSD1306_WHITE);           // Ojo que guina.
      curve(80, 31, 92, 19, 104, 31, SSD1306_WHITE);
      smile();
      break;

    case FACE_SURPRISED:
      screen.fillRoundRect(24, 9, 24, 30, 11, SSD1306_WHITE);  // Ojos altos.
      screen.fillRoundRect(80, 9, 24, 30, 11, SSD1306_WHITE);
      screen.fillCircle(64, 50, 8, SSD1306_WHITE);  // Circulo exterior de la boca.
      screen.fillCircle(64, 50, 5, SSD1306_BLACK);  // Centro negro: queda una O.
      break;

    case FACE_LOOK_LEFT:
      openEyes(-6, 0, true);  // Un valor negativo mueve las pupilas a la izquierda.
      smile();
      break;

    case FACE_LOOK_RIGHT:
      openEyes(6, 0, true);  // Un valor positivo las mueve a la derecha.
      smile();
      break;

    case FACE_CURIOUS:
      openEyes(-3, -3, true);  // Mira ligeramente hacia arriba y a la izquierda.
      screen.drawLine(23, 9, 47, 6, SSD1306_WHITE);  // Ceja izquierda.
      screen.drawLine(81, 4, 103, 8, SSD1306_WHITE); // Otra ceja mas levantada.
      screen.drawFastHLine(58, 49, 13, SSD1306_WHITE);  // Boca pequena.
      break;

    case FACE_SHY:
      openEyes(0, 5, true);  // Las pupilas hacia abajo dan una mirada timida.
      cheeks();
      curve(57, 48, 64, 56, 71, 48, SSD1306_WHITE);  // Sonrisa pequena.
      break;

    case FACE_LOVE:
      heartEye(36);  // Corazon izquierdo, centrado en x = 36.
      heartEye(92);  // Corazon derecho, centrado en x = 92.
      smile();
      break;

    case FACE_KISS:
      happyEyes();
      // Estos trazos forman unos labios fruncidos hacia la derecha.
      screen.drawLine(60, 43, 69, 47, SSD1306_WHITE);
      screen.drawLine(69, 47, 61, 50, SSD1306_WHITE);
      screen.drawLine(61, 50, 69, 53, SSD1306_WHITE);
      screen.drawLine(69, 53, 60, 56, SSD1306_WHITE);
      break;

    case FACE_CONFUSED:
      screen.fillRoundRect(24, 14, 24, 26, 7, SSD1306_WHITE);  // Ojo grande.
      screen.fillRoundRect(83, 20, 18, 18, 6, SSD1306_WHITE);  // Ojo mas chico.
      screen.drawLine(24, 8, 47, 12, SSD1306_WHITE);  // Ceja inclinada.
      // Una boca torcida acompana la expresion de duda.
      screen.drawLine(53, 49, 60, 46, SSD1306_WHITE);
      screen.drawLine(60, 46, 66, 51, SSD1306_WHITE);
      screen.drawLine(66, 51, 74, 47, SSD1306_WHITE);
      break;

    case FACE_SILLY:
      openEyes(-2, 0, true);
      screen.fillRoundRect(52, 43, 24, 12, 5, SSD1306_WHITE);  // Boca.
      screen.fillRoundRect(55, 44, 18, 7, 3, SSD1306_BLACK);   // Hueco interior.
      screen.fillRoundRect(61, 49, 8, 11, 3, SSD1306_WHITE);   // Lengua afuera.
      screen.drawLine(65, 51, 65, 57, SSD1306_BLACK);          // Marca de la lengua.
      break;

    case FACE_ANGRY:
      angryEyes();
      frown();
      break;

    case FACE_FURIOUS:
      angryEyes();
      screen.drawLine(24, 9, 48, 23, SSD1306_WHITE);   // Ceja izquierda baja.
      screen.drawLine(80, 23, 104, 9, SSD1306_WHITE);  // Ceja derecha baja.
      screen.fillRoundRect(50, 45, 28, 11, 3, SSD1306_WHITE);  // Dientes apretados.
      screen.drawFastHLine(52, 50, 24, SSD1306_BLACK);         // Separa las filas.
      for (int16_t x = 57; x <= 71; x += 7) {
        screen.drawLine(x, 46, x, 54, SSD1306_BLACK);  // Separa cada diente.
      }
      break;

    case FACE_SAD:
      openEyes(0, 3, true);  // Mirada un poco hacia abajo.
      screen.drawLine(23, 12, 47, 5, SSD1306_WHITE);   // Cejas levantadas al centro.
      screen.drawLine(81, 5, 105, 12, SSD1306_WHITE);
      frown();
      break;

    case FACE_CRYING:
      closedEyes();
      tear(36);  // Una lagrima debajo de cada ojo.
      tear(92);
      frown();
      break;

    case FACE_SLEEPY:
      screen.fillRoundRect(24, 27, 24, 12, 4, SSD1306_WHITE);  // Ojos entrecerrados.
      screen.fillRoundRect(80, 27, 24, 12, 4, SSD1306_WHITE);
      screen.drawFastHLine(24, 23, 24, SSD1306_WHITE);  // Parpados pesados.
      screen.drawFastHLine(80, 23, 24, SSD1306_WHITE);
      screen.fillCircle(64, 51, 4, SSD1306_WHITE);     // Boca de bostezo.
      screen.fillCircle(64, 51, 2, SSD1306_BLACK);
      break;

    case FACE_ASLEEP:
      closedEyes();
      screen.drawFastHLine(59, 49, 10, SSD1306_WHITE);  // Boca relajada.
      // Una pequena Z dibujada con lineas indica que esta durmiendo.
      screen.drawLine(108, 6, 119, 6, SSD1306_WHITE);
      screen.drawLine(119, 6, 108, 17, SSD1306_WHITE);
      screen.drawLine(108, 17, 119, 17, SSD1306_WHITE);
      break;

    case FACE_DIZZY:
      // Dos diagonales por ojo forman las X de la carita mareada.
      screen.drawLine(25, 16, 47, 38, SSD1306_WHITE);
      screen.drawLine(25, 38, 47, 16, SSD1306_WHITE);
      screen.drawLine(81, 16, 103, 38, SSD1306_WHITE);
      screen.drawLine(81, 38, 103, 16, SSD1306_WHITE);
      curve(51, 49, 57, 41, 64, 49, SSD1306_WHITE);  // Primera mitad de boca ondulada.
      curve(64, 49, 71, 57, 77, 49, SSD1306_WHITE);  // Segunda mitad.
      break;

    default:
      // Respaldo: si llega un numero inesperado, muestra la carita contenta.
      openEyes(0, 0, false);
      smile();
      break;
  }

  screen.display();  // Envia a la OLED todo lo que dibuje.
}

bool respondsAt(uint8_t address) {
  // Pregunta si hay un dispositivo que responda en esta direccion I2C.
  Wire.beginTransmission(address);
  return Wire.endTransmission() == 0;  // Cero significa que hubo respuesta.
}

void stopWithBlink() {
  // En caso de error, detiene la secuencia y hace parpadear el LED L.
  // Los detalles se pueden leer en el monitor serie a 9600 baudios.
  while (true) {
    digitalWrite(LED_BUILTIN, HIGH);  // Enciende el LED integrado del Arduino.
    delay(200);
    digitalWrite(LED_BUILTIN, LOW);   // Lo apaga.
    delay(200);
  }
}

void setup() {
  // setup se ejecuta una vez al encender o reiniciar el Arduino.
  pinMode(LED_BUILTIN, OUTPUT);  // Prepara el LED que indica errores.
  Serial.begin(9600);           // Prepara mensajes para el monitor serie.
  Wire.begin();                 // Inicia la comunicacion I2C.

  uint8_t address = 0;  // Cero representa que todavia no encontre la OLED.
  if (respondsAt(0x3C)) {
    address = 0x3C;     // Usa esta direccion si la pantalla responde aqui.
  } else if (respondsAt(0x3D)) {
    address = 0x3D;     // Si no, comprueba la otra direccion habitual.
  }

  if (address == 0) {
    // F() conserva estos mensajes fijos en la memoria de programa para ahorrar RAM.
    Serial.println(F("No se detecto la OLED en 0x3C ni 0x3D."));
    Serial.println(F("Desconecta el USB antes de revisar las conexiones."));
    stopWithBlink();  // No sigue dibujando si no encuentra una pantalla.
  }

  // Inicializa la pantalla; la biblioteca reserva un unico dibujo de 1024 bytes.
  // Las 20 caras se dibujan de a una: no se guardan 20 imagenes en la RAM.
  if (!screen.begin(SSD1306_SWITCHCAPVCC, address)) {
    Serial.println(F("No se pudo reservar memoria para la pantalla."));
    stopWithBlink();
  }

  Serial.println(F("Galeria de 20 expresiones iniciada."));
  drawExpression(FACE_HAPPY);  // La primera imagen al encender es una sonrisa.
}

void loop() {
  // loop se repite mientras la placa tenga alimentacion.
  // for recorre las expresiones 0 a 19, en el orden de la lista de arriba.
  for (uint8_t expression = 0; expression < FACE_COUNT; expression++) {
    drawExpression(expression);  // Dibuja la siguiente expresion.
    delay(FACE_TIME_MS);          // La mantiene visible 2,5 segundos.

    // Entre dos expresiones hace un parpadeo breve.
    screen.clearDisplay();  // Quita la expresion que estaba mostrando.
    closedEyes();          // Dibuja los dos ojos cerrados.
    smile();               // Dibuja una sonrisa para la transicion.
    screen.display();      // Muestra esa imagen de transicion.
    delay(BLINK_TIME_MS);   // La mantiene solo 120 milisegundos.
  }
  // Al terminar las 20, loop vuelve a comenzar la secuencia automaticamente.
}
