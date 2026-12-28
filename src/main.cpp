#include <SPI.h>
#include <RF24.h>
#include <esp_bt.h>
#include <esp_bt_main.h>

// Dos buses SPI
SPIClass* hspi = nullptr;
SPIClass* vspi = nullptr;

// Módulo 1: HSPI
const int CE1 = 16, CSN1 = 15;
RF24 radio1(CE1, CSN1);

// Módulo 2: VSPI
const int CE2 = 4, CSN2 = 5;
RF24 radio2(CE2, CSN2);

byte i = 45, ptr_hop = 0, flag = 0;
byte hopping_channel[] = {
    32, 34, 46, 48, 50, 52, 0, 1, 2, 4, 6, 8,
    22, 24, 26, 28, 30, 74, 76, 78, 80, 82, 84, 86};
const size_t N_CH = sizeof(hopping_channel) / sizeof(hopping_channel[0]);

void nrfSPIInit() {
    // Inicializar HSPI (Módulo 1)
    hspi = new SPIClass(HSPI);
    hspi->begin();
    if (radio1.begin(hspi)) {
        radio1.setAutoAck(false);
        radio1.stopListening();
        radio1.setRetries(0, 0);
        radio1.setPayloadSize(31);
        radio1.setAddressWidth(4);
        radio1.setPALevel(RF24_PA_MAX, true);
        radio1.setDataRate(RF24_2MBPS);
        radio1.setCRCLength(RF24_CRC_DISABLED);
        radio1.startConstCarrier(RF24_PA_MAX, i);
    }

    // Inicializar VSPI (Módulo 2)
    vspi = new SPIClass(VSPI);
    vspi->begin();
    if (radio2.begin(vspi)) {
        radio2.setAutoAck(false);
        radio2.stopListening();
        radio2.setRetries(0, 0);
        radio2.setPayloadSize(31);
        radio2.setAddressWidth(4);
        radio2.setPALevel(RF24_PA_MAX, true);
        radio2.setDataRate(RF24_2MBPS);
        radio2.setCRCLength(RF24_CRC_DISABLED);
        radio2.startConstCarrier(RF24_PA_MAX, i);
    }
}

void chequearNrf24() {
    static uint32_t t = 0;
    static int8_t previo1 = -1, previo2 = -1;

    if (millis() - t < 500) return;
    t = millis();

    // Verificar Módulo 1
    const int8_t estado1 = radio1.isChipConnected() ? 2 : 0;
    if (estado1 != previo1) {
        previo1 = estado1;
        Serial.println(estado1 == 0 ? "FALLA nRF24 #1 (HSPI): no responde"
                                     : "nRF24 #1 (HSPI) OK");
    }

    // Verificar Módulo 2
    const int8_t estado2 = radio2.isChipConnected() ? 2 : 0;
    if (estado2 != previo2) {
        previo2 = estado2;
        Serial.println(estado2 == 0 ? "FALLA nRF24 #2 (VSPI): no responde"
                                     : "nRF24 #2 (VSPI) OK");
    }

    // LED: encendido solo si ambos están OK
    pinMode(2, OUTPUT);
    digitalWrite(2, (estado1 == 2 && estado2 == 2) ? HIGH : LOW);
}

void setup() {
    esp_bt_controller_mem_release(ESP_BT_MODE_BTDM);

    Serial.begin(115200);
    nrfSPIInit();
    chequearNrf24();
}

void loop() {
    ptr_hop = (ptr_hop + 1) % N_CH;
    byte ch = hopping_channel[ptr_hop];

    radio1.setChannel(ch);
    radio2.setChannel(ch);

    chequearNrf24();
}