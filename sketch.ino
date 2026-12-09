#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int SOLAR = 34, WIND = 35, BATT = 32, RELAY = 26;
const float CUTOFF_V = 11.0;      // load OFF below this
const float RECONNECT_V = 12.0;   // load ON above this

LiquidCrystal_I2C lcd(0x27, 16, 2);
bool loadOn = true;

float readVolt(int pin) {
  return analogRead(pin) * 3.3 / 4095.0 * 4;  // scale to ~13.2V
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Energy Monitor");
  delay(1500);
  lcd.clear();
}

void loop() {
  float solar = readVolt(SOLAR);
  float wind  = readVolt(WIND);
  float batt  = readVolt(BATT);

  if (batt < CUTOFF_V) loadOn = false;
  else if (batt > RECONNECT_V) loadOn = true;
  digitalWrite(RELAY, loadOn ? HIGH : LOW);

  lcd.setCursor(0, 0);
  lcd.print("S:");
  lcd.print(solar, 1);
  lcd.print(" W:");
  lcd.print(wind, 1);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print("B:");
  lcd.print(batt, 1);
  lcd.print(loadOn ? " LOAD:ON " : " LOAD:OFF");

  Serial.printf("Solar:%.1fV Wind:%.1fV Batt:%.1fV Load:%s\n",
                solar, wind, batt, loadOn ? "ON" : "OFF");
  delay(500);
}
