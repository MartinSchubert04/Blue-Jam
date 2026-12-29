# Blue-Jam

Perturbador de banda 2.4 GHz basado en ESP32 y modulos nRF24L01+. Cada radio
emite una portadora constante (`startConstCarrier`) y va saltando por los
canales que solapan los advertising y data channels de BLE.

Proyecto de uso educativo / laboratorio de RF.

> Aviso: el jamming de radio esta regulado en casi todas las jurisdicciones.
> Usar unicamente en un entorno controlado (jaula de Faraday) y sobre equipos
> propios. Quien lo use es responsable de cumplir la normativa local.

## Modos

El codigo soporta una o dos antenas segun la variable `USE_DUAL_RADIO` en
`src/main.cpp`:

- `USE_DUAL_RADIO 1` : dos modulos (HSPI + VSPI). Mas potencia.
- `USE_DUAL_RADIO 0` : un solo modulo (HSPI).

Con dos radios se puede ademas definir `SPLIT_CHANNELS` para que cada uno
cubra un canal distinto por salto, en vez de los dos sobre el mismo canal.

## Hardware

- ESP32 (board `esp32dev`).
- 1 o 2 modulos nRF24L01+ (recomendado con PA/LNA y alimentacion estable;
  conviene un capacitor de 10 uF entre VCC y GND de cada modulo).

### Conexiones

Senales comunes a cada nRF24: VCC a 3V3, GND a GND.

Radio 1 (bus HSPI):

| nRF24 | ESP32 |
|-------|-------|
| CE    | 16    |
| CSN   | 15    |
| SCK   | 14    |
| MOSI  | 13    |
| MISO  | 12    |

Radio 2 (bus VSPI, solo si `USE_DUAL_RADIO 1`):

| nRF24 | ESP32 |
|-------|-------|
| CE    | 4     |
| CSN   | 5     |
| SCK   | 18    |
| MOSI  | 23    |
| MISO  | 19    |

El LED on-board (GPIO 2) queda encendido mientras todos los radios en uso
responden por SPI.

## Configuracion (src/main.cpp)

| Constante           | Default | Descripcion                                   |
|---------------------|---------|-----------------------------------------------|
| `USE_DUAL_RADIO`    | `1`     | Uno o dos radios.                             |
| `SPLIT_CHANNELS`    | off     | Dos radios en canales distintos por salto.    |
| `CARRIER_CHANNEL`   | `45`    | Canal inicial de la portadora.                |
| `STATUS_PERIOD_MS`  | `500`   | Periodo del chequeo de presencia del chip.    |
| `CHANNEL_DWELL_US`  | `0`     | Tiempo de permanencia por canal (0 = maximo). |
| `HOP_CHANNELS[]`    | -       | Lista de canales nRF24 (f = 2400 + n MHz).    |

## Compilar y flashear

Con [PlatformIO](https://platformio.org/):

```
pio run              # compilar
pio run -t upload    # compilar y flashear
pio device monitor   # ver el log serial (115200 baud)
```

Dependencias (resueltas por PlatformIO desde `platformio.ini`):

- `nrf24/RF24`
