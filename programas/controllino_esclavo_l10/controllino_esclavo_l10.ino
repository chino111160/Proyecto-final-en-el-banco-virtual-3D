// PV · Proyecto final · Autor: Efraín Alvarado · 17-12-2026
// Fase 3 - Controllino 1: esclavo Modbus RTU del tanque remoto (direccion 1, 19200 8N1).
// Es el esclavo de la L6 ampliado como pide la L10:
//   [0] = A0 (P1, temperatura, 0-1023)     [8] = A1 (nivel, 0-1023)
//   [9] = palabra de estado: b0 alarma de temperatura, b1 alarma de nivel
//   [1]..[7] quedan reservados (mapa de la L6) y valen 0.
#include <Controllino.h>
#include <ArduinoRS485.h>
#include <ArduinoModbus.h>

const int N_REGS = 10;

// Cuentas 0-1023 -> decimas 0-1000 (0.0 a 100.0), igual que el nodo y el decodificador.
uint16_t aDecimas(uint16_t c) { return (uint32_t)c * 1000UL / 1023UL; }

void setup() {
  Serial.begin(115200);
  if (!ModbusRTUServer.begin(1, 19200)) {
    Serial.println("No arranca el esclavo Modbus");
    while (true) delay(1000);
  }
  ModbusRTUServer.configureHoldingRegisters(0, N_REGS);
  Serial.println("Esclavo L10 listo: direccion 1, 19200 8N1, 10 registros");
}

void loop() {
  uint16_t a0 = analogRead(CONTROLLINO_A0);
  uint16_t a1 = analogRead(CONTROLLINO_A1);
  uint16_t temp = aDecimas(a0);          // decimas de grado
  uint16_t nivel = aDecimas(a1);         // decimas de %

  uint16_t estado = 0;
  if (temp < 50 || temp > 300) bitSet(estado, 0);      // fuera de 5-30 grados C
  if (nivel < 200 || nivel > 900) bitSet(estado, 1);   // fuera de 20-90 %

  ModbusRTUServer.holdingRegisterWrite(0, a0);
  ModbusRTUServer.holdingRegisterWrite(8, a1);
  ModbusRTUServer.holdingRegisterWrite(9, estado);
  ModbusRTUServer.poll();
}
