/**
 * ============================================================
 * SMART HOME CONTROLLER – Embedded Systems Project
 * ============================================================
 * 
 * PIN CONFIGURATION:
 *  D2  – PIR Motion Sensor OUT
 *  D3  – DHT22 DATA
 *  D4  – Green button / Security (momentary)
 *  D5  – Red button / Manual Override (LATCHING TOGGLE)
 *  D6  – Blue button / Manual Light (momentary toggle)
 *  D7  – Black button / Manual Fan (momentary toggle)
 *  D8  – 1-Channel Relay IN (Light control)
 *  D9  – Purple LED (Fan indicator)
 *  D10 – Buzzer
 *  D11 – Red LED (Alert indicator)
 *  D12 – Green LED (System status)
 *  D13 – Blue LED (Motion indicator)
 *  A0  – Sensor module AO (LDR analog output)
 *  A4  – LCD SDA
 *  A5  – LCD SCL
 *
 * FEATURES:
 *  - Automatic light: Motion + Dark → ON ; No motion 10s → OFF
 *  - Automatic fan  : Temp > 30°C → ON ; Temp < 28°C → OFF (hysteresis)
 *  - Security alarm : Security mode + Motion → ON
 *  - Manual override: Toggle with red button, then blue/black control light/fan
 *
 * ============================================================
 */

#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// -------------------- PIN DEFINITIONS --------------------
#define PIR_PIN              2
#define DHT_PIN              3
#define SECURITY_SWITCH_PIN  4
#define MANUAL_OVERRIDE_PIN  5
#define MANUAL_LIGHT_PIN     6
#define MANUAL_FAN_PIN       7
#define LIGHT_RELAY_PIN      8
#define FAN_LED_PIN          9
#define BUZZER_PIN           10
#define RED_LED_PIN          11
#define GREEN_LED_PIN        12
#define MOTION_LED_PIN       13
#define LDR_PIN              A0

// -------------------- CONSTANTS --------------------
#define DHT_TYPE             DHT22   // Change to DHT11 if using DHT11
#define LDR_DARK_THRESHOLD   500
#define TEMP_HIGH_THRESHOLD  30.0
#define TEMP_LOW_THRESHOLD   28.0
#define MOTION_TIMEOUT_MS    10000

// LCD I2C address (0x27 or 0x3F)
#define LCD_ADDRESS          0x27
#define LCD_COLUMNS          16
#define LCD_ROWS             2

// -------------------- OBJECTS --------------------
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

// -------------------- STATE VARIABLES --------------------
bool motionDetected = false;
int  ldrValue = 0;
float temperature = 0.0;
float humidity = 0.0;
bool isDark = false;

bool securityMode = false;          // Active while security button held
bool manualOverride = false;        // Latching state (toggled by red button)
bool manualOverrideState = false;   // Internal latching variable
bool lastManualOverrideSwitch = false; // For edge detection

bool manualLightSwitch = false;     // Current state of blue button
bool manualFanSwitch = false;       // Current state of black button

bool lightState = false;
bool fanState = false;
bool securityAlarm = false;
bool manualLightState = false;      // Toggle state for light in manual
bool manualFanState = false;        // Toggle state for fan in manual

unsigned long lastMotionTime = 0;
unsigned long lastScreenChange = 0;
int currentScreen = 0;

// -------------------- SETUP --------------------
void setup() {
  Serial.begin(9600);
  Serial.println("Smart Home Controller – Starting...");

  // Input pins
  pinMode(PIR_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(SECURITY_SWITCH_PIN, INPUT_PULLUP);
  pinMode(MANUAL_OVERRIDE_PIN, INPUT_PULLUP);
  pinMode(MANUAL_LIGHT_PIN, INPUT_PULLUP);
  pinMode(MANUAL_FAN_PIN, INPUT_PULLUP);

  // Output pins
  pinMode(LIGHT_RELAY_PIN, OUTPUT);
  pinMode(FAN_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(MOTION_LED_PIN, OUTPUT);

  // Initial states
  digitalWrite(LIGHT_RELAY_PIN, LOW);
  digitalWrite(FAN_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, HIGH);   // Green ON = system running
  digitalWrite(MOTION_LED_PIN, LOW);

  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Home Ctrl");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();

  Serial.println("System ready.");
}

// -------------------- LOOP --------------------
void loop() {
  readSensors();
  readSwitches();
  applyControlLogic();
  updateDisplay();
  printSerialStatus();
  delay(200);  // Stability delay
}

// -------------------- SENSORS --------------------
void readSensors() {
  // PIR
  motionDetected = digitalRead(PIR_PIN);

  // LDR
  ldrValue = analogRead(LDR_PIN);
  isDark = (ldrValue < LDR_DARK_THRESHOLD);

  // DHT22
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
  }
  // If read fails, keep previous values
}

// -------------------- SWITCHES --------------------
void readSwitches() {
  // Security mode (momentary: active while held)
  securityMode = !digitalRead(SECURITY_SWITCH_PIN);

  // Manual override latching toggle
  bool manualOverrideRaw = !digitalRead(MANUAL_OVERRIDE_PIN);
  if (manualOverrideRaw && !lastManualOverrideSwitch) {
    // Button press detected (rising edge)
    manualOverrideState = !manualOverrideState;
    Serial.print("Manual override: ");
    Serial.println(manualOverrideState ? "ON" : "OFF");
  }
  lastManualOverrideSwitch = manualOverrideRaw;
  manualOverride = manualOverrideState;

  // Manual light and fan buttons (momentary toggles)
  bool lightSw = !digitalRead(MANUAL_LIGHT_PIN);
  bool fanSw   = !digitalRead(MANUAL_FAN_PIN);

  if (lightSw && !manualLightSwitch) {
    manualLightState = !manualLightState;   // Toggle
  }
  if (fanSw && !manualFanSwitch) {
    manualFanState = !manualFanState;       // Toggle
  }
  manualLightSwitch = lightSw;
  manualFanSwitch = fanSw;
}

// -------------------- CONTROL LOGIC --------------------
void applyControlLogic() {
  // Security (highest priority, always active)
  controlSecurity();

  if (manualOverride) {
    // Manual mode: user controls light and fan
    lightState = manualLightState;
    fanState = manualFanState;
  } else {
    // Automatic mode: sensor-based control
    controlAutomaticLight();
    controlAutomaticFan();
  }

  // Apply outputs
  digitalWrite(LIGHT_RELAY_PIN, lightState ? HIGH : LOW);  // Change to LOW:HIGH if relay active-LOW
  digitalWrite(FAN_LED_PIN, fanState ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, securityAlarm ? HIGH : LOW);
  digitalWrite(RED_LED_PIN, securityAlarm ? HIGH : LOW);
  digitalWrite(GREEN_LED_PIN, securityAlarm ? LOW : HIGH);
  digitalWrite(MOTION_LED_PIN, motionDetected ? HIGH : LOW);
}

void controlSecurity() {
  if (securityMode && motionDetected) {
    securityAlarm = true;
  }
  if (!securityMode) {
    securityAlarm = false;
  }
}

void controlAutomaticLight() {
  if (motionDetected && isDark) {
    lightState = true;
    lastMotionTime = millis();
  } else if (!motionDetected && (millis() - lastMotionTime > MOTION_TIMEOUT_MS)) {
    lightState = false;
  }
}

void controlAutomaticFan() {
  if (temperature > TEMP_HIGH_THRESHOLD) {
    fanState = true;
  } else if (temperature < TEMP_LOW_THRESHOLD) {
    fanState = false;
  }
  // Hysteresis: between thresholds, keep current state
}

// -------------------- DISPLAY --------------------
void updateDisplay() {
  // Rotate screen every 3 seconds
  if (millis() - lastScreenChange > 3000) {
    lastScreenChange = millis();
    currentScreen = 1 - currentScreen;
    lcd.clear();
  }

  if (currentScreen == 0) {
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperature, 1);
    lcd.print("C H:");
    lcd.print(humidity, 0);
    lcd.print("%");
    lcd.setCursor(0, 1);
    lcd.print(motionDetected ? "Motion: YES" : "Motion: NO ");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("L:");
    lcd.print(lightState ? "ON " : "OFF");
    lcd.print(" F:");
    lcd.print(fanState ? "ON " : "OFF");
    lcd.print(" M:");
    lcd.print(manualOverride ? "M" : "A");
    lcd.setCursor(0, 1);
    if (securityAlarm) {
      lcd.print("INTRUDER ALERT!");
    } else if (securityMode) {
      lcd.print("Security: ARMED");
    } else {
      lcd.print("Security: SAFE ");
    }
  }
}

// -------------------- SERIAL MONITOR --------------------
void printSerialStatus() {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 1000) {
    lastPrint = millis();
    Serial.println("------ STATUS ------");
    Serial.print("Temp: "); Serial.print(temperature, 1); Serial.println(" C");
    Serial.print("Hum : "); Serial.print(humidity, 0); Serial.println(" %");
    Serial.print("Room: "); Serial.println(isDark ? "DARK" : "BRIGHT");
    Serial.print("Motion: "); Serial.println(motionDetected ? "DETECTED" : "NO");
    Serial.print("Light: "); Serial.println(lightState ? "ON" : "OFF");
    Serial.print("Fan  : "); Serial.println(fanState ? "ON" : "OFF");
    Serial.print("Security: ");
    if (securityAlarm) Serial.println("ALERT!");
    else if (securityMode) Serial.println("ARMED");
    else Serial.println("SAFE");
    Serial.print("Mode: "); Serial.println(manualOverride ? "MANUAL" : "AUTO");
    Serial.println("-------------------\n");
  }
}