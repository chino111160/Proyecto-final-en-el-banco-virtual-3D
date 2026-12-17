// PV · Fase 1, Paso 6 · PLC de bombeo EB-01 (ESP32 PLC 14 del tablero 2)
// Autor: Efraín Alvarado · 16-12-2026
// Base: servidor Modbus TCP de la práctica de Modbus TCP por Ethernet industrial (Parte II).
// Cambios: (i) 192.168.1.20 y MAC propia; (ii) diez registros 0-9; (iii) protección por
// sobrepresión con histéresis y enclavamiento; (iv) la protección corre en cada vuelta.
#include <ModbusEthernet.h>

byte MAC[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0x14 };   // el tablero 1 usa ...FE:0A
IPAddress IP(192, 168, 1, 20), GW(192, 168, 1, 1), MASCARA(255, 255, 255, 0);
ModbusEthernet mb;

// Registros holding (Tabla PV.2). Los demás, hasta el 9, quedan a 0.
const uint16_t REG_PRESION = 0;   // 0-1023 cuentas = 0-10,0 bar
const uint16_t REG_MARCHA  = 1;   // bomba realmente en marcha (realimentación)
const uint16_t REG_ORDEN   = 4;   // orden de la bomba B-101: 1 = marcha
const uint16_t REG_ALARMA  = 5;   // sobrepresión: 1 = enclavada
const uint16_t N_REGS      = 10;

const uint16_t P_ALM    = 818;    // 8,0 bar: dispara
const uint16_t P_REARME = 716;    // 7,0 bar: por debajo se puede rearmar

bool alarma = false;              // memoria del enclavamiento

void setup() {
  Serial.begin(115200);
  pinMode(I0_7, INPUT);
  pinMode(REL_A, OUTPUT);         // bomba
  pinMode(REL_B, OUTPUT);         // baliza de alarma
  digitalWrite(REL_A, LOW);
  digitalWrite(REL_B, LOW);
  Ethernet.begin(MAC, IP, GW, GW, MASCARA);
  mb.server();                    // puerto 502
  mb.addHreg(0, 0, N_REGS);       // registros 0-9 a cero
  Serial.print(F("Servidor Modbus TCP en "));
  Serial.println(Ethernet.localIP());
}

void loop() {
  mb.task();                      // atiende a los clientes, si los hay

  // 1. Medir: 12 bits (0-4095) escalados a 0-1023
  uint16_t presion = analogRead(I0_7) / 4;
  bool orden = mb.Hreg(REG_ORDEN) != 0;

  // 2. Rearme: con la alarma enclavada, un cliente la pide escribiendo 0 en el registro 5
  if (alarma && mb.Hreg(REG_ALARMA) == 0 && presion < P_REARME) {
    alarma = false;
    Serial.print(F("Alarma rearmada, presion ")); Serial.println(presion);
  }

  // 3. Disparo: bomba en marcha (u orden de marcha) con sobrepresión
  if (!alarma && orden && presion >= P_ALM) {
    alarma = true;
    Serial.print(F("DISPARO por sobrepresion: ")); Serial.println(presion);
  }

  // 4. Con la alarma puesta no hay marcha; tras rearmar hace falta una orden nueva
  if (alarma) orden = false;

  // 5. Actuar y publicar
  digitalWrite(REL_A, orden ? HIGH : LOW);
  digitalWrite(REL_B, alarma ? HIGH : LOW);
  mb.Hreg(REG_PRESION, presion);
  mb.Hreg(REG_MARCHA, digitalRead(REL_A) ? 1 : 0);
  mb.Hreg(REG_ORDEN, orden ? 1 : 0);
  mb.Hreg(REG_ALARMA, alarma ? 1 : 0);
  mb.Hreg(2, 0); mb.Hreg(3, 0);
  for (uint16_t r = 6; r < N_REGS; r++) mb.Hreg(r, 0);
}
