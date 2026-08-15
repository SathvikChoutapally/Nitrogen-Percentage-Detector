#include <LiquidCrystal.h>

// LCD setup: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);

// Sensor analog input pins
#define MOISTURE_SENSOR_PIN A0
#define TEMP_SENSOR_PIN A1
#define CONDUCTIVITY_SENSOR_PIN A2

void setup() {
  lcd.begin(16, 2);
  lcd.print("Nitrogen Sensor");
  Serial.begin(9600);
  delay(2000);
  lcd.clear();
}

void loop() {
  // --- Read sensor voltages ---
  float Vm = analogRead(MOISTURE_SENSOR_PIN) * (5.0 / 1023.0);      // Moisture voltage
  float Vt = analogRead(TEMP_SENSOR_PIN) * (5.0 / 1023.0);          // Temp voltage (LM35)
  float Vc = analogRead(CONDUCTIVITY_SENSOR_PIN) * (5.0 / 1023.0);  // Conductivity voltage

  // --- Calculate nitrogen percentage (scaled to 0-2%) ---
  float nitrogen = (20.09 * Vm) + (3.00 * Vc) - (0.020 * Vt) + 21.71;
  nitrogen = nitrogen / 50.0;               // Scale down to ~0-2 range
  nitrogen = constrain(nitrogen, 0.0, 2.0); // Clamp to 0-2%

  // --- Display nitrogen on LCD ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Nitrogen:");
  lcd.setCursor(0, 1);
  lcd.print(nitrogen, 2); // Show 2 decimal places
  lcd.print(" %");

  // --- Output all values to Serial Monitor ---
  Serial.print("Moisture Voltage (Vm): ");
  Serial.print(Vm, 3);
  Serial.print(" V\t");
  Serial.print("Conductivity Voltage (Vc): ");
  Serial.print(Vc, 3);
  Serial.print(" V\t");
  Serial.print("Temp Voltage (Vt): ");
  Serial.print(Vt, 3);
  Serial.print(" V\t");
  Serial.print("Nitrogen %: ");
  Serial.println(nitrogen, 3);

  delay(2000); // Delay between readings
}
