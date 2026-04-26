# Arduino Pin Sequencer - Setup Guide

This project allows you to define custom sequences for any number of pins using simple "Name" and "Value" pairs. It includes a live countdown in the Serial Monitor.

This can be used for fans, LEDs, or relays that should be controlled using an Arduino with simple HIGH / LOW pin automation.

---

## 1. Prerequisites & Installation

To use this code, you need a modern development environment. I recommend **Visual Studio Code (VSC)** with the **PlatformIO** extension.

### Step A: Install VS Code
1. Download and install [Visual Studio Code](https://code.visualstudio.com/Download).

### Step B: Install PlatformIO
1. Open VS Code.
2. Click on the **Extensions** icon on the left sidebar (looks like four squares).
3. Search for **"PlatformIO IDE"** and click **Install**.
4. Wait for the installation to finish (it may ask to restart VS Code).

---

## 2. Setting Up the Project
1. **Download the Project**:
   * Click on "Code" then "Download ZIP".
   * Extract the folder.
2. **Open in VS Code**:
   * Open VS Code.
   * Go to **File > Open Folder...** and select your extracted project folder.
3. **Locate the Code**:
   * In the left-hand explorer, open the `src` folder and select `main.cpp`.
   * This is where you customize your `myPins`, `preSequence`, and `mainSequence`.
4. **Check Settings**:
   * Ensure the `platformio.ini` file has the correct `board` setting (e.g., `board = uno`).
   * **Note:** The Serial Monitor speed is set to **57600** baud.

---

## 3. Customizing the Sequence

The code is designed so you only edit the configuration arrays at the top.

### A. Define your Hardware (`PinMapping`)
Map a human-readable name to a physical Arduino Pin.
```cpp
PinMapping myPins[] = {
    {"fan", 4},    // Physical Pin 4 is now named "fan"
    {"smoke", 12}  // Physical Pin 12 is now named "smoke"
};
```

### B. Startup Tasks (preSequence)
This sequence runs only once upon startup. It is useful for adding a delay if your devices require extra time to initialize.
```cpp
Step preSequence[] = {
    {"fan", 1},      // Use "fan" as the direct link to the Physical pin setting it "ON"
    {"wait", 3000},  // Wait 3 seconds
    {"fan", 0}       // Turn "fan" OFF
};
```

### C. Main Loop (mainSequence)
This list repeats forever. Here an Example:
```cpp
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
```