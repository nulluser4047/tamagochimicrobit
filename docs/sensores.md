# Sensores para el Tamagotchi

8 de diciembre de 2026.

Estoy mirando componentes para que el Tamagotchi reaccione al movimiento, al toque y a lo que pasa alrededor. Por ahora sigo comparando opciones; las pruebas con sensores vendrán después.

## Para qué me serviría cada uno

| Sensor | Qué podría hacer | Lo que necesito saber |
| --- | --- | --- |
| [PIR](https://learn.adafruit.com/pir-passive-infrared-proximity-motion-sensor) | Despertar o saludar cuando alguien se mueva delante. | El modelo del anuncio y su alimentación. Detecta movimiento de cuerpos calientes; una persona quieta puede dejar de activarlo. |
| Luz, color, proximidad y gestos | Dormirse al apagar la luz y reaccionar a colores o movimientos de la mano. | El vendedor lo llama «opt». Por sus funciones parece un [APDS-9960](https://learn.adafruit.com/adafruit-apds9960-breakout/overview); tengo que confirmar el chip. |
| [MPU6050 GY-521](https://learn.adafruit.com/mpu6050-6-dof-accelerometer-and-gyro/overview) | Cambiar la mirada al inclinarlo, reaccionar al moverlo o controlar un juego. | Cómo conectar y probar el módulo. Tiene acelerómetro y giroscopio de tres ejes cada uno. |
| [TTP223](https://www.tontek.com.tw/uploads/product/124/TTP223E_V1.0_EN.pdf) | Responder al tocar una zona de la cabecita. | Si el kit ya incluye uno equivalente. Cada módulo tiene una zona táctil. |
| [Obstáculos infrarrojo](https://docs.sunfounder.com/projects/umsk/en/latest/01_components_basic/08-component_ir_obstacle.html) | Reaccionar al acercar la mano o colocar algo delante. | Decidí no comprarlo por separado. La lista del kit ya lo incluye. |
| [Ultrasónico, como el HC-SR04](https://www.sparkfun.com/ultrasonic-distance-sensor-hc-sr04.html) | Cambiar la expresión según la distancia o hacer un juego de acercar la mano. | El modelo del kit. Lo dejé como opcional. |

## Movimiento, proximidad y toque

Con el PIR detectaría movimiento delante del Tamagotchi. Con el MPU6050 mediría cómo se mueve el propio aparato, sujetando el módulo dentro de la carcasa.

El APDS-9960 está pensado para interacciones cercanas. La [guía de SparkFun](https://learn.sparkfun.com/tutorials/apds-9960-rgb-and-gesture-sensor-hookup-guide) propone gestos con la mano a unos 10–20 cm. Su lectura de proximidad necesita calibración para relacionarla con centímetros.

El ultrasónico calcula distancia por el tiempo que tarda en volver un eco. El HC-SR04 anuncia unos 2 cm a 4 m en condiciones adecuadas.

Para una zona que responda al toque me interesa el TTP223. Podría programar ojos cerrados o una carita feliz cuando lo acaricie. Si lo coloco bajo plástico, tendré que probar el espesor y la sensibilidad; la [guía de sensores capacitivos de Adafruit](https://learn.adafruit.com/adafruit-capacitive-touch-sensor-breakouts) explica este tipo de montaje.

## El paquete de TTP223

El anuncio dice «Teclado táctil capacitivo TTP223 Arduino PIC Touch con sensor táctil 10x». La ficha confirma que son **diez sensores individuales**, con una zona táctil cada uno.

| Característica del anuncio | Dato |
| --- | --- |
| Chip | TTP223. |
| Alimentación | 2,5 a 5 V CC. |
| Salida | Cambia de estado al accionar la zona táctil. |
| Tamaño | 14 × 12 mm. |
| Cantidad | Diez módulos. |

Para empezar con una zona táctil necesitaría **uno**. Voy a esperar a identificar el que trae el kit antes de sumar el paquete.

## El kit de 45 módulos

Comparé la lista que copié del anuncio con los componentes que venía mirando.

| Función | Qué aparece en la lista |
| --- | --- |
| Movimiento de personas, PIR | Dice «sensor de movimiento», sin modelo. Necesito confirmar si es PIR. |
| Luz | Un fotoresistor LDR. |
| Color y gestos | No figuran esas funciones. |
| Proximidad | Detectores de obstáculos y un ultrasónico. |
| Acelerómetro y giroscopio | Falta identificar el módulo; inclinación o vibración por sí solas no confirman un MPU6050. |
| Toque | Un «sensor táctil», sin código ni tecnología. |
| Distancia ultrasónica | Un módulo ultrasónico, sin modelo. |
| Obstáculos | Aparece incluso repetido. |

Un interruptor como el [KY-020](https://www.sensorkit.joy-it.net/en/sensors/ky-020) solo cambia de estado al inclinarlo. Si el táctil es un [KY-036](https://www.sensorkit.joy-it.net/en/sensors/ky-036), detecta el contacto con una punta metálica. Por eso necesito los códigos de las placas para compararlas.

También aprendí que los LED RGB emiten colores: para reconocer el color de un objeto hace falta un sensor.

El kit trae otras cosas que me interesan para experimentar: sonido, temperatura y humedad, zumbadores, botones, joystick y reloj RTC. La descripción repite DHT11 y obstáculos, y deja nombres como «módulo individual», «Blink» y «sensor de efectos» que tengo que averiguar.

## Qué voy a consultar

Quiero pedir una foto nítida de la caja y los modelos del sensor de movimiento, el táctil y cualquier acelerómetro o módulo de color y gestos. La tienda tiene Instagram, así que también puedo pedir fotos de esas placas por ambos lados.

Después voy a comparar los precios del kit y de los componentes sueltos. Si elijo el kit, no sumo todavía el paquete de diez TTP223.

Antes de conectar cada módulo revisaré su alimentación y sus señales. Algunas placas APDS-9960 necesitan [adaptación de señales para el Uno de 5 V](https://learn.sparkfun.com/tutorials/apds-9960-rgb-and-gesture-sensor-hookup-guide/hardware-hookup).

## Enlaces de las publicaciones

- [Sensor PIR](https://www.mercadolibre.com.uy/sensor-pir-deteccion-presencia-movimiento-arduino-etc/up/MLUU2442373346).
- [Luz, color, proximidad y gestos](https://www.mercadolibre.com.uy/sensor-luz-ambiental-y-color-deteccion-proximidad-arduino/up/MLUU2434291313).
