// Capacitor Meter - I2C LCD Edition
// By Omar Mostafa (I2C mod)
//
// Breadboard wiring:
//   Pin 13 --[10K ohm]--+-- A0
//   Pin 11 --[220 ohm]--+
//                       |
//                     [CAP]
//                       |
//                      GND
//
// I2C LCD: SDA -> SDA pin, SCL -> SCL pin (Arduino Uno)
// Change I2C address below if needed (0x27 or 0x3F)

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define PIN_MEASURE    A0
#define PIN_DISCHARGE  11
#define PIN_CHARGE     13
#define R_CHARGE       10000.0

unsigned long startTime;
unsigned long elapsedTime;
float microFarads;

void setup() {
  delay(500);          // wait for power to stabilize
  Serial.begin(9600);
  pinMode(PIN_CHARGE,    OUTPUT); digitalWrite(PIN_CHARGE, LOW);
  pinMode(PIN_DISCHARGE, OUTPUT); digitalWrite(PIN_DISCHARGE, LOW);

  Wire.begin();
  delay(200);
  lcd.init();
  delay(200);
  lcd.init();          // double init fix
  delay(200);
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print(" CAPACITANCE    ");
  lcd.setCursor(0, 1); lcd.print("    METER       ");
  delay(2000);
  lcd.clear();
}

void loop() {
  // --- Charge and measure ---
  lcd.setCursor(0, 0); lcd.print("Measuring...    ");
  lcd.setCursor(0, 1); lcd.print("                ");

  digitalWrite(PIN_DISCHARGE, LOW);
  pinMode(PIN_DISCHARGE, INPUT);

  digitalWrite(PIN_CHARGE, HIGH);
  startTime = micros();

  unsigned long tStart = millis();
  while (analogRead(PIN_MEASURE) < 648) {
    delay(1);
    if (millis() - tStart > 120000UL) {
      digitalWrite(PIN_CHARGE, LOW);
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("  No Cap / OL   ");
      lcd.setCursor(0, 1); lcd.print(" Check wiring!  ");
      delay(2000);
      return;
    }
  }

  elapsedTime = micros() - startTime;
  microFarads = (float)elapsedTime / R_CHARGE;
  digitalWrite(PIN_CHARGE, LOW);

  Serial.print("Elapsed: "); Serial.print(elapsedTime);
  Serial.print(" us  ->  "); Serial.print(microFarads);
  Serial.println(" uF");

  // Auto-range display
  lcd.setCursor(0, 1); lcd.print("                ");
  lcd.setCursor(0, 1);

  if (microFarads >= 1000000.0) {
    lcd.setCursor(0, 0); lcd.print("SCALE:       1F+");
    lcd.setCursor(0, 1); lcd.print(microFarads / 1000000.0, 3);
    lcd.setCursor(14, 1); lcd.print(" F");
  } else if (microFarads >= 1000.0) {
    lcd.setCursor(0, 0); lcd.print("SCALE: 1mF-999mF");
    lcd.setCursor(0, 1); lcd.print(microFarads / 1000.0, 3);
    lcd.setCursor(14, 1); lcd.print("mF");
  } else if (microFarads >= 0.05) {
    lcd.setCursor(0, 0); lcd.print("SCALE:0.05-999uF");
    lcd.setCursor(0, 1); lcd.print(microFarads, 3);
    lcd.setCursor(14, 1); lcd.print("uF");
  } else {
    lcd.setCursor(0, 0); lcd.print("SCALE:  1nF-49nF");
    lcd.setCursor(0, 1); lcd.print(microFarads * 1000.0, 2);
    lcd.setCursor(14, 1); lcd.print("nF");
  }
  delay(4000);

  // --- Discharge ---
  lcd.setCursor(0, 0); lcd.print("Discharging...  ");
  lcd.setCursor(0, 1); lcd.print("                ");

  pinMode(PIN_DISCHARGE, OUTPUT);
  digitalWrite(PIN_DISCHARGE, LOW);
  while (analogRead(PIN_MEASURE) > 5) { delay(1); }
  pinMode(PIN_DISCHARGE, INPUT);

  // --- Final result + freeze ---
  lcd.setCursor(0, 0); lcd.print("Press RESET btn ");
  lcd.setCursor(0, 1); lcd.print("for new measure ");
  delay(2000);

  if (microFarads >= 1000000.0) {
    lcd.setCursor(0, 0); lcd.print("Result:       F ");
    lcd.setCursor(0, 1); lcd.print(microFarads / 1000000.0, 3);
    lcd.setCursor(14, 1); lcd.print(" F");
  } else if (microFarads >= 1000.0) {
    lcd.setCursor(0, 0); lcd.print("Result:      mF ");
    lcd.setCursor(0, 1); lcd.print(microFarads / 1000.0, 3);
    lcd.setCursor(14, 1); lcd.print("mF");
  } else if (microFarads >= 0.05) {
    lcd.setCursor(0, 0); lcd.print("Result:      uF ");
    lcd.setCursor(0, 1); lcd.print(microFarads, 3);
    lcd.setCursor(14, 1); lcd.print("uF");
  } else {
    lcd.setCursor(0, 0); lcd.print("Result:      nF ");
    lcd.setCursor(0, 1); lcd.print(microFarads * 1000.0, 2);
    lcd.setCursor(14, 1); lcd.print("nF");
  }

  while (true) {}
}