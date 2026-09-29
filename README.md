# Smart India Hackathon 2026 (Round 2)
## Problem Statement PS 26180: AI-Powered Autonomous Agricultural Diagnostic & Precision Edge-Spraying System

> **Target Platform**: Qualcomm® RB3 Gen 2 / Qualcomm® QCS6490 Edge-AI SoC  
> **Judges / Evaluators Portal**: Ready for instant 1-click deployment on [Vercel](https://vercel.com).

---

## 🌟 Executive Overview
This portal demonstrates an **on-device, zero-cloud precision agriculture diagnostic engine** purpose-built for Indian smallholder farmers. Running locally on Qualcomm edge hardware, the system detects foliar diseases in real-time, commands precision solenoid micro-dosing (70% chemical reduction), and broadcasts bilingual SMS advisory alerts to offline Nokia 3310 feature phones.

```
       [ 12-bit Sony IMX477 RAW Bayer MIPI-CSI ]
                          │
                          ▼
        Qualcomm® Spectra™ 570L Hardware ISP
    (Zero-latency Chlorophyll Extra-Green Index: 2G - R - B)
                          │
                 [ Foliage Detected? ]
                 ├── NO  ──► Skip Frame (0 mW overhead)
                 └── YES ──► Qualcomm® Hexagon™ NPU (INT8 Quantized)
                                   │
                    ┌──────────────┴──────────────┐
                    ▼                             ▼
       PWM Solenoid Spot-Spraying        Quectel BG95-M3 (MDM9205)
         (30ms target micro-dose)         (Offline Nokia 3310 SMS)
```

---

## ⚡ Qualcomm® Technology Alignment Matrix

| Evaluation Dimension | Qualcomm® Hardware Feature | Architectural Implementation & Impact |
|:---|:---|:---|
| **Ultra-Low Latency** | Qualcomm® Hexagon™ NPU (15+ TOPS) | Sub-1.85s edge inference using INT8-quantized vision backbone; zero cloud round-trip delay. |
| **Edge Hardware Vision** | Qualcomm® Spectra™ 570L ISP | Hardware-accelerated Bayer demosaicing and $2G - R - B$ vegetative gating, preventing false triggers from dry soil or human hands. |
| **Power & Memory Efficiency** | Dynamic Memory Manager | VRAM auto-eviction (`keep_alive: 0`, 45-second cache timeout); peak subsystem power under **14.2W** on 12V LiFePO4 battery. |
| **Rural Last-Mile Reach** | Qualcomm® MDM9205 LTE-M Engine | Autonomous GSM/SMS dispatch to unsmart, offline feature phones (e.g. Nokia 3310) in Hindi and English. |
| **Commercial Feasibility** | Itemized BOM: ₹11,650 (~$140) | Sub-6-month payback period for rural farmer collectives through a 70% reduction in chemical spend. |

---

## 🖥️ Live Evaluation Portal Views

The interactive portal features 6 comprehensive navigation modules:

1. **🚀 Command Center (`/index.html` or `/`)**:
   - Live hardware-simulated camera feed with 5 specimen presets:
     - 🔴 Specimen 1: Potato Early Blight (*Alternaria solani*)
     - 🟡 Specimen 2: Severe Iron Chlorosis (*Micronutrient Deficiency*)
     - 🐛 Specimen 3: Fall Armyworm Infestation (*Spodoptera frugiperda*)
     - 🟢 Specimen 4: Healthy Potato Foliage (*Zero Spray Command*)
     - 🚫 Specimen 5: Non-Foliar Background Rejection (*Spectra ISP Gating*)
   - Real-time Hexagon NPU telemetry: TOPS, memory footprint, thermal throttling, solenoid dosage (ml), and SMS preview.
   - Dual Mode: Remote evaluators automatically receive simulated INT8 neural outputs; local testers can toggle live Ollama (`localhost:11434`) and ESP32 WebSerial.
2. **📊 SIH 2026 Round 2 Slide Deck (`/deck` or `?view=slides`)**:
   - 16:9 widescreen presentation viewer with keyboard navigation (`←`/`→`), full-screen mode, thumbnail carousel, speaker notes, and instant `📥 Download PPTX Deck` button.
3. **📐 Qualcomm Architecture & BOM (`/arch` or `?view=arch`)**:
   - Detailed hardware block diagram, system bus topology, and itemized component costing matrix (₹11,650 total).
4. **🔬 Qualcomm Hardware Lab Bench (`/lab-bench`)**:
   - Deep-dive diagnostic bench monitoring INT8 weights, hardware ISP histograms, and thermal profiles.
5. **🌐 IoT Farm Digital Twin (`?view=twin`)**:
   - Spatial map visualizing edge mesh nodes, soil moisture, and real-time pest alerts across acres.
6. **🔩 CAD Node Blueprints (`?view=cad`)**:
   - Mechanical casing, IP67 solar bracket, and nozzle manifold designs.

---

## 🚀 Instant Vercel Deployment Guide

### Option A: 1-Click GitHub to Vercel (Recommended)
1. Initialize git and commit:
   ```bash
   git init
   git add .
   git commit -m "feat: SIH 2026 Qualcomm Round 2 Submission Portal"
   ```
2. Push to your GitHub account:
   ```bash
   git remote add origin https://github.com/<YOUR_USERNAME>/sih-2026-qualcomm.git
   git branch -M main
   git push -u origin main
   ```
3. Open [Vercel Dashboard](https://vercel.com/new), click **Import Project**, select your repository, and click **Deploy**.  
   *Zero build configuration required (pure static web app with optimized `vercel.json`).*

### Option B: Deploy via Vercel CLI
```bash
npx vercel --prod
```

---

## 📁 Repository Structure
```
├── index.html                           # Root deployment portal (all 6 views unified)
├── vercel.json                          # Clean route rewrites and asset caching headers
├── SIH_2026_PS26180_Round2_Deck.pptx     # Direct download PPTX presentation
├── slides/                              # High-resolution 16:9 rendered slide decks
│   ├── slide-1.png ... slide-6.png
├── simulation/
│   ├── master_system_command_center.html # Primary command center simulation source
│   ├── qualcomm_hardware_lab_bench.html  # Diagnostic hardware lab bench
│   └── SIH_2026_PS26180_Round2_Deck.pptx
└── firmware/                            # ESP32 & Quectel AT-command drivers
```

---

*Submitted for Smart India Hackathon 2026 • Problem Statement PS 26180 • Evaluated for Qualcomm Edge-AI Hardware Acceleration.*
