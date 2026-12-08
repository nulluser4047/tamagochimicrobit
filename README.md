# Tamagotchi turro

Estoy aprendiendo a programar construyendo una mascota virtual: un pequeño personaje descarado, con caritas, voz y, más adelante, cuidados y nuevas reacciones. Voy trabajando el código con tutoriales y ayuda de ChatGPT.

Empecé con Python y MicroPython en una BBC micro:bit. Ahora también aprendo **C++ con Arduino Uno y una pantalla OLED**. En este repositorio guardo ese recorrido.

## En qué estoy

| Programa | Qué hace | Cómo voy |
| --- | --- | --- |
| My First Baby Words, micro:bit | Despierta, saluda, espera que lo agite, se despide y vuelve a dormir. | Lo probé en la placa. |
| Angry Tamagotchi, micro:bit y Windows | Se enoja al agitarlo y activa una frase por los parlantes de la computadora. | Lo probé el 28 de noviembre de 2026. |
| Primera carita, Arduino | Dibuja una sonrisa y programa un parpadeo. | Ya vi la carita en mi OLED. |
| Galería de veinte expresiones, Arduino | Recorre las caritas y vuelve a empezar. | Tengo el código y la vista previa; me falta probar la secuencia completa en la placa. |

## Archivos

- [Arduino y OLED](arduino/): los dos programas en C++ y las conexiones.
- [Python y MicroPython](python/): los programas de micro:bit y el puente de voz para Windows.
- [Archivos HEX](hex/): los programas listos para cargar en la micro:bit.
- [Sensores](docs/sensores.md): lo que estoy mirando para las próximas funciones.

## Arduino y OLED

Conecté una OLED I2C de 128 × 64 píxeles a mi Arduino Uno y conseguí mostrar la primera carita. Estoy estudiando las coordenadas y las funciones de dibujo para cambiar ojos, boca y expresiones.

Guardo cada programa en una carpeta con su mismo nombre y lo abro en Arduino IDE. Cargo uno por vez.

- [Primera carita](arduino/tamagotchi_caritas/tamagotchi_caritas.ino)
- [Veinte expresiones](arduino/tamagotchi_expresiones/tamagotchi_expresiones.ino)
- [Conexiones y carga](arduino/README.md)

Quiero que las expresiones respondan a botones, sensores y cuidados. Por ahora los programas de Arduino muestran las caritas; la voz que ya probé pertenece al montaje de micro:bit con Windows.

## Primeras palabras con micro:bit

En My First Baby Words hice un ciclo de sueño, bostezo, saludo, agitación y despedida. Usé el sintetizador `speech` de la placa y elegí los ajustes que más me gustaron para la voz.

Trabajo estos programas en el [editor de Python para micro:bit](https://python.microbit.org/).

- [Código de My First Baby Words](python/01_my_first_baby_words.py)
- [HEX de My First Baby Words](hex/1.myfirtsbabywords.hex)

## Voz con micro:bit y Windows

Después quise una voz rioplatense más natural. Con `02_angry_tamagotchi.py`, la micro:bit empieza con cara feliz. Cuando la agito, queda enojada hasta que la reinicio y envía `SHAKE` por USB.

En la computadora ejecuto `voice_bridge.py`: recibe ese mensaje y reproduce `argentina.mp3` con Pygame. Al principio el reproductor externo tardaba en abrirse. Al cargar el audio en memoria antes de usarlo, la respuesta me pareció inmediata.

- [Código de la micro:bit](python/02_angry_tamagotchi.py)
- [Puente de voz para Windows](python/voice_bridge.py)
- [HEX de Angry Tamagotchi](hex/02_angry_tamagotchi.hex)

### Cómo vuelvo a ponerlo en marcha

1. Cargo el programa de micro:bit desde el editor o copio el HEX a la unidad `MICROBIT`.
2. Conecto la placa a Windows e instalo las bibliotecas de la computadora:

```powershell
python -m pip install pyserial pygame edge-tts
python -m serial.tools.list_ports
```

3. Genero el MP3 en la misma carpeta que `voice_bridge.py`. Uso la voz y los ajustes que elegí; esta generación necesita internet:

```powershell
python -m edge_tts --voice es-AR-TomasNeural --pitch=+35Hz --rate=+15% --text "Bo, ¿qué carajo hacés? Dejá de sacudirme, animal." --write-media argentina.mp3
```

4. Reviso el puerto de mi micro:bit y, si cambió, reemplazo `COM12` en el archivo. Cierro el monitor serie y ejecuto:

```powershell
python voice_bridge.py
```

Genero el audio antes de la interacción; el MP3 no está incluido en el repositorio. La voz sale por la computadora. Más adelante quiero trabajar en nuevas frases y en alternar con la voz de la placa.

`COM12` fue el puerto de aquella prueba con micro:bit. Para el primer montaje de Arduino usé `COM3`. Reviso el número cuando conecto cada placa.

## Sensores para las próximas funciones

Estoy comparando sensores para movimiento, toque, luz, gestos y distancia. También encontré un kit de 45 módulos. Dejé las funciones de cada uno, la ficha del TTP223 y las dudas sobre el kit en [los apuntes de sensores](docs/sensores.md).

## English

I am learning programming by building a virtual pet with personality, expressions and speech, using tutorials and help from ChatGPT. I started with Python and MicroPython on a BBC micro:bit and now also learn C++ with Arduino Uno and an OLED.

I tested the micro:bit programs, including the Windows voice response. I have also seen the first face on my Arduino display. I still need to test the complete twenty-expression gallery on the board, then work on controls and sensors.

For the voice test, I generate `argentina.mp3` beside `voice_bridge.py`, check the serial port and run the bridge on Windows. Audio plays through my computer speakers.

## Русский

Я учусь программировать, создавая виртуального питомца с характером, выражениями лица и голосом. Я пользуюсь учебными материалами и помощью ChatGPT. Я начала с Python и MicroPython на BBC micro:bit, а теперь также изучаю C++ с Arduino Uno и OLED-дисплеем.

Я проверила программы micro:bit, в том числе голосовую реакцию через Windows. Первое лицо на OLED с Arduino я уже увидела. Теперь хочу проверить полную галерею из двадцати выражений на плате, а затем добавить управление и датчики.

Для голосовой проверки я создаю `argentina.mp3` рядом с `voice_bridge.py`, проверяю последовательный порт и запускаю программу-мост в Windows. Звук идёт через динамики компьютера.
