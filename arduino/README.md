# Arduino y pantalla OLED

Estoy aprendiendo C++ con estos dos programas del Tamagotchi. Trabajo el código con tutoriales y ayuda de ChatGPT, y uso los comentarios para entender cómo se forman las caritas.

## Programas

| Archivo | Qué hace | Mi prueba |
| --- | --- | --- |
| [tamagotchi_caritas.ino](tamagotchi_caritas/tamagotchi_caritas.ino) | Dibuja una sonrisa y un parpadeo. | Ya conseguí mostrar la primera carita en mi OLED. |
| [tamagotchi_expresiones.ino](tamagotchi_expresiones/tamagotchi_expresiones.ino) | Recorre veinte expresiones y vuelve a empezar. | Tengo la vista previa; todavía quiero probar la secuencia completa en la placa. |

Abro los archivos `.ino` en Arduino IDE y cargo uno por vez. Si subo el otro, cambia el programa de la placa; los dos archivos siguen guardados acá.

## Conexiones

Utilicé un Arduino Uno R3 compatible, una OLED I2C de 128 × 64 píxeles, cuatro cables Dupont hembra–macho y el cable USB. El código usa Adafruit SSD1306.

La publicación de mi pantalla indica alimentación de 3,3 a 5 V y compatibilidad con R3. Estas conexiones corresponden a ese módulo. Si cambio de pantalla, reviso sus requisitos.

**Desconecto el USB antes de mover cables.**

| OLED | Arduino Uno | Función |
| --- | --- | --- |
| GND | GND | Referencia común. |
| VCC | 5V | Alimentación de mi módulo. |
| SCL | A5 | Reloj de I2C. |
| SDA | A4 | Datos de I2C. |

En mi montaje usé rojo para GND, azul fino para VCC, marrón para SCL y verde para SDA. Para repetirlo sigo los nombres impresos junto a los pines; puedo usar otros colores.

Alimento el Uno por USB. Las caritas se ejecutan en el Arduino una vez cargadas.

## Abrir y cargar un programa

1. Descargo el repositorio con **Code → Download ZIP** y extraigo el ZIP.
2. En Arduino IDE abro **File / Archivo → Open / Abrir** y elijo el `.ino`.
3. En el gestor de bibliotecas instalo **Adafruit SSD1306** y **Adafruit GFX Library**, con sus dependencias. `Wire` viene con el paquete de la placa.
4. Selecciono **Arduino Uno**, del paquete **Arduino AVR Boards**.
5. Conecto el USB y selecciono el puerto de la placa. En mi primera conexión fue **COM3**.
6. Pulso **Upload / Subir** y espero a que termine. Con **Verify / Verificar** solo compruebo la compilación.

Los archivos están dentro de carpetas con el mismo nombre para abrirlos en Arduino IDE.

## Veinte expresiones

![Vista previa de las veinte expresiones](assets/vista-previa-20-caritas.png)

Esta imagen me sirve para estudiar los dibujos antes de probarlos en la OLED. Los nombres son referencias de la lámina; no aparecen en la pantalla.

La galería incluye contento, muy feliz, riéndose, guiño, sorpresa, miradas a izquierda y derecha, curiosidad, timidez, enamorado, beso, confusión, lengua afuera, enojo, furia, tristeza, llanto, sueño, dormido y mareo.

Para cambiar los tiempos modifico estas constantes y vuelvo a subir el programa:

```cpp
const uint16_t FACE_TIME_MS = 2500;  // Cada carita permanece 2,5 segundos.
const uint16_t BLINK_TIME_MS = 120;  // Pausa con los ojos cerrados entre caras.
```

Los tiempos están en milisegundos: **1000 ms = 1 segundo**.

## Leer el código

En `setup()` preparo I2C y la pantalla. En `loop()` repito la animación. Con `clearDisplay()` limpio el dibujo en memoria, uso las figuras para formar ojos y boca, y con `display()` envío la imagen a la OLED. `delay(...)` mantiene cada dibujo durante el tiempo indicado.

En los comentarios dejé un glosario y explicaciones de las funciones. Mi próxima práctica será cambiar una expresión y comparar el resultado en la pantalla.

## Si la pantalla sigue negra

Reviso que haya cargado el archivo correcto, la placa y el puerto seleccionados. Para ver los mensajes abro el **Monitor serie a 9600 baudios**. El programa busca la OLED en `0x3C` y `0x3D`; si no la detecta o no consigue reservar memoria, hace parpadear el LED integrado.

Para revisar los pines desconecto primero el USB y comparo las etiquetas GND, VCC, SCL y SDA con la tabla.

## Lo que quiero agregar

Quiero pasar de una galería automática a expresiones que respondan a controles, sensores y cuidados. Estoy comparando componentes en [los apuntes de sensores](../docs/sensores.md).

La voz que ya probé pertenece a [micro:bit y Windows](../README.md#voz-con-microbit-y-windows). Todavía tengo que trabajar esa conexión para Arduino.

## English

I open one sketch in Arduino IDE, select **Arduino Uno**, install **Adafruit SSD1306** and **Adafruit GFX Library** with dependencies, select the serial port and upload.

For my OLED module, advertised for 3.3–5 V and Uno R3, I connect GND → GND, VCC → 5V, SCL → A5 and SDA → A4. I disconnect USB before rewiring.

I have seen the first face on the display and still want to test the complete twenty-expression gallery. I study the C++ code using its Spanish comments, tutorials and help from ChatGPT.

## Русский

Я открываю одну программу в Arduino IDE, выбираю **Arduino Uno**, устанавливаю **Adafruit SSD1306** и **Adafruit GFX Library** с зависимостями, выбираю порт и загружаю программу.

Для своего OLED-модуля, заявленного для питания 3,3–5 В и Uno R3, я подключаю GND → GND, VCC → 5V, SCL → A5 и SDA → A4. Перед изменением подключения отключаю USB.

Первое лицо я уже увидела на дисплее. Теперь хочу проверить полную галерею из двадцати выражений. Я изучаю C++ по комментариям на испанском, учебным материалам и с помощью ChatGPT.
