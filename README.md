# ⚠️ Forbidden Circuit: Garage Door Safety Sensor Simulator

![WARNING](https://img.shields.io/badge/WARNING-DANGEROUS-red?style=for-the-badge)
![Use At Your Own Risk](https://img.shields.io/badge/USE_AT-YOUR_OWN_RISK-orange?style=for-the-badge)

## 🚨 CRITICAL SAFETY WARNINGS 🚨

**THIS PROJECT IS POTENTIALLY DANGEROUS AND CAN CAUSE SERIOUS INJURY OR DEATH**

### ⚠️ READ THIS BEFORE PROCEEDING ⚠️

This project allows you to **bypass or simulate** garage door safety sensors. These sensors exist to **PREVENT CRUSHING INJURIES AND DEATH**.

**DANGERS INCLUDE:**
- 🚫 **CRUSHING HAZARDS**: Garage doors can crush people, pets, vehicles, and property
- 🚫 **INJURY OR DEATH**: Children and pets are especially vulnerable
- 🚫 **LIABILITY**: You may be held legally responsible for injuries or damage
- 🚫 **INSURANCE**: Your homeowner's insurance may not cover incidents involving bypassed safety devices
- 🚫 **CODE VIOLATIONS**: May violate local building codes and safety regulations
- 🚫 **WARRANTY VOID**: Will likely void your garage door opener warranty

### 🛑 DISCLAIMER

**BY USING THIS CODE, YOU ACKNOWLEDGE AND ACCEPT:**

1. This project is for **EDUCATIONAL AND TESTING PURPOSES ONLY**
2. You assume **ALL RISK AND LIABILITY** for any injuries, deaths, property damage, or other consequences
3. The author(s) are **NOT RESPONSIBLE** for any harm, damage, or legal issues arising from use of this code
4. This may **VIOLATE SAFETY REGULATIONS** in your jurisdiction
5. You will **NEVER LEAVE THIS DEVICE INSTALLED** during normal garage door operation with people present
6. You understand that **GARAGE DOORS KILL PEOPLE** when safety systems fail

### ⚖️ LEGAL NOTICE

This code is provided "AS IS" without warranty of any kind. Use at your own risk. The author(s) disclaim all liability for injuries, deaths, property damage, legal issues, or any other consequences resulting from the use or misuse of this project.

**IF YOU ARE NOT COMFORTABLE WITH THESE RISKS, DO NOT USE THIS PROJECT.**

---

## 📋 What This Does

This Arduino sketch simulates the electrical output of Chamberlain/LiftMaster garage door safety sensors, specifically the supervision pulse signal used for fault detection.

### Purpose
- Testing garage door opener logic boards
- Troubleshooting sensor issues
- Understanding how safety sensor supervision works
- **NOT FOR BYPASSING SAFETY SYSTEMS DURING NORMAL USE**

### How It Works
Chamberlain safety sensors use a **pulsed supervision signal** (~500Hz):
- **Beam Clear**: Continuous pulses (1ms HIGH, 1ms LOW)
- **Beam Blocked**: Output stays LOW (no pulses)
- **Fault/Disconnected**: No pulses detected by opener

The opener monitors these pulses to detect sensor faults, ensuring the safety system is operational.

---

## 🔧 Hardware Requirements

- **Arduino Uno** (or compatible)
- **XY-MOS MOSFET Module** (for voltage switching)
- **Pushbutton** (for manual testing)
- **Chamberlain/LiftMaster garage door opener** (tested with LW3000EV)
- Jumper wires
- Optional: LED for visual indication

---

## 📐 Wiring

See [WIRING.md](WIRING.md) for detailed connection instructions.

**CRITICAL:** Never connect garage door opener voltage (12V) directly to Arduino pins! Use the MOSFET module.

### Basic Connections:
- **Arduino Pin 2**: Pushbutton to GND (simulates obstruction)
- **Arduino Pin 3**: MOSFET module SIG pin
- **Arduino Pin 13**: LED indicator (built-in)
- **MOSFET Module**: Switches opener's 12V safely

---

## 🚀 Installation

### Prerequisites
- [Arduino CLI](https://arduino.github.io/arduino-cli/) installed
- Arduino AVR core installed: `arduino-cli core install arduino:avr`

### Compile and Upload

```powershell
# Navigate to the project directory
cd garage_door_sensor_simulator

# Compile the sketch
arduino-cli compile --fqbn arduino:avr:uno .

# List available boards
arduino-cli board list

# Upload to Arduino (replace COM7 with your port)
arduino-cli upload -p COM7 --fqbn arduino:avr:uno .
```

### Arduino IDE
1. Open `garage_door_sensor_simulator.ino` in Arduino IDE
2. Select **Tools > Board > Arduino Uno**
3. Select **Tools > Port > [Your COM Port]**
4. Click **Upload**

---

## 🎮 Usage

### Serial Commands (9600 baud)
- `C` or `1` - Beam CLEAR (pulses active)
- `B` or `0` - Beam BLOCKED (no pulses)
- `T` - Toggle state
- `A` - Auto-test mode (toggles every 2 seconds)
- `S` - Stop auto-test
- `?` - Show current status

### Physical Controls
- **Button on Pin 2**: Press to toggle between clear/blocked states
- **LED on Pin 13**: ON = beam clear (pulsing), OFF = blocked

### Pulse Configuration
Default pulse timing is ~500Hz (1ms HIGH, 1ms LOW). Adjust if needed:
```cpp
const unsigned long PULSE_HIGH_MICROS = 1000;  // 1ms HIGH
const unsigned long PULSE_LOW_MICROS = 1000;   // 1ms LOW
```

---

## 🧪 Testing Guidelines

### Safe Testing Procedure:
1. ✅ **DISCONNECT THE DOOR** from the opener trolley (pull red release handle)
2. ✅ **ENSURE AREA IS CLEAR** of all people, pets, and objects
3. ✅ Connect Arduino simulator to opener
4. ✅ Test opener response to clear/blocked signals
5. ✅ **ALWAYS RECONNECT REAL SENSORS** before normal operation
6. ✅ **NEVER** leave simulator connected during normal door use

### What to Test:
- Opener responds to pulsing signal (door attempts to move)
- Opener stops when pulses cease (blocked signal)
- Opener flashes error when no signal present
- LED indicators match expected states

---

## 🐛 Troubleshooting

### Opener doesn't respond:
- Check MOSFET module connections
- Verify common ground between Arduino and opener
- Check pulse frequency (use oscilloscope if available)
- Ensure opener is not in error/lockout mode

### Motor flashes but doesn't move:
- This may indicate encoder failure (001D7742-7), not sensor issue
- Reset opener (see Chamberlain manual)
- Check for error code flash patterns

### Pulses not generating:
- Check Serial Monitor for status messages
- Verify Arduino is powered and running
- Check pin 3 output with multimeter/oscilloscope

---

## 📚 Technical Details

### Pulse Timing
- **Frequency**: ~500Hz (2ms period)
- **Duty Cycle**: 50% (1ms HIGH, 1ms LOW)
- **Voltage**: 5V from Arduino → 12V via MOSFET

### Memory Usage
- Program: ~3,800 bytes (11% of Arduino Uno)
- RAM: ~204 bytes (9% of Arduino Uno)

### Compatibility
Tested with Chamberlain/LiftMaster models:
- LW3000EV
- Should work with most Security+ 2.0 openers

---

## 🤝 Contributing

This is a "Forbidden Circuit" project - use extreme caution. If you improve safety features or documentation, pull requests are welcome.

**Please ensure all contributions maintain or enhance safety warnings.**

---

## 📄 License

MIT License - See [LICENSE](LICENSE) file

**Note**: This license does NOT grant permission to violate safety regulations or assume liability for your actions.

---

## 🆘 Support

**For safety concerns or proper sensor replacement, contact:**
- Chamberlain/LiftMaster: 1-800-528-9131
- Licensed garage door technician
- Local building inspector

**Do not use this project as a substitute for properly functioning safety sensors.**

---

## 🙏 Final Warning

**Garage doors are the largest moving object in most homes. When safety systems fail, people die.**

This project is a tool for understanding and testing garage door electronics. It is **NOT** a permanent solution, safety bypass, or replacement for working sensors.

**If your safety sensors are broken, REPLACE THEM. Do not bypass them.**

Your family's safety is worth more than the cost of new sensors.

---

*This is a "Forbidden Circuit" - a potentially dangerous electronic project that requires extreme caution and understanding of the risks involved.*

**YOU HAVE BEEN WARNED. ⚠️**
