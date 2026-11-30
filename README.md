<div align="center">

# 🤖 Discrete-IC Digital Logic FSM Rover Controller
### *FSM-Driven Hardware Navigation Controller for Tri-Axis Autonomous IR Rovers*

![Digital Logic](https://img.shields.io/badge/Architecture-Discrete_Digital_Logic-1E78D2?style=for-the-badge)
![FSM](https://img.shields.io/badge/Control-Hardware_FSM-14213D?style=for-the-badge)
![Arduino](https://img.shields.io/badge/Telemetry-Arduino_Uno-3FA7C4?style=for-the-badge&logo=arduino&logoColor=white)
![Status](https://img.shields.io/badge/Verification-8%2F8_States_Verified-2EA043?style=for-the-badge)

**Discrete digital logic navigation controller**—an FSM-driven hardware obstacle-avoidance system using combinational logic, a D flip-flop turn latch, and a monostable hold timer to eliminate mid-turn sensor oscillation.

[📄 Project Report (PDF)](./report.pdf) · [💻 Arduino Diagnostic Sketch](./rover_monitor.ino) · [📐 LaTeX Source](./main.tex)

</div>

---

## 🎯 Why Hardware-Only Control?

Basic reactive obstacle-avoiding rovers suffer from **mid-turn oscillation**: the moment a rover starts turning, its IR sensors sweep past the obstacle, causing combinational logic to immediately drop the turn command before the maneuver finishes.

Instead of relying on microcontroller polling or software `delay()` loops, this system solves turn instability **entirely in discrete digital hardware**:
- **Zero software control latency:** Movement decisions are evaluated instantaneously through Boolean combinational gates.
- **Deterministic turn locking:** A sequential D flip-flop paired with a monostable hold timer locks active turn commands (`TL` / `TR`) for **~4 seconds**, ensuring smooth turns regardless of mid-maneuver sensor changes.
- **Decoupled diagnostics:** An **Arduino Uno** operates purely in parallel for active-LOW level inversion, LED visual feedback, and 9600-baud serial telemetry.

---

## 🏗️ System Architecture

```text
                    ┌──────────────────────────────────────────────────────────┐
                    │               NAVIGATION PATH (PURE HARDWARE)             │
                    │                                                          │
┌─────────────┐     │  ┌───────────────┐   ┌──────────┐   ┌─────────────────┐  │   ┌──────────────┐
│ IR Sensors  ├─────┼─►│ Combinational ├──►│ Trigger  ├──►│ Sequential Lock ├─┼──►│   Commands   │
│  (F, L, R)  │     │  │  Logic Gates  │   │ TL + TR  │   │ D-FF + Monostab │  │   │ FWD/TL/TR/REV│
└──────┬──────┘     │  └───────────────┘   └──────────┘   └─────────────────┘  │   └──────────────┘
       │            └──────────────────────────────────────────────────────────┘
       │
       │            ┌──────────────────────────────────────────────────────────┐
       │            │             MONITORING PATH (ARDUINO UNO)                │
       │            │                                                          │
       └────────────┼─►[ Pins D2, D3, D4 ] ──► [ LEDs D8, D9, D10 ] ──► [ Serial Monitor @ 9600 ]
                    └──────────────────────────────────────────────────────────┘
