# Blue-Jam

Jammer de 2.4 GHz con ESP32 y nRF24L01+. Cada radio tira portadora constante y
va saltando por los canales que usa BLE (advertising + data).

## Modos

Variable `USE_DUAL_RADIO` en `src/main.cpp`:

- `1` — dos modulos (HSPI + VSPI), mas potencia
- `0` — un modulo (HSPI)

Con dos radios, definiendo `SPLIT_CHANNELS` cada uno va a un canal distinto por
salto en vez de los dos al mismo. Otros ajustes (`CARRIER_CHANNEL`,
`CHANNEL_DWELL_US`, `HOP_CHANNELS[]`) estan arriba del archivo.

## Pinout

Los nRF24L01 y nRF24L01+PA/LNA tienen el mismo pinout. VCC a 3V3, GND a GND.

### HSPI (radio 1)

| ESP32  | nRF24L01 |
|--------|----------|
| GPIO16 | CE       |
| GPIO15 | CSN      |
| GPIO14 | SCK      |
| GPIO13 | MOSI     |
| GPIO12 | MISO     |

### VSPI (radio 2, solo con `USE_DUAL_RADIO 1`)

| ESP32  | nRF24L01 |
|--------|----------|
| GPIO4  | CE       |
| GPIO5  | CSN      |
| GPIO18 | SCK      |
| GPIO23 | MOSI     |
| GPIO19 | MISO     |

El LED on-board (GPIO2) queda encendido si todos los radios responden.

## Build

Con PlatformIO:

```
pio run -t upload    # compilar y flashear
pio device monitor   # log serial a 115200
```

## Imagenes

![NodeMCU ESP-32S](https://github.com/user-attachments/assets/b790a39f-dae6-4087-a740-148f6b272aa4)
![nrf24L01](https://github.com/user-attachments/assets/706db436-8ce3-431d-8b0e-51e8936e28ff)
