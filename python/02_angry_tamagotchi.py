from microbit import *

# Muestro una cara feliz al iniciar
display.show(Image.HAPPY)

while True:
    # Detecto si agito la placa
    if accelerometer.was_gesture("shake"):
        display.show(Image.ANGRY)
        print("SHAKE")
        sleep(2000)

    sleep(50)

# @404_nulluser
