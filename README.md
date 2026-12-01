# AgroWing Edge — Two-Node Offline Smart Farming Assistant

**Smart India Hackathon 2026 (Round 2) · Problem Statement PS 26180**  
**Sponsoring Organization:** Qualcomm® · **Theme:** Agriculture, FoodTech & Rural Development  
**Team:** Team 404 Not Found (`SIH-2026-10492`) · **Repository:** [`Yasho4867/AgroWing-Edge-SIH2026`](https://github.com/Yasho4867/AgroWing-Edge-SIH2026)

---

## Executive Overview

Over 34% of rural Indian cropland lacks reliable cellular coverage, leaving smallholder farmers to detect crop disease 5–7 days too late and irrigate by guesswork. **AgroWing Edge** closes the loop from soil sensing to physical actuation completely offline at the farm edge:

```text
         NODE 1: IN-GROUND RHIZOSPHERE SOIL PROBE (Below the Soil)
    100MHz Dual-Depth Moisture (10cm & 30cm) · 316L Salinity · PT100 Temp · Optical NPK
                  [ 32-bit MCU (<12µA deep sleep) -> 868MHz Self-Healing LoRa Mesh ]
                                         │
                                         ▼  LoRa Mesh
         NODE 2: OVERHEAD AI SENTINEL & EDGE GATEWAY (Above the Crop)
     Qualcomm® Dragonwing Rubik Pi 3 / RB3 Gen 2 (QCS6490 6nm · 12–15+ TOPS Hexagon™ NPU)
     AR0234 / Sony IMX Global Shutter Camera -> Qualcomm® Spectra™ 570L ISP -> 14.8ms INT8 AI
                                         │
             ┌───────────────────────────┼───────────────────────────┐
             ▼                           ▼                           ▼
   12V Opto-Isolated Relay     Quectel BG95 (MDM9205)      Store-and-Forward Sync
   Drip & Spot-Spray Control   & 3W Regional Voice Alert   FastConnect™ 6700 Wi-Fi 6E / 4G
   (Dry-run & Rain Lockout)    (Hindi, Marathi, Telugu,    SQLite 30+ Day Offline Buffer ->
                                Tamil, English SMS)         Cloud Cooperative Dashboard
```

> **Core Thesis:** *"Sensing happens below the soil, thinking happens on the farm pole via Qualcomm® edge AI, actuation happens directly through the valve, and the cloud only enhances analytics—never blocking field autonomy."*

---

## Key Capabilities & Measured Impact

| Evaluation Dimension | Hardware & Edge Architecture | Measured Value / Target |
| :--- | :--- | :--- |
| **Dual-Node Deployment** | In-Ground Rhizosphere Probe (Node 1) + Overhead Sentinel (Node 2) | Connects root-zone hydration (10 cm & 30 cm) with canopy heat & foliage health |
| **Sub-15ms On-Device Vision** | Qualcomm® Hexagon™ NPU (INT8 via AI Hub / QNN) + Global Shutter Camera + Spectra™ 570L ISP | **14.8 ms** deterministic vision inference; catches blight spots down to **1.5 mm** even in wind & glare |
| **Zero-Internet Resilience** | Self-healing 868MHz LoRa mesh + local SQLite rolling store + **Quectel BG95 (Qualcomm® MDM9205)** | **100% offline** field operation with automated SMS in 5 Indian languages + **3W regional voice speaker** |
| **Solar Autonomy** | Node 1 (`<12µA` sleep on mini solar + 18650) + Node 2 (`18W` solar MPPT + `76.8Wh` lithium pack) | **10.6 days** continuous zero-sun autonomy (over 22 overcast days with duty scaling) |
| **Affordable BOM & Payback** | 1,000-unit scaled two-node production BOM (`AgroWing Edge SIH2026.pdf`) | **₹11,400** total (**₹5,700–₹6,840** after 40–50% SMAM subsidy); **~5-month payback** (Dev Kit prototype BOM in `docs/SYSTEM_DESIGN.md`) |
| **2-Acre Farm Impact** | Targeted spot-spray + demand-driven root-zone drip irrigation | **42%** less pesticide (`₹12,800/yr`), **31%** less water (`1.8M L/yr`, `₹4,200/yr`), **₹34,500/yr** extra crop income protected |

---

## 3D Industrial Design Blueprints

| Central Edge Gateway (IP65 · 220 × 170 × 85 mm) | In-Ground Field Sensor Node (IP65 · 130 × 95 × 55 mm) |
| :---: | :---: |
| ![Central Edge Gateway 3D Blueprint](docs/images/gateway_3d_blueprint.jpg) | ![Field Sensor Node 3D Blueprint](docs/images/sensor_node_3d.jpg) |

Full dimensional standoffs, optical window seals, PG cable glands, and thermal calculations are documented in [docs/MECHANICAL_3D_BLUEPRINT.md](docs/MECHANICAL_3D_BLUEPRINT.md).

---

## Interactive Evaluation Portal & Vercel Routes

This repository ships as a zero-build static web application (`index.html` + `vercel.json`) containing 6 unified evaluation views:

1. **Command Center (`/` or `/command-center`)**: Live simulated Spectra ISP + Hexagon NPU telemetry across 5 crop pathology presets, solenoid actuation status, and regional SMS preview—plus live toggles for **On-Device Camera**, **local Ollama GPU VLM (`localhost:11434`)**, and **physical ESP32 WebSerial (`115200` baud)**.
2. **Round 2 Slide Deck (`/deck` or `/slides`)**: Widescreen presentation viewer backed by rendered slide assets (`slides/slide-1.png` – `slides/slide-6.png`) and direct PowerPoint download (`/download-deck` -> `SIH_2026_PS26180_Round2_Deck.pptx`).
3. **Architecture & BOM (`/arch` or `/specs`)**: System topology, power budget, and itemized component breakdown.
4. **Virtual Hardware Lab Bench (`/lab-bench` -> `/simulation/qualcomm_hardware_lab_bench.html`)**: Interactive PCB/bench simulator exposing INT8 telemetry, relay wiring, and sensor diagnostics.
5. **IoT Botanical Digital Twin (`/?view=twin`)**: Multi-zone soil moisture, VPD heat stress, and pest micro-zoning visualization.
6. **3D CAD Blueprints (`/?view=cad`)**: Interactive Three.js 3D enclosure inspection and exploded assembly view.

---

## Local AI Vision Demo (Windows + Ollama)

For live evaluation with local VLM acceleration (`setup_plant_ai.bat` / `start_server.bat`):

1. Install **Python 3.11+** (with `py` launcher on PATH) and **[Ollama](https://ollama.com/download/windows)**.
2. Run **`setup_plant_ai.bat`** to download the ~4.7 GB `Qv3-Plant_spotter-Vl-8b-q4_k_m.gguf` quantized vision model into `models/` (gitignored due to GitHub's file size limit) and register `qv3-plant-spotter` + `moondream` in Ollama.
3. Run **`start_server.bat`** to start Ollama on port `11434`, launch `py -m http.server 8000`, and open `http://localhost:8000/simulation/master_system_command_center.html`.

See [docs/PLANT_AI_DEMO_SETUP.md](docs/PLANT_AI_DEMO_SETUP.md) for camera screening and benchmark notes.

---

## ESP32 Field Actuator & Sensor Bridge Firmware

Flash [firmware/esp32_edge_node.ino](firmware/esp32_edge_node.ino) to an ESP32 DevKit (`115200` baud) to connect physical relays and sensors to the Command Center via WebSerial:

| Pin | Function | Safety / Notes |
| :--- | :--- | :--- |
| `GPIO 2` | Status LED | Blinks on AI command receipt |
| `GPIO 4` | Irrigation Pump Relay | Controlled explicitly by `"pump": 1\|0` |
| `GPIO 5` | Agro-Chemical Spot-Spray Solenoid | Gated explicitly on `"spray_solenoid": 1\|0` (classifier labels alone never actuate chemicals) |
| `GPIO 18` | Piezo Buzzer | Chirps on startup and spray actuation |
| `GPIO 21 / 22` | I2C `SDA` / `SCL` | Optional `128x64` SSD1306 OLED header |
| `GPIO 34` | Capacitive Soil Moisture ADC | Mapped to `0–100%` moisture telemetry every 3s |
| `GPIO 35` | Water Reservoir Tank Level ADC | Mapped to `0–100%` tank level telemetry every 3s |

---

## Deploy to Vercel (1-Click or CLI)

- **GitHub -> Vercel**: Import [`https://github.com/Yasho4867/AgroWing-Edge-SIH2026`](https://github.com/Yasho4867/AgroWing-Edge-SIH2026) in [Vercel Dashboard](https://vercel.com/new) with framework preset **Other** (no build step required; routing configured in `vercel.json`).
- **Vercel CLI**:
  ```bash
  npx vercel --prod
  ```

---

## Engineering Documents & Submission Artifacts

- **Proposal PDF**: [`AgroWing Edge SIH2026.pdf`](AgroWing%20Edge%20SIH2026.pdf) (Team 404 Not Found · Round 2 Submission)
- **Presentation Deck**: [`SIH_2026_PS26180_Round2_Deck.pptx`](SIH_2026_PS26180_Round2_Deck.pptx)
- **End-to-End System Design & BOM**: [docs/SYSTEM_DESIGN.md](docs/SYSTEM_DESIGN.md)
- **Functional Technical Blueprint**: [docs/FUNCTIONAL_BLUEPRINT.md](docs/FUNCTIONAL_BLUEPRINT.md)
- **Mechanical & 3D Enclosure Spec**: [docs/MECHANICAL_3D_BLUEPRINT.md](docs/MECHANICAL_3D_BLUEPRINT.md)
- **9 Agricultural Simulation Scenarios**: [docs/SIMULATION_SCENARIOS.md](docs/SIMULATION_SCENARIOS.md)
- **Live Plant-AI Demo Setup Guide**: [docs/PLANT_AI_DEMO_SETUP.md](docs/PLANT_AI_DEMO_SETUP.md)
- **SIH Pitch Guide**: [docs/SIH_ROUND1_PITCH_GUIDE.md](docs/SIH_ROUND1_PITCH_GUIDE.md)

---

## Repository Structure

```text
├── index.html                                  # Root deployment portal (unified 6-view UI)
├── vercel.json                                 # Clean URL rewrites and security/cache headers
├── README.md                                   # Project documentation (this file)
├── AgroWing Edge SIH2026.pdf                   # SIH 2026 Round 2 official proposal PDF
├── SIH_2026_PS26180_Round2_Deck.pptx           # Downloadable Round 2 presentation deck
├── setup_plant_ai.bat                          # Local Ollama GGUF model downloader & setup script
├── start_server.bat                            # Local Ollama + Python HTTP server launcher
├── firmware/
│   └── esp32_edge_node.ino                     # ESP32 WebSerial sensor/relay actuator firmware
├── simulation/
│   ├── index.html                              # Redirects to Master System Command Center
│   ├── master_system_command_center.html       # Command center, 3D viewer, Digital Twin & AI loop
│   ├── qualcomm_hardware_lab_bench.html        # Virtual Qualcomm RB3 / ESP32 hardware lab bench
│   ├── SIH_2026_PS26180_Round2_Deck.pptx       # Simulation-linked deck asset
│   └── slides/                                 # Slide images served from /simulation/slides/*
├── slides/                                     # Rendered 16:9 slide deck PNGs (slide-1..slide-6)
└── docs/
    ├── SYSTEM_DESIGN.md
    ├── FUNCTIONAL_BLUEPRINT.md
    ├── MECHANICAL_3D_BLUEPRINT.md
    ├── SIMULATION_SCENARIOS.md
    ├── PLANT_AI_DEMO_SETUP.md
    ├── SIH_ROUND1_PITCH_GUIDE.md
    └── images/
        ├── gateway_3d_blueprint.jpg
        └── sensor_node_3d.jpg
```

---

*Submitted for Smart India Hackathon 2026 · Problem Statement PS 26180 · Qualcomm® Edge-AI Track · Team 404 Not Found (`SIH-2026-10492`)*
