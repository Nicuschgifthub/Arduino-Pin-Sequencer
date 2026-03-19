#include <Arduino.h>

struct PinMapping
{
  const char *name;
  int pin;
};

struct Step
{
  const char *name;
  unsigned long pulse;
};

// =========================================================================================
// PIN-ZUORDNUNG (PinMapping)
// Hier verknüpfst du einen Namen mit einer Pin-Nummer auf dem Aruino Uno.
// =========================================================================================
PinMapping myPins[] = {
    {"smoke", 4},
    {"wait", 12}}; // Dieser Pin wird für "Pausen" genutzt

// =========================================================================================
// STARTUP-SEQUENZ (startupSequence)
// Syntax: {"Name", Dauer_An}
// =========================================================================================
Step startupSequence[] = {
    {"wait", 100}, // Minimaler Einschalt-Check
};

// =========================================================================================
// HAUPTSCHLEIFE (mainLoop)
// Syntax: {"Name der Funktion", Dauer_An}
// =========================================================================================
Step mainLoop[] = {
    {"wait", 8000},
    {"smoke", 500},
    {"wait", 22000},
    {"smoke", 2000},
    {"wait", 37000},
    {"smoke", 400},
    {"wait", 15000},
    {"smoke", 100},
    {"wait", 32000},
    {"smoke", 300},
    {"wait", 5000},
    {"smoke", 1500},
    {"wait", 28000},
    {"smoke", 200},
    {"wait", 12000},
    {"smoke", 3000},
    {"wait", 49000},
    {"smoke", 600},
    {"wait", 17000},
    {"smoke", 100}};

// =========================================================================================
// Alles weitere is der Programm Code damit alles was du oben definiert hast
// auch ausgeführt wird.
// Hier weiter unten muss nichts veraendert werden
// =========================================================================================

void countdown(const char *label, unsigned long ms)
{
  unsigned long start = millis();
  while (millis() - start < ms)
  {
    float remaining = (ms - (millis() - start)) / 1000.0;

    Serial.print("\r[");
    Serial.print(label);
    Serial.print("] running for: ");
    Serial.print(remaining, 1);
    Serial.print("s    ");

    delay(100);
  }
  Serial.println();
}

int getPinByName(const char *name)
{
  for (unsigned int i = 0; i < sizeof(myPins) / sizeof(myPins[0]); i++)
  {
    if (strcmp(myPins[i].name, name) == 0)
    {
      return myPins[i].pin;
    }
  }
  return -1;
}

void executeStep(Step s)
{
  int pin = getPinByName(s.name);

  if (pin != -1)
  {
    digitalWrite(pin, HIGH);
    countdown(s.name, s.pulse);
    digitalWrite(pin, LOW);
  }
  else
  {
    Serial.print("Error: Name not found -> ");
    Serial.print(s.name);
    Serial.println(" <- check your setup pin definitions and or your Sequences");
  }
}

void setup()
{
  Serial.begin(57600);

  for (unsigned int i = 0; i < sizeof(myPins) / sizeof(myPins[0]); i++)
  {
    pinMode(myPins[i].pin, OUTPUT);
    digitalWrite(myPins[i].pin, LOW);
  }

  Serial.println("--- Startup Sequence ---");
  for (unsigned int i = 0; i < sizeof(startupSequence) / sizeof(Step); i++)
  {
    executeStep(startupSequence[i]);
  }
}

void loop()
{
  Serial.println("--- Loop Start ---");
  for (unsigned int i = 0; i < sizeof(mainLoop) / sizeof(Step); i++)
  {
    executeStep(mainLoop[i]);
  }
}