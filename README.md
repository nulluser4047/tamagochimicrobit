# Tamagotchi Microbit

## Español
Proyecto personal de práctica y desarrollo con Python y MicroPython en BBC micro:bit, y con C++ en Arduino Uno y pantalla OLED. El objetivo es construir una mascota virtual con personalidad, emociones, voz y, más adelante, reconocimiento de voz e inteligencia artificial.

Cada programa indica su estado de prueba en sus instrucciones. Los experimentos de la micro:bit se realizan en el [editor oficial de Python](https://python.microbit.org/); los de Arduino, en Arduino IDE.

## English
A personal practice and development project using Python and MicroPython with BBC micro:bit, plus C++ with Arduino Uno and an OLED display. The goal is to build a virtual pet with personality, emotions and speech, eventually adding voice recognition and AI. The instructions for each program describe its testing status.

## Русский
Личный практический проект с Python и MicroPython на BBC micro:bit, а также с C++ на Arduino Uno с OLED-дисплеем. Цель — создать виртуального питомца с характером, эмоциями и голосом, а затем добавить распознавание речи и искусственный интеллект. Состояние проверки каждой программы указано в её инструкции.

## Archivos / Files / Файлы

- [arduino/](arduino/): caritas OLED en C++, con comentarios e instrucciones / OLED faces in C++, with comments and instructions / лица на OLED на C++ с комментариями и инструкциями.
- [python/](python/): código fuente editable / editable source code / исходный код.
- [hex/](hex/) (archivos para transferir directamente a la micro:bit por USB) / ready-to-flash files / файлы для загрузки на плату.

### 01 — My First Baby Words

El robot despierta, bosteza, saluda, pide que lo agiten, muestra una cara divertida, se despide y vuelve a dormir. Código Python probado y aprobado; [archivo HEX disponible](hex/1.myfirtsbabywords.hex).


### 02 — Angry Tamagotchi / Tamagotchi enojado / Сердитый тамагочи

**ES:** La micro:bit comienza con una cara feliz. Al agitarla muestra una cara de enojo que permanece hasta reiniciar la placa y envía `SHAKE` por USB. El programa de Windows recibe el mensaje y reproduce una frase rioplatense precargada mediante Pygame, sin abrir un reproductor externo. Prueba física aprobada el 28/11/2026; respuesta percibida como inmediata, sin medición instrumental.

**EN:** The micro:bit starts with a happy face. Shaking it displays a persistent angry face until reset and sends `SHAKE` over USB. The Windows program receives the event and plays a preloaded Rioplatense Spanish voice clip through Pygame, without launching an external player. Physical test passed on 28 November 2026; perceived immediate response, not benchmarked.

**RU:** При запуске micro:bit показывает счастливое лицо. При встряхивании появляется сердитое лицо, которое сохраняется до перезапуска платы, а по USB отправляется сообщение `SHAKE`. Программа Windows воспроизводит заранее загруженную реплику на испанском языке с помощью Pygame без внешнего проигрывателя. Проверено 28.11.2026; отклик воспринимается как мгновенный, точные измерения не проводились.

- [MicroPython — 02_angry_tamagotchi.py](python/02_angry_tamagotchi.py)
- [Windows Python — voice_bridge.py](python/voice_bridge.py)
- [HEX — 02_angry_tamagotchi.hex](hex/02_angry_tamagotchi.hex): archivo listo para transferir a la placa / ready-to-flash file / файл для загрузки на плату.

#### Uso / Usage / Использование

1. Cargar el programa MicroPython en la placa desde el editor oficial, o transferir su [HEX](hex/02_angry_tamagotchi.hex). / Flash the MicroPython program or its HEX. / Загрузите программу MicroPython или её HEX-файл.
2. Conectar la micro:bit por USB a Windows. Instalar las dependencias y comprobar el puerto serie. / Connect the board to Windows via USB, install dependencies and check the serial port. / Подключите плату к Windows по USB, установите зависимости и проверьте последовательный порт.

```powershell
python -m pip install pyserial pygame edge-tts
python -m serial.tools.list_ports
```

3. En la carpeta que contiene `voice_bridge.py`, generar el MP3 de prueba (requiere internet). / In the directory containing `voice_bridge.py`, generate the test MP3 (internet required). / В папке с `voice_bridge.py` создайте тестовый MP3 (нужен интернет).

```powershell
python -m edge_tts --voice es-AR-TomasNeural --pitch=+35Hz --rate=+15% --text "Bo, ¿qué carajo hacés? Dejá de sacudirme, animal." --write-media argentina.mp3
```

4. Cambiar `COM12` en el código si Windows asigna otro puerto; cerrar cualquier monitor serial antes de ejecutar. / Change `COM12` if necessary; close any serial monitor before running. / При необходимости замените `COM12` и закройте монитор последовательного порта.

```powershell
python voice_bridge.py
```

**ES:** El MP3 no se incluye en el repositorio. Se genera una vez y se reproduce desde la memoria. La voz sale por los parlantes de la computadora; esta versión todavía no integra el modo autónomo ni genera frases nuevas durante la interacción.

**EN:** The MP3 is not included; generate it once and play it from memory. Audio comes from the PC speakers. Autonomous fallback and dynamic speech generation are not yet integrated.

**RU:** MP3 не включён в репозиторий: создайте его один раз, затем звук воспроизводится из памяти. Звук идёт через динамики компьютера. Автономный режим и динамический синтез речи пока не интегрированы.


## Arduino Uno — Caritas OLED / OLED faces / Лица на OLED

**ES:** Dos programas independientes para Arduino Uno y una pantalla OLED I2C SSD1306 de 128 × 64 píxeles: una primera carita con sonrisa y parpadeo, y una galería automática de 20 expresiones. El código incluye comentarios en español. La primera carita se confirmó en el montaje físico; la galería tiene revisión de escritorio y vista previa, con confirmación física pendiente.

**EN:** Two standalone Arduino Uno sketches for a 128 × 64 SSD1306 I2C OLED: a smiling, blinking face and an automatic gallery of 20 expressions. Code comments are in Spanish. The first face was confirmed on the physical setup; the gallery has desktop checks and a preview, with physical confirmation pending.

**RU:** Две отдельные программы для Arduino Uno и OLED SSD1306 I2C 128 × 64: улыбающееся лицо с морганием и автоматическая галерея из 20 выражений. Комментарии в коде — на испанском. Первое лицо проверено на устройстве; галерея проверена на компьютере и имеет предпросмотр, проверка на устройстве ещё не подтверждена.

- [Primera carita — tamagotchi_caritas.ino](arduino/tamagotchi_caritas/tamagotchi_caritas.ino)
- [20 expresiones — tamagotchi_expresiones.ino](arduino/tamagotchi_expresiones/tamagotchi_expresiones.ino)
- [Conexiones, bibliotecas y carga / Wiring and upload / Подключение и загрузка](arduino/README.md)

