#include <Arduino.h>

struct PinMapping {
  const char *name;
  int pin;
};

struct Step {
  const char *attr;
  long value;
};

// =========================================================================================
// 1. PIN DEFINITIONS
// Here we link a human-readable name to a physical Arduino pin number.
// =========================================================================================
PinMapping myPins[] = {
    {"fan", 4},    // Connect the relay or MOSFET for the fan to digital pin 4
    {"smoke", 12}  // Connect the smoke machine trigger to digital pin 12
};

// =========================================================================================
// 2. PRE-SEQUENCE (Startup Tasks)
// This list runs exactly once when the Arduino powers on.
// Use this for "priming" hardware or testing components.
// =========================================================================================
Step preSequence[] = {
    {"fan", 1},      // Start the fan to clear any stagnant air
    {"wait", 3000},  // Keep fan running for 3 seconds
    {"fan", 0},      // Turn fan off
    {"wait", 500}    // Brief pause before entering the main loop
};

// =========================================================================================
// 3. MAIN SEQUENCE (Infinite Loop)
// This list repeats forever. Once the last step finishes, it restarts at Step 1.
// =========================================================================================
Step mainSequence[] = {
    {"smoke", 1},    // Trigger smoke
    {"wait", 1000},  // Duration of smoke burst (1s)
    {"smoke", 0},    // Stop smoke
    {"fan", 1},      // Start fan to disperse the smoke
    {"wait", 2000},  // Duration of fan (2s)
    {"fan", 0},      // Stop fan
    {"wait", 500},   // Small gap
    {"fan", 1},      // Turn both components on at the same time
    {"smoke", 1},
    {"wait", 2000},  // Run both for 2 seconds
    {"fan", 0},      // Turn both off
    {"smoke", 0},
    {"wait", 1000}   // Wait 1s before starting the whole sequence over again
};

// =========================================================================================
// EXECUTION LOGIC || No need for changes
// =========================================================================================

int getPinByName(const char *name) {
  for (unsigned int i = 0; i < sizeof(myPins) / sizeof(myPins[0]); i++) {
    if (strcmp(myPins[i].name, name) == 0) return myPins[i].pin;
  }
  return -1;
}

void executeStep(Step s) {
  if (strcmp(s.attr, "wait") == 0) {
    long remaining = s.value;
    while (remaining > 0) {
      Serial.print("\r[WAITING] ");
      Serial.print(remaining / 1000.0, 1);
      Serial.print("s remaining...          "); 
      
      delay(100);
      remaining -= 100;
    }
    Serial.println();
  }
  else {
    int pin = getPinByName(s.attr);
    if (pin != -1) {
      digitalWrite(pin, s.value); 
      Serial.print("Action: [");
      Serial.print(s.attr);
      Serial.print("] -> ");
      Serial.println(s.value == 1 ? "ON" : "OFF");
    } else {
      Serial.print("\nERROR: '");
      Serial.print(s.attr);
      Serial.println("' unknown.");
    }
  }
}

void setup() {
  Serial.begin(57600);
  
  for (unsigned int i = 0; i < sizeof(myPins) / sizeof(myPins[0]); i++) {
    pinMode(myPins[i].pin, OUTPUT);
    digitalWrite(myPins[i].pin, LOW);
  }

  Serial.println(">>> STARTING PRE-SEQUENCE <<<");
  for (unsigned int i = 0; i < sizeof(preSequence) / sizeof(preSequence[0]); i++) {
    executeStep(preSequence[i]);
  }
  Serial.println(">>> PRE-SEQUENCE FINISHED <<<\n");
}

void loop() {
  static int cycleCount = 1;
  Serial.print("--- Loop Cycle #");
  Serial.print(cycleCount++);
  Serial.println(" ---");

  for (unsigned int i = 0; i < sizeof(mainSequence) / sizeof(mainSequence[0]); i++) {
    executeStep(mainSequence[i]);
  }

  if (cycleCount > 20000) {
    Serial.println("[Limit Reached]: Resetting Cycle Counter to 1. (Real Limit would be 32,767)");
    cycleCount = 1;
  }
  
  Serial.println("--- Cycle Complete ---\n");
  delay(500); 
}