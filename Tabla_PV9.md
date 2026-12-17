# Tabla PV.9 — Trazabilidad del sistema propio

| Elemento | Nivel CIM | Protocolo | Evidencia |
|---|---|---|---|
| PLC de bombeo (`tab2-esp32plc`, 192.168.1.20:502) | 1 · Control | Modbus TCP (servidor); E/S hacia el campo | `F1_4` a `F1_9`, `F6_4`, `F6_25` |
| Servidor OPC UA (`l13-opcua`, 192.168.1.64:4841) | 2 · Supervisión | OPC UA hacia arriba; Modbus TCP hacia el PLC | `F2_1` a `F2_3`, `F2_13`, `F6_19` |
| UaExpert (en el PC, `localhost:4841`) | 2 · Supervisión | OPC UA (`opc.tcp`) | `F2_4` a `F2_10`, `F6_5` |
| Nodo LoRaWAN del tanque (`tab1-esp32plc` y su esclavo `tab1-controllino`) | 1 · Control | LoRaWAN US915, clase A; Modbus RTU sobre RS-485 | `F3_1`, `F3_3`, `F3_4`, `F3_15` |
| Pasarela LoRaWAN y ChirpStack (`tab-lora` .70, `l10-gateway-bridge` .80, `l10-chirpstack` .81) | 2 · Supervisión | Semtech UDP 1700; MQTT 1883 | `F3_5` a `F3_14`, `F3_18`, `F4_11` |
| Node-RED, tablero y reglas (`tab-nodered`, 192.168.1.60) | 2 · Supervisión (tablero) y 3 · MES (reglas) | OPC UA 4841, MQTT 1883, HTTP + JSON-RPC 8069 | `F4_4` a `F4_14`, `F5_15`, `F5_17`, `F6_28` a `F6_30` |
| Odoo, módulo Mantenimiento (`l11-odoo`, 192.168.1.63:8069) | 4 · ERP | HTTP + JSON-RPC | `F5_1` a `F5_14`, `F5_18` a `F5_26` |

Todos los archivos están en `evidencias/`. La figura de la pirámide está en `piramide/piramide_CIM.pdf`.
