import serial
import pygame
from pathlib import Path

# Inicializo el sistema de audio
pygame.mixer.init()

# Cargo el audio antes de detectar movimientos
audio_file = Path(__file__).parent / "argentina.mp3"
voice = pygame.mixer.Sound(str(audio_file))

# Conecto con mi micro:bit; COM12 fue el puerto de mi prueba
connection = serial.Serial("COM12", 115200, timeout=1)

print("Waiting for the micro:bit...")

while True:
    # Recibo el mensaje de la placa
    message = connection.readline().decode("utf-8").strip()

    # Reproduzco la voz al detectar el mensaje SHAKE
    if message == "SHAKE":
        print("Shake detected!")
        voice.stop()
        voice.play()

# @404_nulluser
