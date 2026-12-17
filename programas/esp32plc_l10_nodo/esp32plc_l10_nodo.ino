// PV · Proyecto final · Autor: Efraín Alvarado · 17-12-2026
// Fase 3 - ESP32 PLC 1: nodo LoRaWAN de clase A (US915, sub-banda 2) y maestro Modbus RTU.
// Plantilla de la practica L10 (Listado L10.3) completada con la union OTAA (L10.1).
// Lee el Controllino 1 (esclavo 1) y envia la trama de 9 B de la Fig. L10.4.
#include <ModbusRTU.h>              // modbus-esp8266 (maestro, como en L6)
#include <RTClib.h>                 // DS3231 por I2C
#include <rn2xx3.h>                 // RN2483-Arduino-Library (jpmeijers)
#include "credenciales.h"           // JOIN_EUI y APP_KEY (no se versiona)

#define LORA_SERIAL loraSerial      // puerto del slot LORA en este paquete de placas
#define SLAVE_ID 1
#define N_REGS 10                   // [0..7] canonicos + [8] A1 + [9] estado

const unsigned long T_ENVIO = 60000UL;   // periodo de envio declarado: 60 s

ModbusRTU mb;
RTC_DS3231 rtc;
rn2xx3 lora(LORA_SERIAL);
uint16_t reg[N_REGS];
uint8_t trama[9];
volatile bool listo = false;

bool cbLectura(Modbus::ResultCode ev, uint16_t, void*) {
  listo = (ev == Modbus::EX_SUCCESS);
  if (!listo) Serial.printf("Modbus error 0x%02X\n", ev);
  return true;
}

uint16_t aDecimas(uint16_t c) { return (uint32_t)c * 1000UL / 1023UL; }

// Byte 0 = VER (b7-b4) = 1 | A_T (b3) | A_N (b2); TEMP y NIV en decimas, big-endian;
// bytes 5-8 marca de tiempo Unix del DS3231.
void empaquetar() {
  uint16_t temp = aDecimas(reg[0]);
  uint16_t nivel = aDecimas(reg[8]);
  uint8_t alarmaT = bitRead(reg[9], 0);
  uint8_t alarmaN = bitRead(reg[9], 1);
  uint32_t ts = rtc.now().unixtime();

  trama[0] = (1 << 4) | (alarmaT << 3) | (alarmaN << 2);
  trama[1] = highByte(temp);
  trama[2] = lowByte(temp);
  trama[3] = highByte(nivel);
  trama[4] = lowByte(nivel);
  trama[5] = ts >> 24;
  trama[6] = ts >> 16;
  trama[7] = ts >> 8;
  trama[8] = ts;

  Serial.printf("TEMP %u  NIV %u  ALM_T %u  ALM_N %u  TS %lu\n",
                temp, nivel, alarmaT, alarmaN, (unsigned long)ts);
}

void setup() {
  Serial.begin(115200);
  RS485.begin(19200, SERIAL_8N1);   // valores canonicos del banco
  mb.begin(&RS485); mb.master();
  rtc.begin();
  LORA_SERIAL.begin(57600);
  delay(1000);
  lora.autobaud();
  Serial.println(lora.hweui());     // DevEUI de fabrica: el que se registra
  Serial.println(lora.sysver());

  lora.setFrequencyPlan(TTN_US);    // sub-banda 2: canales 8-15 y 65
  while (!lora.initOTAA(JOIN_EUI, APP_KEY)) {
    Serial.println("Union OTAA fallida: reintento en 10 s");
    delay(10000);
  }
  Serial.println("Union completada: sesion activa");
  lora.setDR(1);                    // SF9, 53 B: en DR0 (11 B) la trama no cabe junto a
                                    // las respuestas MAC y el modulo da invalid_data_len
}

void loop() {
  if (!mb.slave()) {                // bus libre: nueva consulta
    listo = false;
    mb.readHreg(SLAVE_ID, 0, reg, N_REGS, cbLectura);       // FC3, base 0
  }
  mb.task(); yield();

  static uint32_t ultimo = 0;
  static bool primero = true;
  if (listo && (primero || millis() - ultimo >= T_ENVIO)) {
    primero = false;
    ultimo = millis();
    empaquetar();
    TX_RETURN_TYPE r = lora.txBytes(trama, sizeof(trama));  // 9 B de FRMPayload
    Serial.println(r == TX_FAIL ? "Envio FALLIDO" : "Envio correcto");
  }
}
