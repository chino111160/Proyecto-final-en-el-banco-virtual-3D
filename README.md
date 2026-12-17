# Del campo al ERP — proyecto PV, variante virtual

Autor: Efraín Alvarado · Maestría en Ciencias de la Ingeniería Eléctrica, Universidad de Cuenca · diciembre de 2026.

Dos datos de planta suben por la pirámide CIM hasta Odoo: la presión de una bomba (Modbus TCP → OPC UA) y la temperatura y el nivel de un tanque remoto (LoRaWAN → MQTT). Node-RED los junta en un tablero y crea solicitudes de mantenimiento sin duplicarlas. Todo corre en el banco virtual 3D del curso y en contenedores Docker.

## Contenido

| Ruta | Qué es |
|---|---|
| `programas/plc_bombeo_t2/` | PLC de bombeo: servidor Modbus TCP y protección por sobrepresión |
| `programas/controllino_esclavo_l10/` | Esclavo Modbus RTU del tanque |
| `programas/esp32plc_l10_nodo/` | Nodo LoRaWAN (y `credenciales.example.h`) |
| `programas/opcua/` | `modelo.json` y `docker-compose.yml` de la pasarela OPC UA |
| `programas/node-red/` | Flujos «Supervisión» y «Gestión» |
| `piramide/` | Pirámide CIM (LaTeX, PDF y PNG) |
| `Tabla_PV8.md`, `Tabla_PV9.md` | Recorrido de los datos y trazabilidad |
| `evidencias/` | Capturas y registros fechados, por fase (`F0_` a `F6_`) |

## Entregables

| N.º | Pide la guía | Dónde está |
|---|---|---|
| 1 | Informe IEEE | Pendiente: se añade al final |
| 2 | Verificación del docente (Tabla PV.10) | Pendiente: se demuestra en clase |
| 3 | Pirámide CIM | [`piramide/`](piramide/piramide_CIM.pdf) |
| 4 | Programas del PLC, del esclavo y del nodo | [`programas/`](programas) |
| 5 | `modelo.json` y cuatro capturas OPC UA | [`modelo.json`](programas/opcua/modelo.json); en `evidencias/`: `F2_4`, `F2_5`, `F2_6`, `F2_9` y `F2_10` |
| 6 | ChirpStack y autocorrector | `F3_5`, `F3_7`, `F3_12`, `F6_9` y `F4_11` (7 de 7) |
| 7 | Flujos y tablero único | [`programas/node-red/`](programas/node-red); `F5_25`, `F6_28` |
| 8 | Odoo | `F5_2`, `F5_3`, `F5_18` a `F5_23` |
| 9 | Tablas de la sección h) | [`Tabla_PV8.md`](Tabla_PV8.md), [`Tabla_PV9.md`](Tabla_PV9.md) |
| 10 | Captura de red Modbus TCP | `F6_25` (archivo) y `F6_26` (imagen) |
| 11 | Capturas del 3D y portal en verde | `F6_27` |
| 12 | Repositorio y README de réplica | Este repositorio |

## Origen del material

El banco virtual, los programas de partida y el `docker-compose.yml` de la pasarela vienen del repositorio del curso, [jeanaucapina/Practicas-Banco-Deet](https://github.com/jeanaucapina/Practicas-Banco-Deet), adaptados para este proyecto.

## Réplica

Se necesita el banco del curso (repositorio `Practicas-Banco-Deet`), Docker Desktop y UaExpert.

1. En la carpeta del banco: `.\lab.ps1 navegador`. En el portal (`http://localhost:8090/lab`), elegir la práctica de LoRaWAN y pulsar «Preparar el tablero» **una sola vez**.
2. Levantar Odoo (`tablero/run/pc/L11`: `docker compose -p l11 up -d odoo`).
3. Copiar `programas/opcua/modelo.json` y `docker-compose.yml` a `tablero/run/pc/L13` y ejecutar `docker compose -p l13 up -d`.
4. En el 3D, cablear según la Tabla PV.6 de la guía; poner la antena **antes** de cargar el nodo.
5. Crear en ChirpStack la pasarela, el perfil, la aplicación y el dispositivo. Copiar `credenciales.example.h` como `credenciales.h` y completarlo.
6. Cargar los tres programas en sus PLC.
7. `.\lab.ps1 nodered`, instalar `node-red-contrib-opcua` y Dashboard 2.0, e importar los dos flujos. Escribir en el flujo «Gestión» la base, el usuario y la contraseña de **su** Odoo (no vienen en la copia).
8. En Odoo, instalar Mantenimiento y crear los equipos B-101 y TR-01; poner sus identificadores en el flujo.
9. Tablero: `http://localhost:1890/dashboard/planta`.

Comprobación rápida: `mbpoll -m tcp -a 1 -0 -t 4 -r 0 -c 10 -1 192.168.1.20` desde la Terminal del PC del banco, y el autocorrector de LoRaWAN del portal (7 de 7).

## Claves

El repositorio no contiene `AppKey` ni contraseñas: `credenciales.h` está excluido y los flujos se exportan sin credenciales.
