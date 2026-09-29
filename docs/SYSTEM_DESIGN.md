# Smart Farming Assistant — End-to-End System Design (v3, Final)
### Closing the Loop: Sensors → Edge AI → Actuation → Cloud/App

---

## 0. Two Gaps Closed (Decisions, Not Options)

**1. Nutrient deficiency, without an NPK sensor:** Your BOM has no soil NPK probe — and that's fine. The PS itself specifies *"identify nutrient deficiencies through **color, texture, and growth analysis**"* — that's a vision task, not a soil-chemistry task. Decision: nutrient deficiency detection runs entirely off the camera feed processed natively on the Qualcomm® Robotics RB3 Gen 2 Dev Kit (leaf yellowing/chlorosis patterns = nitrogen, purpling = phosphorus, interveinal chlorosis = magnesium/iron, etc.) accelerated by the Qualcomm® Hexagon™ NPU (15+ TOPS). No new hardware needed. This also means one camera + the integrated Hexagon NPU is doing three jobs — disease, pest, and nutrient status — which is a stronger "one sensor, three insights" pitch than three separate sensors.

**2. SMS fallback, explicitly required by the PS:** Section 6 says advice must reach farmers via *"mobile app, local display, **or SMS**."* Decision: **integrate the Quectel BG95 module (powered by the Qualcomm® MDM9205 LTE Cat M1 / NB-IoT / EGPRS modem) on the Qualcomm RB3's USB/UART bus.** This guarantees autonomous 2G/LTE-M SMS dispatch without cloud or smartphone dependency, directly fulfilling the PS requirement for "farmers... in regions with limited internet connectivity." Non-negotiable addition.

Everything below assumes these two decisions.

---

## 1. Final Consolidated BOM (Qualcomm® Native Architecture)

| # | Component | Role | Approx ₹ |
|---|---|---|---|
| 1 | **Qualcomm® Robotics RB3 Gen 2 Dev Kit** (QCS6490) | Central edge compute + Integrated 15+ TOPS Hexagon™ NPU | 18,000-22,000 |
| 2 | Camera (Sony IMX577 / IMX708 via Spectra™ 570L ISP) | Disease/pest/nutrient/growth imaging | 1,800-2,400 |
| 3 | **Quectel BG95 (Powered by Qualcomm® MDM9205)** | LTE Cat M1 / NB-IoT / 2G SMS fallback modem | 1,200 |
| 4 | ESP32 (dev board) | Field sensor node MCU | 500 |
| 5 | BME280 | Ambient temp/humidity/pressure | 250 |
| 6 | Capacitive soil moisture sensor ×2 | Two-zone/two-depth irrigation sensing | 300 |
| 7 | Rain sensor (FC-37 or similar) | Rain detection, irrigation override | 150 |
| 8 | Ultrasonic water-level sensor (e.g. JSN-SR04T, waterproof) | Water source level → pump dry-run protection | 400 |
| 9 | LoRa pair (SX1278/RFM95, 433/868/915MHz per region) | ESP32 ↔ Qualcomm RB3 long-range link | 900 |
| 10 | Relay module (5V, opto-isolated, rated for pump current) | Pump actuation switch | 150 |
| 11 | DC pump (12V, submersible or surface, rated to your flow needs) | Actuation — closed-loop irrigation | 800-1,500 |
| 12 | Solar panel (20-40W depending on final power budget) | Off-grid power | 1,200-1,800 |
| 13 | Battery (12V SLA or Li-ion pack, sized to autonomy target) | Power buffer | 1,500-2,500 |
| 14 | IP65 enclosure ×2 (one for ESP32 node, one for Gateway) | Weatherproofing | 500-800 |
| 15 | Flyback diode, wiring, connectors, misc | Safety + assembly | 300 |
| **Total** | | | **~₹27,000-33,000** |

This is a **gateway + one field zone** cost. Each additional zone (ESP32 + sensors + LoRa, no new gateway needed) adds only ~₹2,500-3,000 — this per-zone marginal cost is your scalability slide.

---

## 2. Final System Architecture

```
┌────────────────────────────────────────────────────────────────────┐
│ FIELD ZONE(S) — ESP32 node(s), solar+battery, IP65                  │
│                                                                       │
│  BME280 ── soil moisture ×2 ── rain sensor ── ultrasonic (tank)      │
│                     │                                                │
│              [ESP32: read → batch → deep sleep]                     │
│                     │                                                │
│                 LoRa TX  (payload: JSON/CBOR, timestamped,            │
│                            includes local rule-based pre-alert flag) │
└─────────────────────┼─────────────────────────────────────────────┘
                       │  LoRa (long range, no internet, <1% duty cycle)
┌─────────────────────▼─────────────────────────────────────────────┐
│ GATEWAY — Qualcomm® Robotics RB3 Gen 2 (QCS6490) + Sony IMX, IP65 │
│                                                                       │
│  ┌─────────────┐   ┌──────────────────┐   ┌─────────────────────┐ │
│  │ LoRa RX      │   │ Spectra 570L ISP │   │ Local SQLite store  │ │
│  │ (sensor data)│   │ (Sony IMX577 cam)│   │ (rolling buffer,    │ │
│  │              │   │                  │   │  30+ days offline)  │ │
│  └──────┬───────┘   └────────┬──────────┘   └──────────┬──────────┘ │
│         │                    │                          │            │
│         ▼                    ▼                          │            │
│  ┌─────────────────────────────────────────┐            │            │
│  │  QUALCOMM® HEXAGON™ NPU (15+ TOPS)      │            │            │
│  │  (Optimized via Qualcomm® AI Hub + QNN) │            │            │
│  │  - Disease classifier (MobileNetV3 INT8)│            │            │
│  │  - Pest detector (YOLOv8n INT8)         │            │            │
│  │  - Nutrient chlorosis analyzer (HSV+CNN)│            │            │
│  │  - Growth-stage & phenology estimator   │            │            │
│  └──────────────────┬────────────────────────┘            │            │
│                      ▼                                     │            │
│  ┌─────────────────────────────────────────────────────┐  │            │
│  │  DECISION FUSION ENGINE (Python, rule + model fusion)│◄─┘            │
│  │  Inputs: vision outputs + sensor stream + water level│               │
│  │  Outputs: ONE prioritized action per zone            │               │
│  └───────┬───────────────────────────┬───────────────────┘               │
│          │                           │                                   │
│          ▼                           ▼                                   │
│  ┌───────────────┐           ┌────────────────────────────┐             │
│  │ ACTUATION      │           │ ALERTING (multi-channel)   │             │
│  │ Relay → DC pump│           │ - Local display/LED         │             │
│  │ (with water-   │           │ - FastConnect 6700 Wi-Fi 6E │             │
│  │  level +       │           │ - Qualcomm MDM9205 2G SMS   │             │
│  │  safety        │           └────────────────────────────┘             │
│  │  interlocks)   │                                                       │
│  └───────────────┘                                                       │
│                      │  Store-and-forward sync (WiFi/4G, whenever available)│
└──────────────────────┼──────────────────────────────────────────────────┘
                        ▼
┌────────────────────────────────────────────────────────────────────┐
│ CLOUD (optional tier — enhances, never blocks core function)         │
│  - Time-series DB (historical trends)                                │
│  - Yield-risk forecasting model (cross-season, cross-farm)           │
│  - Weather API ingestion (IMD/Bhuvan) → pushed back down to gateway  │
│    as forecast context for irrigation/flood decisions                │
│  - Cooperative/FPO multi-farm dashboard                              │
│  - OTA model updates pushed to gateway (compiled QNN .bin files)     │
└────────────────────────────────────────────────────────────────────┘
```

**The one sentence that closes the loop for judges:** *"Sensing happens in the field, thinking happens at the gateway, acting happens through the pump — and the cloud only ever makes the system smarter, never keeps it from working."*

---

## 3. Requirement-to-System Traceability (Map Every PS Line Item)

| PS Requirement | Closed By |
|---|---|
| 1. Crop disease detection | Qualcomm Hexagon™ NPU running MobileNetV3 INT8 classifier via QNN SDK on Sony IMX camera feed |
| 1. Nutrient deficiency (color/texture/growth) | Same camera feed, dedicated CNN + HSV/texture pipeline (Section 0, gap #1) |
| 1. Growth stage / field health | Periodic imaging + lightweight temporal model tracking stage transitions |
| 2. Pest detection + early warning | YOLOv8n INT8 compiled via Qualcomm AI Hub on Hexagon NPU, trend detection across successive captures (rising count = early warning) |
| 2. Targeted vs blanket pesticide | Pest location/density output → advisory specifies zone, not "spray everything" |
| 3. Soil moisture, temp, humidity, weather | 2× soil moisture + BME280 (+ optional cloud weather API overlay) |
| 3. Water stress / over-irrigation | Threshold + trend logic in Decision Fusion Engine |
| 3. Optimal irrigation schedule | Fusion engine + relay/pump — this is a **closed loop**, not just advisory: system can act |
| 4. Drought/flood/heat/disease-outbreak risk | Rain sensor + water-level sensor (flood/tank), BME280 (heat/VPD), disease trend (outbreak) all feed anomaly rules |
| 4. Localized field-level alerts | Per-zone ESP32 identity tagged on every reading → per-zone alerts |
| 5. On-device processing, low connectivity | Entire vision + decision pipeline runs on Qualcomm RB3 Gen 2 (QCS6490 + Hexagon NPU) locally; LoRa needs no internet; SQLite buffers offline |
| 5. Low-latency alerts | Local buzzer/LED at field node reacts to ESP32's own pre-alert flag *before* even waiting for gateway round-trip — this is your "still works if LoRa link itself is briefly down" answer |
| 6. Irrigate now/delay, disease/pest/heat/flood alerts | Decision Fusion Engine output categories, directly matching PS wording |
| 6. App / local display / SMS | Mobile app (FastConnect 6700 Wi-Fi 6E) + local display + Quectel BG95 (Qualcomm MDM9205) SMS — all three channels present |
| 7. Historical trends, field performance, yield-risk forecasting | Local SQLite (offline) + cloud time-series DB (when synced) + heuristic yield-risk index |
| 8. Scalable (smallholder → enterprise) | Per-zone marginal cost ~₹2,500-3,000; one gateway can serve multiple ESP32 zones; multi-gateway → cooperative dashboard |
| 8. Integration with weather data, farm equipment, irrigation systems | Weather API hook at cloud tier; relay/pump is itself direct irrigation-equipment integration; relay interface generalizes to other actuators (valves, sprinklers) |

---

## 4. Decision Fusion Engine — Full Logic (Closed-Loop Version)

```python
# Runs on Qualcomm® Robotics RB3 Gen 2 (Qualcomm Linux / Python runtime), triggered on new sensor batch or new inference result

def decide(zone_state):
    actions = []

    # --- Safety interlocks first, always override everything else ---
    if zone_state.water_level_pct < 10:
        actions.append(("PUMP", "OFF", "Water source critically low — pump disabled to prevent dry-run damage"))
        return prioritize(actions)  # hard stop, nothing else matters

    if zone_state.rain_detected:
        actions.append(("PUMP", "OFF", "Rain detected — irrigation paused"))
        actions.append(("ALERT", "Flood-risk watch" if zone_state.water_level_pct > 85 else None))

    # --- Irrigation logic ---
    if not zone_state.rain_detected and zone_state.water_level_pct > 15:
        if zone_state.soil_moisture_avg < zone_state.crop_moisture_threshold_low:
            if zone_state.et0_forecast_high and not zone_state.rain_forecast_48h:
                actions.append(("PUMP", "ON", "Irrigate now"))
        elif zone_state.soil_moisture_avg > zone_state.crop_moisture_threshold_high:
            actions.append(("PUMP", "OFF", "Delay irrigation — risk of waterlogging"))

    # --- Vision-based alerts (multi-signal confirmation, no single-frame trigger) ---
    if zone_state.disease_confidence_trend(window=3) > 0.7:
        actions.append(("ALERT", f"Possible disease detected: {zone_state.disease_label}"))

    if zone_state.pest_count_trend(window=3, direction="increasing"):
        actions.append(("ALERT", "Pest activity increasing — scout field within 24h"))

    if zone_state.nutrient_deficiency_confidence > 0.65:
        actions.append(("ALERT", f"Possible {zone_state.nutrient_label} deficiency — consider corrective fertilization"))

    # --- Environmental risk ---
    if zone_state.temp_above_threshold_hours >= 3:
        actions.append(("ALERT", "Heat-stress warning"))

    return prioritize(actions)  # de-dupe, rate-limit to 1 alert/type/day, rank by severity
```

---

## 5. Communication Protocol Design

**ESP32 → Qualcomm® RB3 Gen 2 (LoRa):**
- Payload kept small and binary/CBOR-encoded (not verbose JSON) to respect LoRa's low bandwidth and airtime regulations.
- Structure: `{zone_id, timestamp, soil_moisture[2], temp, humidity, rain_flag, water_level_pct, battery_pct, local_prealert_flag}`
- ESP32 also carries a **minimal local rule check** (e.g., soil moisture below emergency threshold) so it can flash its own buzzer/LED immediately, without waiting on the gateway.

**Qualcomm® RB3 Gen 2 → Cloud (when connectivity available):**
- MQTT over TLS via FastConnect 6700 Wi-Fi 6E or Quectel BG95 4G/LTE-M — designed for intermittent connections with built-in QoS 1 retry.
- Store-and-forward: unsent messages queue in local SQLite; a background sync worker flushes the queue whenever a connection check succeeds.

**Qualcomm® RB3 Gen 2 → Quectel BG95 / MDM9205 (SMS):**
- AT-command interface over `/dev/ttyUSB2` (or high-speed UART); keep messages short, plain-language, and template-based in local Indic languages.

---

## 6. Mobile App & Dashboard (Software Layer)

- **Mobile app:** offline-first local database, syncs directly with the gateway over Qualcomm FastConnect™ 6700 Wi-Fi 6E local hotspot (zero cellular required) or cloud.
- **Dashboard:** time-series charts per zone, weighted yield-risk index, and water/pesticide-savings tracker comparing pump run-time and spot treatments against baseline.

---

## 7. What to Rehearse for the Demo

1. **The kill-switch moment:** disconnect gateway WiFi/4G live — closed loop continues unaffected.
2. **The safety interlock moment:** simulate low water level and show dry-run protection lock.
3. **Traceability:** demonstrate every PS requirement is backed by working code and hardware.
