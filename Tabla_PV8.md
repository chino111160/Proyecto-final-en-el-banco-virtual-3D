# Tabla PV.8 — Recorrido de los dos datos y solicitudes en Odoo

Pasos 30, 31 y 32 de la guía.

| Dato | Eslabón | Dónde se mira | ¿Se ve? | Valor leído |
|---|---|---|---|---|
| Presión (bomba) | ESP32 PLC del tablero 2, por Modbus TCP | `mbpoll` | Sí | 665 en el registro 0 |
| | Pasarela OPC UA, por OPC UA | UaExpert | Sí | `Presion` = 665, calidad Good (11:22:24) |
| | Node-RED | tablero | Sí | 6,5 bar (11:22:25) |
| Temperatura (tanque) | ChirpStack, objeto decodificado | su web | Sí | `temperatura: 26.5` (FCnt 141, 11:27:55) |
| | Broker MQTT | `mosquitto_sub` | Sí | `planta/lorawan/temperatura 26.5` (11:27:56) |
| | Node-RED | tablero | Sí | 26,5 °C |
| Solicitud en Odoo | Alarma de la bomba | Mantenimiento | Sí | N.º 2 (11:05:53) y, tras cerrarla, n.º 4 (11:11:52). B-101, prioridad 3, presión 8,5 bar |
| | Alarma del tanque | Mantenimiento | Sí | N.º 3 (11:05:56) y, tras cerrarla, n.º 5 (11:11:56). TR-01, prioridad 2, 34,4 °C |
| | Alarma repetida: no se duplica | Mantenimiento | Sí, no se duplica | 2.ª vez: «no se crea, 1 abierta» (bomba 11:08:44, tanque 11:08:56). El total siguió igual |

Paso 31: potenciómetro de presión movido de 50 % a 65 % (antes: 512, 512 y 5 bar). Detalle en `evidencias/F6_7_recorrido_presion_20261217.txt`.

Paso 32: P1 movido de 20 % a 27 % (antes: 19,7 °C). El valor tardó unos 55 s, hasta el siguiente ascendente. Detalle en `evidencias/F6_12_recorrido_temperatura_20261217.txt`.

## Ensayo del Paso 30 (17-12-2026)

| Ronda | Qué se hizo | Bomba (B-101) | Tanque (TR-01) | Total nuevas |
|---|---|---|---|---|
| 1.ª | Provocar las dos alarmas | Crea la n.º 2 | Crea la n.º 3 | 2 |
| 2.ª | Repetirlas sin cerrar nada | No crea | No crea | 2 |
| — | Cerrar en Odoo (etapa «Reparado») | Cerrada | Cerrada | 2 |
| 3.ª | Repetirlas tras el cierre | Crea la n.º 4 | Crea la n.º 5 | 4 |

**Resultado:** cuatro solicitudes y ninguna duplicada.

En Odoo hay además la n.º 1, «Prueba manual», del Paso 27. Se cerró antes de empezar y no cuenta en las cuatro.
