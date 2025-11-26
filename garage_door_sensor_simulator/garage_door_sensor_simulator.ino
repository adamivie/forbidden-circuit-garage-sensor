/*
 * Chamberlain Garage Door Safety Sensor Simulator
 * 
 * This sketch simulates the output of a Chamberlain garage door safety sensor.
 * Chamberlain sensors use a PULSED signal for supervision:
 * - Beam CLEAR: Continuous pulses at ~500Hz (approximately 1ms HIGH, 1ms LOW)
 * - Beam BLOCKED: No pulses (stays LOW)
 * - FAULT/Disconnected: No pulses or stays HIGH
 * 
 * The pulsing provides supervision - the opener can detect if the sensor is
 * disconnected or malfunctioning (no pulses = fault).
 * 
 * Hardware:
 * - Arduino Uno
 * - XY-MOS MOSFET module (for switching higher voltage if needed)
 * - Optional: LED indicator for visual feedback
 * 
 * Connections:
 * - Digital Pin 2: Pushbutton (simulate beam blocked)
 * - Digital Pin 3: MOSFET module signal input (PWM capable pin)
 * - Digital Pin 13: Built-in LED indicator (or external LED)
 * 
 * MOSFET Module Connections:
 * - VIN: Connect to garage door opener power supply (typically 12V from opener)
 * - GND: Connect to common ground
 * - SIG: Connect to Arduino Pin 3
 * - OUT+/-: Connect to garage door opener sensor input terminals
 * 
 * Operation:
 * - By default, sensor outputs PULSES (beam clear)
 * - Press button to simulate blocked beam (output LOW, no pulses)
 * - Can also be controlled via Serial commands
 */

// Pin definitions
const int BUTTON_PIN = 2;          // Pushbutton to simulate obstruction
const int SENSOR_OUTPUT_PIN = 3;   // Output to MOSFET module (controls sensor signal)
const int LED_INDICATOR = 13;      // LED indicator (built-in or external)

// Pulse timing for supervision signal
// Chamberlain typically uses ~500Hz (2ms period: 1ms HIGH, 1ms LOW)
const unsigned long PULSE_HIGH_MICROS = 1000;  // 1ms HIGH
const unsigned long PULSE_LOW_MICROS = 1000;   // 1ms LOW

// Sensor states
bool beamClear = true;             // true = clear (pulses), false = blocked (no pulses)
bool lastButtonState = HIGH;       // Button state tracking (INPUT_PULLUP = HIGH when not pressed)
bool buttonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;  // Debounce time in milliseconds

// Pulse generation variables
bool pulseState = LOW;
unsigned long lastPulseTime = 0;

// Auto-test mode variables
bool autoTestMode = false;
unsigned long autoTestInterval = 2000;  // Toggle every 2 seconds in auto-test
unsigned long lastAutoTestTime = 0;

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  
  // Configure pins
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // Button with internal pull-up resistor
  pinMode(SENSOR_OUTPUT_PIN, OUTPUT);
  pinMode(LED_INDICATOR, OUTPUT);
  
  // Set initial state (beam clear = pulsing)
  updateLEDIndicator();
  lastPulseTime = micros();
  
  // Print startup message
  Serial.println(F("================================="));
  Serial.println(F("Chamberlain Sensor Simulator"));
  Serial.println(F("Supervision Pulse Mode"));
  Serial.println(F("================================="));
  Serial.println(F("Commands:"));
  Serial.println(F("  'C' or '1' - Beam CLEAR (pulses)"));
  Serial.println(F("  'B' or '0' - Beam BLOCKED (no pulses)"));
  Serial.println(F("  'T' - Toggle state"));
  Serial.println(F("  'A' - Auto-test mode (toggle every 2s)"));
  Serial.println(F("  'S' - Stop auto-test"));
  Serial.println(F("  '?' - Status"));
  Serial.println(F("================================="));
  Serial.print(F("Pulse frequency: ~"));
  Serial.print(1000000.0 / (PULSE_HIGH_MICROS + PULSE_LOW_MICROS));
  Serial.println(F(" Hz"));
  Serial.println(F("================================="));
  printStatus();
}

void loop() {
  // Generate pulse signal if beam is clear
  if (beamClear) {
    generatePulse();
  } else {
    // Beam blocked - keep output LOW (no pulses)
    digitalWrite(SENSOR_OUTPUT_PIN, LOW);
  }
  
  // Handle manual button input
  handleButton();
  
  // Handle serial commands
  handleSerialCommands();
  
  // Handle auto-test mode
  if (autoTestMode) {
    unsigned long currentTime = millis();
    if (currentTime - lastAutoTestTime >= autoTestInterval) {
      lastAutoTestTime = currentTime;
      beamClear = !beamClear;  // Toggle state
      updateLEDIndicator();
      Serial.print(F("Auto-test: "));
      printStatus();
    }
  }
}

// Generate supervision pulse signal (~500Hz)
void generatePulse() {
  unsigned long currentMicros = micros();
  
  if (pulseState == LOW) {
    // Currently LOW, check if it's time to go HIGH
    if (currentMicros - lastPulseTime >= PULSE_LOW_MICROS) {
      pulseState = HIGH;
      digitalWrite(SENSOR_OUTPUT_PIN, HIGH);
      lastPulseTime = currentMicros;
    }
  } else {
    // Currently HIGH, check if it's time to go LOW
    if (currentMicros - lastPulseTime >= PULSE_HIGH_MICROS) {
      pulseState = LOW;
      digitalWrite(SENSOR_OUTPUT_PIN, LOW);
      lastPulseTime = currentMicros;
    }
  }
}

// Handle button press with debouncing
void handleButton() {
  int reading = digitalRead(BUTTON_PIN);
  
  // Check if button state changed
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }
  
  // If enough time has passed, accept the reading
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // If button state has changed
    if (reading != buttonState) {
      buttonState = reading;
      
      // Button pressed (LOW because of INPUT_PULLUP)
      if (buttonState == LOW) {
        beamClear = !beamClear;  // Toggle state
        updateLEDIndicator();
        Serial.print(F("Button pressed: "));
        printStatus();
        
        // Disable auto-test if it was running
        if (autoTestMode) {
          autoTestMode = false;
          Serial.println(F("Auto-test stopped"));
        }
      }
    }
  }
  
  lastButtonState = reading;
}

// Handle serial commands
void handleSerialCommands() {
  if (Serial.available() > 0) {
    char command = Serial.read();
    command = toupper(command);  // Convert to uppercase
    
    // Clear any remaining characters in buffer
    while (Serial.available() > 0) {
      Serial.read();
    }
    
    bool stateChanged = false;
    
    switch (command) {
      case 'C':  // Clear
      case '1':
        if (!beamClear) {
          beamClear = true;
          stateChanged = true;
        }
        autoTestMode = false;
        break;
        
      case 'B':  // Blocked
      case '0':
        if (beamClear) {
          beamClear = false;
          stateChanged = true;
        }
        autoTestMode = false;
        break;
        
      case 'T':  // Toggle
        beamClear = !beamClear;
        stateChanged = true;
        autoTestMode = false;
        break;
        
      case 'A':  // Auto-test mode
        autoTestMode = true;
        lastAutoTestTime = millis();
        Serial.println(F("Auto-test mode enabled"));
        printStatus();
        break;
        
      case 'S':  // Stop auto-test
        if (autoTestMode) {
          autoTestMode = false;
          Serial.println(F("Auto-test mode disabled"));
        }
        printStatus();
        break;
        
      case '?':  // Status
        printStatus();
        break;
        
      default:
        // Ignore unknown commands
        break;
    }
    
    if (stateChanged) {
      updateLEDIndicator();
      printStatus();
    }
  }
}

// Update the LED indicator (separate from pulse generation)
void updateLEDIndicator() {
  if (beamClear) {
    digitalWrite(LED_INDICATOR, HIGH);  // LED ON = safe/pulsing
  } else {
    digitalWrite(LED_INDICATOR, LOW);   // LED OFF = blocked
  }
}

// Print current status
void printStatus() {
  Serial.print(F("Status: "));
  if (beamClear) {
    Serial.println(F("CLEAR (Pulsing ~500Hz) - Supervision OK"));
  } else {
    Serial.println(F("BLOCKED - Output LOW (No pulses)"));
  }
}
