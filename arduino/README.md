# Caritas del Tamagotchi con Arduino Uno

Dos programas en **C++ para Arduino**, con comentarios en español para estudiar qué hace cada parte. Los archivos `.ino` se abren en Arduino IDE. Los programas de micro:bit siguen en [python/](../python/).

## Elegir un programa

| Programa | Qué muestra | Estado de prueba |
| --- | --- | --- |
| [tamagotchi_caritas.ino](tamagotchi_caritas/tamagotchi_caritas.ino) | Una carita sonriente que parpadea. | Carita visible confirmada en el montaje físico. |
| [tamagotchi_expresiones.ino](tamagotchi_expresiones/tamagotchi_expresiones.ino) | Una secuencia automática de 20 expresiones que vuelve a empezar. | Revisión de escritorio y vista previa; confirmación física pendiente. |

Cada programa está en una carpeta con su mismo nombre, como requiere Arduino IDE. Se carga **uno por vez**: subir el otro reemplaza el programa que ejecuta la placa, pero los dos archivos quedan guardados en el repositorio.

## Componentes y conexiones

- Arduino Uno R3 compatible y cable USB de datos.
- Pantalla OLED I2C SSD1306, de **128 × 64 píxeles**, con cuatro pines: GND, VCC, SCL y SDA.
- Cuatro cables Dupont con una punta hembra para la pantalla y otra macho para el Arduino.

El módulo utilizado está anunciado para alimentación de **3,3 a 5 V** y como compatible con Uno R3. El cableado de esta guía corresponde a ese módulo; otro modelo puede tener distintos requisitos.

**Desconectá el USB antes de mover los cables.** Usá los nombres impresos en las placas para identificar cada pin.

| Pin de la pantalla OLED | Pin del Arduino Uno | Para qué sirve |
| --- | --- | --- |
| GND | GND | Referencia eléctrica común. |
| VCC | 5V | Alimentación del módulo usado en este montaje. |
| SCL | A5 | Señal de reloj de la comunicación I2C. |
| SDA | A4 | Datos que forman la imagen. |

Para este montaje se alimenta el Arduino desde el USB; no hace falta el módulo de alimentación de la protoboard.

## Abrir y cargar desde Arduino IDE

1. En la página principal del repositorio, elegí **Code → Download ZIP** y extraé el ZIP para conservar las carpetas.
2. En Arduino IDE, abrí **File / Archivo → Open / Abrir** y seleccioná uno de los dos archivos `.ino` de la carpeta `arduino/`.
3. Abrí el **Library Manager / Gestor de bibliotecas** e instalá **Adafruit SSD1306** y **Adafruit GFX Library**. Si se ofrece instalar dependencias, elegí **Install All / Instalar todas**. `Wire` viene con el paquete de la placa.
4. Seleccioná **Arduino Uno**, del paquete **Arduino AVR Boards**. Si el paquete falta, instalalo desde **Boards Manager / Gestor de placas**.
5. Con el cableado revisado, conectá el Arduino a la computadora por USB y seleccioná su puerto. En el primer montaje fue **COM3**; el número puede cambiar entre computadoras o conexiones.
6. Pulsá la flecha **Upload / Subir →** y esperá el mensaje de carga terminada. El botón **Verify / Verificar ✓** comprueba la compilación, pero no envía el programa a la placa.
7. La secuencia comienza automáticamente al terminar la carga y vuelve a comenzar al reiniciar o encender la placa.

Si la pantalla sigue negra, comprobá que se cargó el archivo elegido y revisá el cableado con el USB desconectado. Los dos programas buscan el módulo en las direcciones I2C `0x3C` y `0x3D`. Los mensajes de diagnóstico se leen en el **Monitor serie a 9600 baudios**. Si no detectan la pantalla o no pueden reservar su memoria, el LED integrado parpadea como aviso.

## Galería de 20 expresiones

![Vista previa de las 20 expresiones](assets/vista-previa-20-caritas.png)

La imagen es una vista previa generada a partir de las instrucciones de dibujo; no es una fotografía de la pantalla. Los nombres sirven como referencia y no aparecen en la OLED.

La secuencia incluye contento, muy feliz, riéndose, guiño, sorpresa, mirada a la izquierda, mirada a la derecha, curiosidad, timidez, enamorado, beso, confusión, lengua afuera, enojo, furia, tristeza, llanto, sueño, dormido y mareo. Solo muestra caritas: no requiere botones ni reproduce sonidos.

Cada expresión dura 2,5 segundos y entre ellas se muestra un parpadeo de 120 milisegundos. Para cambiar esos tiempos, buscá estas líneas al principio de `tamagotchi_expresiones.ino`:

```cpp
const uint16_t FACE_TIME_MS = 2500;  // Tiempo de cada carita: 2,5 segundos.
const uint16_t BLINK_TIME_MS = 120;  // Tiempo del parpadeo entre expresiones.
```

Los tiempos están en milisegundos: **1000 ms = 1 segundo**. Después de modificar el archivo hay que volver a subirlo al Arduino.

## Leer el código

- `setup()` prepara la comunicación y la pantalla una vez al encender la placa.
- `loop()` repite la animación mientras la placa tenga alimentación.
- `screen.clearDisplay()` limpia el dibujo en memoria.
- Las funciones de dibujo forman ojos y boca con líneas, rectángulos, círculos y curvas.
- `screen.display()` envía el dibujo completo a la pantalla.
- `delay(...)` mantiene la imagen durante el tiempo indicado.
- Los textos que comienzan con `//` y los bloques `/* ... */` son comentarios para leer; no se muestran en la pantalla.

La galería también incluye un pequeño glosario al comienzo del archivo y comentarios junto a las funciones y expresiones.

## Alcance de la revisión

La primera carita fue confirmada por la autora en el Arduino y la OLED. Para la galería se revisaron la sintaxis con un compilador C++ de escritorio y un adaptador de las funciones de dibujo, y las 20 expresiones de la vista previa. Esa revisión no sustituye la compilación para el Uno ni la prueba en la pantalla real; su confirmación física queda pendiente.

## English

Open one sketch at a time in Arduino IDE. Select **Arduino Uno**, install **Adafruit SSD1306** and **Adafruit GFX Library** with dependencies, select the USB serial port and upload. For the rated 3.3–5 V module used here: GND → GND, VCC → 5V, SCL → A5, SDA → A4. Disconnect USB before rewiring. The first face is hardware-confirmed; the 20-expression gallery has desktop checks and a preview, with hardware confirmation pending.

## Русский

Откройте одну программу в Arduino IDE, выберите **Arduino Uno**, установите **Adafruit SSD1306** и **Adafruit GFX Library** с зависимостями, выберите USB-порт и загрузите программу. Для использованного модуля с питанием 3,3–5 В: GND → GND, VCC → 5V, SCL → A5, SDA → A4. Перед изменением подключения отключите USB. Первое лицо проверено на устройстве; галерея из 20 выражений проверена на компьютере и имеет предпросмотр, проверка на устройстве ещё не подтверждена.

