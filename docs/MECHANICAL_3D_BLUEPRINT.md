# Smart Farming Assistant — Mechanical & 3D Industrial Design Blueprint
## Engineering Specification, Enclosure Layout, Thermal Architecture & Dimension Drawings (SIH 2026)

---

## 1. Overview & Mechanical Design Objectives
The Smart Farming Assistant comprises two physical outdoor units designed to operate continuously in harsh agricultural environments (monsoon rain, high humidity, ambient dust, solar UV exposure, and ambient temperatures up to 48°C):

1. **Central Edge Gateway Unit**: Houses the Qualcomm® Robotics RB3 Gen 2 Dev Kit (QCS6490 SoC with integrated Hexagon™ 15+ TOPS NPU), Sony IMX577 camera module, Quectel BG95 cellular module (Qualcomm® MDM9205), SX1278 LoRa receiver, TXB0108 level shifter, and 12V opto-isolated relay.
2. **Field Sensor Node Unit**: Houses the ESP32 microcontroller, SX1278 LoRa transceiver, TP4056 solar charge management board, and 18650 Li-ion battery sled, interfacing with external probes via IP68 cable glands.

```
       CENTRAL EDGE GATEWAY (IP65)                     FIELD SENSOR NODE (IP65)
┌────────────────────────────────────────┐          ┌──────────────────────────┐
│  [OLED]   [Camera Optical Window]  [LoRa]│          │ [Status LED]      [LoRa] │
│  ┌──────────────────────────────────┐  │          │  ┌────────────────────┐  │
│  │ Qualcomm® RB3 Gen 2 (QCS6490)    │  │          │  │ ESP32 + TP4056     │  │
│  │ (Hexagon™ NPU + Level Shifter)   │  │          │  │ 18650 Battery Sled │  │
│  └──────────────────────────────────┘  │          │  └────────────────────┘  │
│  [BG95 Cellular] [12V Relay] [Vent]    │          │ [PG7 Gland: Soil] [PG7: US]│
│  [PG9 Gland: 12V In] [PG9: Pump Out]   │          │ [Louvered BME280 Chamber]│
└──────────────────┬─────────────────────┘          └────────────┬─────────────┘
                   │                                             │
             [Pole Clamp]                                  [Ground Stake]
```

### Visual 3D CAD Blueprint Renders
* **Central Edge Gateway 3D Blueprint**: `docs/images/gateway_3d_blueprint.jpg`
* **Field Sensor Node 3D Blueprint**: `docs/images/sensor_node_3d.jpg`
* **Interactive 3D WebGL Viewer**: Open `simulation/master_system_command_center.html` (Tab 3) in any browser to rotate 360°, inspect exploded views, and examine dimensional calipers.

---

## 2. Central Edge Gateway — Mechanical Architecture & Dimensions

### 2.1. Physical Dimensions & Enclosure Envelope
- **Enclosure Type**: Hinged Industrial IP65 Weatherproof Junction Box with Polycarbonate Translucent/Clear Lid.
- **External Dimensions**: **$220\text{ mm (H)} \times 170\text{ mm (W)} \times 85\text{ mm (D)}$**.
- **Internal Usable Cavity**: $200\text{ mm} \times 150\text{ mm} \times 75\text{ mm}$.
- **Wall Thickness**: $3.5\text{ mm}$ UV-stabilized Polycarbonate/ABS blend (flame retardant UL94-V0).
- **Ingress Protection**: **IP65 certified** (EPDM cellular rubber perimeter tongue-and-groove gasket).
- **Mounting Style**: Dual galvanized steel U-bolt pole clamps for $32-50\text{ mm}$ ($1.25"-2"$) agricultural galvanized iron (GI) field poles.

---

### 2.2. Internal Standoff Layout & Coordinate Map (Grid Reference from Bottom-Left)

```
Y (Height = 200mm)
▲
│  [CAM WINDOW]                     [LoRa SMA Port]
│  X=35-65, Y=145-175               X=135, Y=180
│  ┌──────────────┐                 ┌──────────────┐
│  │ Sony IMX577  │                 │ SX1278 LoRa  │
│  └──────────────┘                 └──────────────┘
│
│  [QUALCOMM RB3 GEN 2 BOARD]       [Quectel BG95 Modem]
│  X=20, Y=50 (85mm x 56mm footprint)X=115, Y=115
│  Standoffs: M2.5 x 8mm Brass
│
│  [TXB0108 Level Shifter]          [12V Opto Relay]
│  X=20, Y=15                       X=85, Y=15
│  (1.8V to 3.3V/5V)                (Flyback Diode)
│
│  [PG9: 12V DC Solar In]           [PG9: 12V Pump Out]   [Gore Vent]
│  X=30, Y=0 (Base)                 X=90, Y=0 (Base)      X=135, Y=0
└─────────────────────────────────────────────────────────────► X (Width = 150mm)
```

#### Detailed Mechanical Standoff Specification:
1. **Compute Sub-Chassis (Qualcomm® Robotics RB3 Gen 2 Dev Kit)**:
   - Four M2.5 threaded brass inserts molded into the enclosure base plate at:
     - $(x_1, y_1) = (20.0, 50.0)\text{ mm}$
     - $(x_2, y_2) = (78.0, 50.0)\text{ mm}$
     - $(x_3, y_3) = (20.0, 106.0)\text{ mm}$
     - $(x_4, y_4) = (78.0, 106.0)\text{ mm}$
   - **Stack Height**:
     - Base to RB3 Gen 2 PCB: $6\text{ mm}$ brass standoff.
     - Single-board integrated SoC (QCS6490): No add-on NPU HAT stack required! The Hexagon NPU is on-chip, reducing total assembly height by $15\text{ mm}$ compared to dual-board Pi+HAT configurations.
2. **Camera Optical Assembly**:
   - Positioned in upper quadrant $(x=50, y=160)$ tilted downwards at **$15^\circ$ fixed elevation** to frame the crop canopy.
   - Front enclosure lid features a $32\text{ mm}$ diameter cutout sealed with **$2.0\text{ mm}$ anti-reflective (AR) coated borosilicate optical glass** and an NBR O-ring seal to prevent lens distortion and moisture ingress.
3. **External Port Cutouts (Base Gland Plate)**:
   - $2\times$ **PG9 Cable Glands** ($15.2\text{ mm}$ borehole): Cable diameter range $4-8\text{ mm}$ (12V solar input and 12V pump relay drive).
   - $1\times$ **M12 Gore-Tex Protective Breather Vent**: Prevents internal condensation cycles caused by day/night temperature swings while blocking liquid water ingress (IP67 vent rating).
   - $2\times$ **SMA Female Bulkhead Cutouts** (Upper right side wall): Weatherproof O-ring SMA connectors for external LoRa whip antenna ($868\text{ MHz}$) and cellular antenna ($2\text{G/LTE-M}$).

---

### 2.3. Thermal CFD & Heat Dissipation Strategy
* **Thermal Heat Sources (Qualcomm 6nm Architecture)**:
  * Qualcomm QCS6490 Octa-Core Kryo 670 CPU ($2.7\text{ GHz}$): $3.5\text{ W}$ peak.
  * Qualcomm Hexagon™ Tensor NPU (15+ TOPS): $1.2\text{ W}$ peak during batch vision inference.
  * Quectel BG95 (Qualcomm MDM9205): $0.8\text{ W}$ burst.
  * Total peak heat load: $\approx 5.5\text{ W}$ (40% lower than Pi 5 + discrete NPU); Average continuous load: $\approx 2.8\text{ W}$.
* **Passive Dissipation Architecture**:
  * Anodized aluminum heatsink with gap filler pad ($6.0\text{ W/m}\cdot\text{K}$) routing SoC heat directly to an internal aluminum chassis plate.
  * Completely fanless operation possible, eliminating mechanical fan failure risks in dusty agricultural fields.
  * Internal air circulation chamber with Gore membrane for thermal equilibration without outdoor dust exposure.

---

## 3. Field Sensor Node — Mechanical Architecture & Dimensions

### 3.1. Physical Dimensions & Enclosure Envelope
- **Enclosure Type**: Heavy-duty IP65 Compact Polycarbonate Box with Stainless Steel Screws.
- **External Dimensions**: **$130\text{ mm (H)} \times 95\text{ mm (W)} \times 55\text{ mm (D)}$**.
- **Internal Usable Cavity**: $115\text{ mm} \times 80\text{ mm} \times 45\text{ mm}$.
- **Mounting Mechanism**: Integrated rear snap-fit bracket for a $1.2\text{ m}$ fiberglass/GI field ground stake inserted directly into the soil bed.

---

### 3.2. Internal Layout & Sensor Compartmentalization

```
┌──────────────────────────────────────────────────┐
│  FIELD SENSOR NODE TOP COMPARTMENT (Hermetic IP65)│
│                                                  │
│  ┌────────────────────────┐  ┌────────────────┐  │
│  │ 18650 Li-ion Sled      │  │ ESP32-WROOM-32 │  │
│  │ (2600 mAh 3.7V)        │  │ Development Brd│  │
│  │ + TP4056 Solar Charger │  │ + SX1278 LoRa  │  │
│  └────────────────────────┘  └────────────────┘  │
│                                                  │
│  [PG7 Gland 1]       [PG7 Gland 2]   [PG7 Gland 3]│
│  Dual Moisture       Ultrasonic      5V Solar     │
│  Probes (10/30cm)    JSN-SR04T Cable Inflow Cable │
└───────────────────────┬──────────────────────────┘
                        │
┌───────────────────────▼──────────────────────────┐
│  BOTTOM ISOLATED COMPARTMENT (Vented Louvered)   │
│                                                  │
│  ┌─────────────────────────────────────────────┐ │
│  │ BME280 Ambient Sensor Module                 │ │
│  │ (Shielded from direct solar radiation & rain │ │
│  │  via downward-angled Stevenson screen fins) │ │
│  └─────────────────────────────────────────────┘ │
└──────────────────────────────────────────────────┘
```

#### Sensor Cable Management:
1. **Dual Capacitive Soil Moisture Probes**:
   - $3\text{ m}$ shielded 3-core silicone cables ($VCC$, $GND$, $Signal$) routed through PG7 IP68 glands.
   - Probes potted with marine-grade polyurethane epoxy around top electronic headers, leaving only the capacitive fiberglass blades exposed to soil moisture.
2. **JSN-SR04T Waterproof Ultrasonic Sensor**:
   - Heavy-duty $2.5\text{ m}$ coaxial lead with waterproof transducer head mounted directly above the open well / storage tank lid via an M20 nylon locknut.
3. **BME280 Environmental Isolation**:
   - Located in a separate bottom louvered compartment (mini-Stevenson screen). This isolates the sensor from the heat generated by the ESP32 and battery charging circuit while allowing natural airflow for accurate ambient humidity and temperature readings.

---

## 4. Exploded Assembly View & Bill of Mechanical Materials (BOMM)

```mermaid
graph TD
    subgraph ExplodedGateway["Central Edge Gateway Exploded Stack"]
        LID["1. Transparent Polycarbonate Lid (IP65, 4x M4 Thumbscrews)"]
        O_RING["2. EPDM Neoprene Rubber Sealing Gasket"]
        CAM_GLASS["3. Borosilicate AR Optical Lens Window + O-Ring"]
        OLED_SCR["4. 0.96 Inch OLED Display Panel Mount"]
        
        LEVEL_SHIFTER["5. TXB0108 1.8V to 3.3V/5V Bidirectional Level Shifter"]
        RB3_BRD["6. Qualcomm® Robotics RB3 Gen 2 Dev Kit (QCS6490 SoC)"]
        CHASSIS["7. Internal Aluminum Mounting Sub-Plate & Heatsink"]
        
        BG95_MOD["8. Quectel BG95 Cellular Module (Qualcomm MDM9205)"]
        RELAY_MOD["9. Opto-Isolated 12V Relay Block"]
        BASE_BOX["10. UV-Resistant Polycarbonate Main Enclosure"]
        
        GLANDS["11. 2x PG9 Cable Glands + 1x Gore M12 Breather"]
        POLE_MNT["12. Galvanized Steel U-Bolt Mast Clamp Assembly"]

        LID --> O_RING --> CHASSIS
        LID -.-> CAM_GLASS
        LID -.-> OLED_SCR
        CHASSIS --> LEVEL_SHIFTER --> RB3_BRD --> BASE_BOX
        CHASSIS --> BG95_MOD & RELAY_MOD
        BASE_BOX --> GLANDS
        BASE_BOX --> POLE_MNT
    end
```

### Complete Mechanical Bill of Materials (BOMM)
| Item # | Part Description | Material / Standard | Qty | Purpose |
|---|---|---|---|---|
| **M1** | IP65 Hinged Enclosure Box ($220\times 170\times 85\text{ mm}$) | Polycarbonate / ABS (UL94-V0) | 1 | Main Gateway weather housing |
| **M2** | IP65 Sensor Enclosure Box ($130\times 95\times 55\text{ mm}$) | Polycarbonate / ABS | 1 | Field Node weather housing |
| **M3** | Optical Window Glass ($\varnothing 32\text{ mm} \times 2\text{ mm}$) | Borosilicate Glass (Double AR Coated) | 1 | Lens window for Sony IMX577 |
| **M4** | Gore-Tex M12 Protective Vent | ePTFE membrane in Polyamide 6 body | 2 | Moisture/pressure equilibration |
| **M5** | Cable Glands PG9 (4-8mm cable) | Nickel-plated brass / Nylon IP68 | 2 | Gateway power & pump output |
| **M6** | Cable Glands PG7 (3-6.5mm cable) | Nylon PA66 IP68 | 3 | Node sensor probe pass-throughs |
| **M7** | Hex Standoffs M2.5 $\times 8\text{ mm}$ & $6\text{ mm}$ | Brass (CuZn39Pb3) | 16 | RB3 Gen 2, Level Shifter, and sensor standoffs |
| **M8** | Machine Screws M2.5 $\times 6\text{ mm}$ Pan Head | Stainless Steel 304 | 24 | PCB retention |
| **M9** | U-Bolt Mast Clamp ($38-52\text{ mm}$) | Galvanized Steel with backing plate | 2 | Pole mounting on agricultural pipe |
| **M10** | Thermal Gap Filler Pad ($1.5\text{ mm}$) | Silicone elastomer ($6\text{ W/m}\cdot\text{K}$) | 2 | Heat dissipation to sub-chassis |
| **M11** | EPDM Cellular Rubber Gasket Strip | EPDM Sponge Rubber | $1.2\text{ m}$ | Lid seal against water ingress |

---

## 5. 3D Printing & Injection Molding Guidelines

If prototyping enclosures using rapid additive manufacturing before industrial tooling:
* **Recommended Filament**: **ASA (Acrylonitrile Styrene Acrylate)** or **PETG-CF (Carbon Fiber Reinforced PETG)**.
  * *Why NOT PLA?* PLA deforms under outdoor agricultural summer temperatures ($>55^\circ\text{C}$ enclosure interior in direct sunlight) and degrades rapidly under UV radiation within 3 months.
  * *Why ASA?* Outstanding UV stability, rain resistance, high glass transition temperature ($T_g \approx 100^\circ\text{C}$), and high mechanical tensile strength.
* **Slicer Settings for Waterproofing**:
  * Wall Line Count / Perimeters: $\ge 4$ walls (ensures airtight, watertight shell).
  * Top/Bottom Layers: $\ge 5$ solid layers.
  * Infill: $30\%$ Gyroid infill for isotropic structural rigidity.
  * Print Temperature: $255^\circ\text{C}$; Bed: $95^\circ\text{C}$.
* **Post-Processing**: Apply an acetone vapor smoothing pass (for ASA) or an exterior coat of polyurethane UV-blocking clear enamel to seal micro-gaps between layer lines.

---

*This blueprint provides the exact mechanical, spatial, and thermal engineering specifications required to manufacture, 3D print, and assemble both units for SIH 2026.*
