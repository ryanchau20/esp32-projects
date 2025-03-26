# ESP32 Projects — Best-Of Pack

Small testing projects to get myself used to the ESP32 and what it can do. Each
one is a focused experiment with a single capability — WiFi, BLE, the web stack,
FreeRTOS, dual cores, control loops, the built-in sensors — rather than a
finished product. The point is hands-on practice with the board.

Eleven self-contained sketches: defensive security, networking, and general
CS/embedded. Every one runs on a single ESP32 + your PC. No breadboard or extra
parts required (a couple use the built-in LED / touch pads only).

## Setup (once)

1. Install the **Arduino IDE** (or `arduino-cli`).
2. Add the ESP32 board support: in **File → Preferences → Additional Board URLs**
   add `https://espressif.github.io/arduino-esp32/package_esp32_index.json`,
   then install **esp32 by Espressif** in Boards Manager.
3. Select your board (e.g. "ESP32 Dev Module") and the right COM port.
4. Open any `.ino`, set the baud to **115200**, upload, open Serial Monitor.

## Projects

### cybersecurity/ (defensive & educational — passive, legal to run on your own gear)
| # | Project | Needs |
|---|---------|-------|
| 01 | WiFi Deauth Detector — flags deauth/disassoc floods | any ESP32 |
| 02 | WiFi Probe Sniffer — logs probe requests & MACs | any ESP32 |
| 03 | BLE Scanner — enumerates nearby BLE devices | ESP32 w/ BLE (not S2) |
| 04 | TOTP Generator — RFC 6238 2FA codes via mbedTLS | any ESP32 + WiFi |

### networking/
| # | Project | Needs |
|---|---------|-------|
| 05 | Web Dashboard — live status page + LED toggle | any ESP32 |
| 06 | MQTT Pub/Sub — telemetry + remote command | any ESP32 · lib: PubSubClient |
| 07 | WebSocket Dashboard — real-time push to browser | any ESP32 · lib: WebSockets (Markus Sattler) |

### general_cs/
| # | Project | Needs |
|---|---------|-------|
| 08 | FreeRTOS Multitasking — tasks, queue, mutex | any ESP32 |
| 09 | Dual-Core — one task pinned per core | dual-core ESP32 |
| 10 | PID Controller — tunable loop on a simulated plant | any ESP32 |
| 11 | Touch + Temp Sensors — built-in peripherals only | ESP32 / S2 / S3 |

## Library installs

Only two sketches need external libraries (Arduino **Library Manager**):
- **06** → `PubSubClient` by Nick O'Leary
- **07** → `WebSockets` by Markus Sattler (arduinoWebSockets)

Everything else uses only the ESP32 core.

## Edit before uploading

Sketches that use WiFi (04, 05, 06, 07) have `YOUR_SSID` / `YOUR_PASSWORD`
placeholders at the top — set those first. In **04** also set your Base32 secret.

## Board notes
- **BLE (03):** needs a chip with Bluetooth — the ESP32-**S2** has none.
- **Dual-core (09):** C3 and S2 are single-core; the demo still runs but
  reports core 0 only.
- **Touch (11):** the ESP32-**C3** has no touch peripheral.
- `temperatureRead()` is the **on-die** sensor (runs warm), not ambient.

## Repository layout
```
esp32-projects/
├── cybersecurity/   01–04
├── networking/      05–07
├── general_cs/      08–11
├── README.md        this file
├── LICENSE          MIT
└── .gitignore
```
Each numbered folder is a self-contained Arduino sketch; the folder name matches
its `.ino`, as the Arduino IDE requires. Each sketch opens with a one-line note
of what it does — this README is the single place for setup, libraries, and
board notes.

## Legal / ethics
The security sketches here only **listen** — they never transmit attack
frames. Run them only on networks and devices you own or are authorized to
test. Probe/MAC data can be personal data; don't collect it on people without
a reason to.

## License
MIT — see [LICENSE](LICENSE).
