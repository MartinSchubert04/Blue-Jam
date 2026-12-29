// ---------------------------------------------------------------------------
//  Blue-Jam  ·  Perturbador de banda 2.4 GHz con nRF24L01+ sobre ESP32
// ---------------------------------------------------------------------------
//  Uno o dos radios emiten portadora constante y van saltando por los canales
//  que solapan los advertising + data channels de BLE.
//
//    USE_DUAL_RADIO = 1  -> dos modulos (HSPI + VSPI), "double antena"
//    USE_DUAL_RADIO = 0  -> un solo modulo (HSPI)
//
//  Uso educativo / laboratorio de RF. El jamming de radio esta regulado en
//  casi todas las jurisdicciones: usar solo en entorno controlado (jaula de
//  Faraday) y sobre equipos propios.
// ---------------------------------------------------------------------------

#include <SPI.h>
#include <RF24.h>
#include <esp_bt.h>

// ---- Configuracion ---------------------------------------------------------
#define USE_DUAL_RADIO 1  // 1 = dos nRF24 (HSPI+VSPI) | 0 = uno solo (HSPI)

// Solo con dos radios: cada uno va a un canal distinto (cubre 2 canales por
// salto) en vez de los dos al mismo (mas potencia sobre un unico canal).
// #define SPLIT_CHANNELS

constexpr uint8_t  CARRIER_CHANNEL  = 45;   // canal inicial de la portadora
constexpr uint8_t  PAYLOAD_SIZE     = 32;   // irrelevante en const-carrier, pero valido
constexpr uint32_t STATUS_PERIOD_MS = 500;  // cada cuanto se re-chequea el chip
constexpr uint32_t CHANNEL_DWELL_US = 0;    // tiempo en cada canal (0 = salto maximo)

// ---- Pines -----------------------------------------------------------------
namespace Pins {
constexpr uint8_t CE1 = 16, CSN1 = 15;   // Radio 1 -> HSPI
constexpr uint8_t CE2 = 4, CSN2 = 5;     // Radio 2 -> VSPI (solo dual)
constexpr uint8_t LED = 2;               // LED on-board: encendido si todo OK
}  // namespace Pins

// Canales de salto (nRF24: f = 2400 + n MHz). Cubren advertising + data de BLE.
constexpr uint8_t HOP_CHANNELS[] = {
    32, 34, 46, 48, 50, 52, 0, 1, 2, 4, 6, 8,
    22, 24, 26, 28, 30, 74, 76, 78, 80, 82, 84, 86};
constexpr size_t N_CH = sizeof(HOP_CHANNELS) / sizeof(HOP_CHANNELS[0]);

// ---- Radios ----------------------------------------------------------------
SPIClass spiH(HSPI);
RF24 radio1(Pins::CE1, Pins::CSN1);
bool radio1Ok = false;

#if USE_DUAL_RADIO
SPIClass spiV(VSPI);
RF24 radio2(Pins::CE2, Pins::CSN2);
bool radio2Ok = false;
#endif

// ---- Inicializacion de un radio --------------------------------------------
bool initRadio(RF24& radio, SPIClass& spi, const char* nombre) {
    spi.begin();
    if (!radio.begin(&spi)) {
        Serial.printf("FALLA %s: no responde en begin()\n", nombre);
        return false;
    }
    radio.setAutoAck(false);
    radio.stopListening();
    radio.setRetries(0, 0);
    radio.setPayloadSize(PAYLOAD_SIZE);
    radio.setAddressWidth(4);
    radio.setPALevel(RF24_PA_MAX, true);
    radio.setDataRate(RF24_2MBPS);
    radio.setCRCLength(RF24_CRC_DISABLED);
    radio.startConstCarrier(RF24_PA_MAX, CARRIER_CHANNEL);
    Serial.printf("%s OK\n", nombre);
    return true;
}

// Chequeo de presencia de un chip; devuelve true si sigue respondiendo y
// reporta por serial solo cuando el estado cambia.
bool chequearChip(RF24& radio, bool ok, int8_t& previo, const char* nombre) {
    const int8_t estado = (ok && radio.isChipConnected()) ? 1 : 0;
    if (estado != previo) {
        previo = estado;
        if (estado) Serial.printf("%s OK\n", nombre);
        else        Serial.printf("FALLA %s: no responde\n", nombre);
    }
    return estado == 1;
}

// ---- Chequeo periodico -----------------------------------------------------
void chequearRadios() {
    static uint32_t t = 0;
    static int8_t previo1 = -1;
    if (millis() - t < STATUS_PERIOD_MS) return;
    t = millis();

    bool todoOk = chequearChip(radio1, radio1Ok, previo1, "nRF24 #1 (HSPI)");
#if USE_DUAL_RADIO
    static int8_t previo2 = -1;
    todoOk &= chequearChip(radio2, radio2Ok, previo2, "nRF24 #2 (VSPI)");
#endif

    digitalWrite(Pins::LED, todoOk ? HIGH : LOW);
}

// ---- setup / loop ----------------------------------------------------------
void setup() {
    esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);  // libera RAM del BT interno

    Serial.begin(115200);
    pinMode(Pins::LED, OUTPUT);

    radio1Ok = initRadio(radio1, spiH, "nRF24 #1 (HSPI)");
#if USE_DUAL_RADIO
    radio2Ok = initRadio(radio2, spiV, "nRF24 #2 (VSPI)");
#endif
}

void loop() {
    static uint8_t ptr = 0;
    ptr = (ptr + 1) % N_CH;

#if USE_DUAL_RADIO && defined(SPLIT_CHANNELS)
    if (radio1Ok) radio1.setChannel(HOP_CHANNELS[ptr]);
    if (radio2Ok) radio2.setChannel(HOP_CHANNELS[(ptr + N_CH / 2) % N_CH]);
#else
    const uint8_t ch = HOP_CHANNELS[ptr];
    if (radio1Ok) radio1.setChannel(ch);
#if USE_DUAL_RADIO
    if (radio2Ok) radio2.setChannel(ch);
#endif
#endif

    if (CHANNEL_DWELL_US) delayMicroseconds(CHANNEL_DWELL_US);

    chequearRadios();
}
