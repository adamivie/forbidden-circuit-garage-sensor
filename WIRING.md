# 🔌 Wiring Guide

## ⚠️ SAFETY FIRST

**DANGER - HIGH VOLTAGE**: Garage door openers use 120V AC mains power. The control board uses 12V DC. **Always disconnect power before working on the opener.**

**NEVER connect 12V directly to Arduino pins!** Use the MOSFET module as described below.

---

## 📦 Required Components

| Component | Quantity | Notes |
|-----------|----------|-------|
| Arduino Uno | 1 | Or compatible board |
| XY-MOS MOSFET Module | 1 | For voltage level switching |
| Pushbutton | 1 | Normally open, momentary |
| Jumper wires | Several | Male-to-male and male-to-female |
| Optional: LED | 1 | External indicator (or use built-in on pin 13) |
| Optional: Resistor | 1 | 220-330Ω for external LED |

---

## 🔧 XY-MOS MOSFET Module

The XY-MOS module safely switches the garage door opener's 12V signal using the Arduino's 5V logic.

### Module Terminals:
- **VIN (+) / VIN (-)**: Input power (12V from opener)
- **SIG**: Control signal from Arduino (5V logic)
- **OUT (+) / OUT (-)**: Switched output (to opener)

### Module Operation:
- When **SIG is HIGH**: OUT connects VIN (passes signal)
- When **SIG is LOW**: OUT disconnects VIN (blocks signal)

---

## 🏠 LiftMaster LW3000EV Opener Terminals

### Safety Sensor Terminals (on opener logic board):
- **White wires (×2)**: +12V power to sensors
- **Black wires (×2)**: Ground/signal return from sensors

One white/black pair goes to the transmitter (sender), the other pair goes to the receiver.

### Other Terminals (DO NOT MODIFY):
- **Red + White**: Wall button/control panel
- **Antenna**: For remotes
- **Motor**: Direct motor connection
- **Encoder**: Motor position sensor (001D7742-7)

---

## 🔌 Wiring Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                    GARAGE DOOR OPENER (LW3000EV)                │
│                                                                 │
│   ┌──────────────────────────────────────┐                      │
│   │      SAFETY SENSOR TERMINALS         │                      │
│   │                                      │                      │
│   │   GREY 1    WHITE 1  WHITE 2  BLACK 2│                      │
│   └──────┬──────────┬────────────────────┘                      │
│          │          │                                           │
└──────────┼──────────┼───────────────────────────────────────────┘
           │          │
           │          │         ┌──────────────────────┐
           │          └─────────┤ VIN (+)              │
           │                    │                      │
           └────────────────────┤ VIN (-)   XY-MOS     │
                                │           MOSFET     │
                    ┌───────────┤ SIG       MODULE     │
                    │           │                      │
                    │   ┌───────│ GND                  │
                    │   │       │                      │
                    │   │   ┌───┤ OUT (+)              │
                    │   │   │   │                      │
                    │   │   └───┤ OUT (-)              │
                    │   │       └──────────────────────┘
                    │   │  
                    │   │  
                    │   │    
                    │   └────────────────────────────────────────────────────┐
                    │                                                        │
┌───────────────────┼─────────────────────────────────────────────┐          │
│                   │           ARDUINO UNO                       │          │
│                   │                                             │          │
│               ┌───┴────┐                                        │          │
│               │ Pin 3  │  (MOSFET TRIG / PWM - Pulse output)    │          │
│               │        │                                        │          │
│               │ Pin 2  ├─────┐                                  │          │
│               │        │     │  ┌──────┐                        │          │
│               │        │     └──┤ BUTTON│──┐                    │          │
│               │        │        └──────┘   │                    │          │
│               │  GND   ├───────────────────┴─── To MOSFET GND ──│──────────┘ 
│               │        │                                        │
│               │ Pin 13 ├────────── Built-in LED indicator       │
│               │        │                                        │
│               │  5V    │  (Optional: power external components) │
│               └────────┘                                        │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

---

## 📝 Step-by-Step Connection

### Step 1: Prepare Arduino
1. Upload the sketch to Arduino first (before connecting to opener)
2. Test button and LED functionality via Serial Monitor
3. **Disconnect Arduino from computer USB before wiring to opener**

### Step 2: Connect MOSFET Module to Opener
⚠️ **DISCONNECT OPENER FROM MAINS POWER FIRST**

1. Locate WHITE and BLACK sensor terminals on opener logic board
2. Connect **WHITE terminal** to **MOSFET VIN (+)**
3. Connect **BLACK terminal** to **MOSFET VIN (-)**
4. Connect **MOSFET OUT (+)** back to **WHITE terminal** (loop)
5. Connect **MOSFET OUT (-)** back to **BLACK terminal** (loop)

Result: MOSFET sits "in-line" with the sensor circuit

### Step 3: Connect Arduino to MOSFET
1. Connect **Arduino Pin 3** to **MOSFET SIG**
2. Connect **Arduino GND** to **MOSFET GND** (common ground is critical)

### Step 4: Connect Pushbutton
1. Connect one side of button to **Arduino Pin 2**
2. Connect other side of button to **Arduino GND**
3. Arduino uses internal pull-up resistor (no external resistor needed)

### Step 5: Power Arduino
- Use **USB power** from computer or USB power adapter
- OR use **VIN pin** with 7-12V external power supply
- **DO NOT** power Arduino from opener's 12V without proper regulation

### Step 6: Test Setup
1. Reconnect opener to mains power
2. Open Serial Monitor (9600 baud)
3. Verify pulse signal is being generated
4. Press button to simulate blocked sensor
5. Observe opener response

---

## 🔍 Alternative Wiring (NPN Transistor Method)

If you don't have an XY-MOS module, you can use a basic NPN transistor:

### Components Needed:
- NPN transistor (2N2222, 2N3904, or similar)
- 1kΩ resistor (base resistor)
- Optional: 10kΩ pull-down resistor

### Connections:
```
Arduino Pin 3 ──┬── 1kΩ resistor ── Transistor BASE
                │
Arduino GND ────┴─────────────────── Transistor EMITTER ── Opener BLACK

Opener WHITE ──────────────────────── Transistor COLLECTOR
```

When Pin 3 is HIGH, transistor conducts, connecting WHITE to BLACK (beam clear).
When Pin 3 is LOW, transistor is off, disconnecting signal (beam blocked).

---

## ⚡ Voltage Levels

| Point | Voltage | Notes |
|-------|---------|-------|
| Opener WHITE terminal | ~12V DC | From opener power supply |
| Opener BLACK terminal | 0V (GND) | Return path |
| Arduino Pin 3 output | 5V / 0V | Logic level pulses |
| MOSFET SIG input | 5V / 0V | Triggered by Arduino |
| MOSFET OUT | 12V / 0V | Switched by SIG |

**CRITICAL**: Arduino I/O pins are **5V maximum**. Never connect 12V directly!

---

## 🧪 Testing Procedure

### Before Connecting to Opener:
1. ✅ Upload sketch to Arduino
2. ✅ Test via Serial Monitor
3. ✅ Verify button toggles state
4. ✅ Check pin 3 output with multimeter (should pulse 0-5V when clear)

### After Connecting to Opener:
1. ✅ **Disconnect trolley from door** (pull red emergency release)
2. ✅ Clear area of people and objects
3. ✅ Power up system
4. ✅ Observe opener response to clear/blocked signals
5. ✅ Test with Serial commands
6. ✅ **DO NOT reconnect door until real sensors are restored**

---

## 🐛 Troubleshooting

### Opener doesn't respond:
- ✅ Check common ground between Arduino and opener
- ✅ Verify MOSFET connections (VIN, SIG, OUT)
- ✅ Measure voltage at opener terminals (should be ~12V)
- ✅ Check Serial Monitor for proper pulse generation
- ✅ Try power cycling opener

### Arduino resets when opener activates:
- ⚠️ Power supply issue - use separate power for Arduino
- ⚠️ Ground loop - ensure single common ground point

### Erratic behavior:
- ⚠️ Check all ground connections
- ⚠️ Keep wires short to reduce interference
- ⚠️ Ensure proper MOSFET switching

### MOSFET gets hot:
- ⚠️ MOSFET may be undersized
- ⚠️ Check for short circuits
- ⚠️ Ensure proper voltage ratings

---

## 📏 Wire Specifications

- **Hookup wire**: 22-24 AWG solid or stranded
- **Length**: Keep wires as short as practical
- **Insulation**: Use properly insulated wire
- **Connections**: Solder or use quality crimp connectors

---

## 🔒 Final Safety Checklist

Before powering on:
- [ ] Opener unplugged from mains power during wiring
- [ ] No 12V connected directly to Arduino pins
- [ ] Common ground established between Arduino and opener
- [ ] All connections secure and insulated
- [ ] Door disconnected from trolley (emergency release pulled)
- [ ] Area clear of people, pets, and objects
- [ ] Real safety sensors available for reinstallation
- [ ] Emergency stop plan in place

**If you cannot check ALL boxes, DO NOT PROCEED.**

---

## 🆘 Emergency Procedures

**If something goes wrong:**
1. **Immediately unplug opener from mains power**
2. Disconnect Arduino from opener circuit
3. Inspect all connections for shorts or damage
4. Do not reconnect until issue is identified and resolved

**For injuries:**
1. Call emergency services immediately (911 in US)
2. Provide first aid if trained
3. Document the incident

---

## 📞 Support Resources

- **Chamberlain Support**: 1-800-528-9131
- **Licensed Electrician**: For mains wiring concerns
- **Licensed Garage Door Technician**: For professional repair

**DO NOT use this project as a substitute for professional service.**

---

*Remember: This is a "Forbidden Circuit" - handle with extreme care.*

**YOUR SAFETY DEPENDS ON FOLLOWING THESE INSTRUCTIONS EXACTLY. ⚠️**
