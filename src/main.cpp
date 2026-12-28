#include <SPI.h>
#include <RF24.h>
#include <esp_bt.h>
#include <esp_bt_main.h>

SPIClass* hp = nullptr;

const int CE = 16, CSN = 15;

RF24 radio(CE, CSN);

byte i = 45, ptr_hop = 0, flag = 0;
byte hopping_channel[] = {
    32, 34, 46, 48, 50, 52, 0, 1, 2, 4, 6, 8,
    22, 24, 26, 28, 30, 74, 76, 78, 80, 82, 84, 86};
const size_t N_CH = sizeof(hopping_channel) / sizeof(hopping_channel[0]);

void nrfSPIInit() {
	hp = new SPIClass(HSPI);
	hp->begin();

	if (radio.begin(hp)) {
		radio.setAutoAck(false);
		radio.stopListening();
		radio.setRetries(0, 0);
		radio.setPayloadSize(31);
		radio.setAddressWidth(4);
		radio.setPALevel(RF24_PA_MAX, true);
		radio.setDataRate(RF24_2MBPS);
		radio.setCRCLength(RF24_CRC_DISABLED);

		radio.startConstCarrier(RF24_PA_MAX, i);
	}
}

void chequearNrf24() {
	static uint32_t t = 0;
	static int8_t previo = -1;

	if (millis() - t < 500) return;
	t = millis();

	const int8_t estado = radio.isChipConnected() ? 2 : 0;
	if (estado == previo) return;
	previo = estado;

	pinMode(2, OUTPUT);
	digitalWrite(2, estado == 2);

	Serial.println(estado == 0 ? "FALLA nRF24: no responde"
	                           : "nRF24 OK");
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

	radio.stopConstCarrier();
	radio.setChannel(ch);
	radio.startConstCarrier(RF24_PA_HIGH, ch);

	chequearNrf24();
	delayMicroseconds(150);
}

/*

#include <SPI.h>
#include <RF24.h>


#include <RF24.h>
#include <esp_bt.h>
#include <esp_bt_main.h>

SPIClass* hp = nullptr;
RF24 radio(16, 15);
byte i = 45, ptr_hop = 0, flag = 0;
byte hopping_channel[] = {32, 34, 46, 48, 50, 52, 0, 1, 2, 4, 6, 8, 22, 24, 26, 28, 30, 74, 76, 78, 80, 82, 84, 86};

void nrfSPIInit() {
    hp = new SPIClass(HSPI);
    hp->begin();
    if (radio.begin(hp)) {
        radio.setAutoAck(false);
        radio.stopListening();
        radio.setRetries(0, 0);
        radio.setPayloadSize(31);
        radio.setAddressWidth(4);
        radio.setPALevel(RF24_PA_MAX, true);
        radio.setDataRate(RF24_2MBPS);
        radio.setCRCLength(RF24_CRC_DISABLED);
        radio.startConstCarrier(RF24_PA_MAX, i);
    }
}

void adjustAndSweepChannels() {
    flag = (i > 79) ? 1 : (i < 2 ? 0 : flag);
    i += flag ? -2 : 2;
    for (int j = 0; j <= 79; j++) radio.setChannel(j);
}

// --------------------------------------------------------------------------
// ------------- TEST -------------------------------------------------------
// --------------------------------------------------------------------------

// LED azul fijo mientras el nRF24 responda bien; apagado si algo falla.
void chequearNrf24() {
    static uint32_t t = 0;
    static int8_t previo = -1;

    if (millis() - t < 500) return;
    t = millis();

    const int8_t estado = radio.isChipConnected() ? 2 : 0;
    if (estado == previo) return;
    previo = estado;

    pinMode(2, OUTPUT);
    digitalWrite(2, estado == 2);

    Serial.println(estado == 0 ? "FALLA nRF24: no responde"
                               : "nRF24 OK");
}

// --------------------------------------------------------------------------
// --------------------------------------------------------------------------
// --------------------------------------------------------------------------

void setup() {
    esp_bt_controller_deinit();
    if (esp_bluedroid_get_status() == ESP_BLUEDROID_STATUS_ENABLED) {
        esp_bluedroid_disable();
        esp_bluedroid_deinit();
    }

    Serial.begin(115200);

    nrfSPIInit();

    chequearNrf24();
}

void loop() {
    adjustAndSweepChannels();
    ptr_hop = (ptr_hop + 1) % (sizeof(hopping_channel) / sizeof(hopping_channel[0]));
    radio.setChannel(hopping_channel[ptr_hop]);

    chequearNrf24();
}



*/
