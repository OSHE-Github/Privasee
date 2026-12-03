#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ============================================================
// PIN SETTINGS
// ============================================================

// Sensors and peripherals
const int IRAnalogPin = 2;
const int RFAnalogPin = 6;  // 6 not 9
const int buzz_pin = 0;
const int buttonPin = 10;

// SD card SPI pins
const int SD_SCK = 27;
const int SD_MISO = 3;
const int SD_MOSI = 4;
const int SD_CS = 5;

// LCD VARIABLES
#define LCD_SDA 23
#define LCD_SCL 24

#define LCD_COLUMNS 16
#define LCD_ROWS 2

LiquidCrystal_I2C lcd(0x27, LCD_COLUMNS, LCD_ROWS);

// ============================================================
// SD CARD VARIABLES
// ============================================================

char filename[40];
File dataFile;
bool SDconn = false;

// ============================================================
// IR SENSOR STATE VARIABLES
// ============================================================

int baseline = 0;
int noise = 0;
bool calibrated = false;
unsigned long lastIRcall = 0;
unsigned long lastTrigger = 0;
const unsigned long triggerCooldown = 500;
const int readEntries = 100;
const int sampleDelayUS = 50;

// Hardcoded 1,200+ ADC count floor combined with calibrated noise
const int irMinDelta = 1200;
const int minCalibratedNoise = 10;

// ============================================================
// SYSTEM GLOBALS
// ============================================================

// Mode selection: 1 = IR, 2 = RF, 3 = WiFi
int button = 0;

const unsigned long buttonDebounce = 250;
bool lastButtonState = HIGH;
unsigned long lastButtonPress = 0;

const int maxVolume = 100;

// ============================================================
// FUNCTION DECLARATIONS
// ============================================================

void SDsetup();
void SDwrite(float Baseline, float Error_Value, unsigned long time, String module);
void checkModeButton();
void writeToScreen(const char* line1, const char* line2);
void calibrateIR();
bool IR();
void displayIRDetected(int baselineVal, int deltaVal);
void RF();

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(115200);
  delay(500);

  Wifi.begin

  pinMode(RFAnalogPin, INPUT);

  Serial.println();
  Serial.println("==============================");
  Serial.println("       PRIVASEE STARTUP       ");
  Serial.println("==============================");

  // ==========================================================
  // LCD SETUP
  // ==========================================================

  Wire.begin(LCD_SDA, LCD_SCL);

  lcd.init();
  lcd.backlight();

  writeToScreen("PRIVASEE", "System Starting");
  delay(1000);

  // ==========================================================
  // BUTTON SETUP
  // ==========================================================

  pinMode(buttonPin, INPUT_PULLUP);
  lastButtonState = digitalRead(buttonPin);

  Serial.println("Button initialized.");

  writeToScreen("BUTTON READY", "Initializing...");
  delay(500);

  // ==========================================================
  // BUZZER SETUP
  // ==========================================================

  pinMode(buzz_pin, OUTPUT);

  analogWrite(buzz_pin, maxVolume);
  delay(100);
  analogWrite(buzz_pin, 0);

  writeToScreen("BUZZER READY", "Initializing SD");
  delay(500);

  button = 0;

  Serial.println("Ready. Press button to change modes.");

  // ==========================================================
  // SD CARD INITIALIZATION
  // ==========================================================

  SDsetup();

  // Startup buzzer confirmation
  if (SDconn) {

    analogWrite(buzz_pin, maxVolume);
    delay(100);
    analogWrite(buzz_pin, 0);

    writeToScreen("SYSTEM READY", "SD CARD READY");

  } else {

    writeToScreen("SYSTEM READY", "SD CARD ERROR");
  }

  delay(1500);

  // ==========================================================
  // IR CALIBRATION
  // ==========================================================

  if (IRAnalogPin >= 0) {
    writeToScreen("IR Calibration", "Keep Area Clear");
    delay(2000);
    calibrateIR();
    writeToScreen("IR DONE", "");
    delay(1500);

    analogWrite(buzz_pin, maxVolume);
    delay(150);
    analogWrite(buzz_pin, 0);
  }

  writeToScreen("PRIVASEE READY", "Select Mode");
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {

  checkModeButton();

  // Mode 1: IR Detection
  if (button == 1) {

    if (millis() - lastIRcall >= 50) {
      IR();
      lastIRcall = millis();
    }

  }

  // Mode 2: RF Detection
  else if (button == 2) {
    RF();
  }

  // Mode 3: WiFi Monitoring
  else if (button == 3) {

    IR();
  //    delay(100);
    RF();
//    delay(100);
  }
}

// ============================================================
// LCD DISPLAY FUNCTION
// ============================================================

void writeToScreen(const char* line1, const char* line2) {

  lcd.setCursor(0, 0);
  lcd.print("                ");

  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print("                ");

  lcd.setCursor(0, 1);
  lcd.print(line2);
}

// ============================================================
// BUTTON MODE SELECTION
// ============================================================

void checkModeButton() {

  bool currentButtonState = digitalRead(buttonPin);

  // INPUT_PULLUP means a pressed button reads LOW.
  if (currentButtonState == LOW && lastButtonState == HIGH) {

    if (millis() - lastButtonPress > buttonDebounce) {

      lastButtonPress = millis();

      button++;

      if (button > 3) {
        button = 1;
      }

      Serial.println();
      Serial.println("==============================");

      switch (button) {

        case 1:

          Serial.println("MODE 1: IR");

          writeToScreen("IR MODE ACTIVE", "Scanning...");

          break;

        case 2:

          Serial.println("MODE 2: RF");

          writeToScreen("RF MODE ACTIVE", "Scanning...");

          break;

        case 3:

          Serial.println("Both.");

          writeToScreen("RF/IR", "ONLINE");

          break;
      }

      Serial.println("==============================");
    }
  }

  lastButtonState = currentButtonState;
}

// ============================================================
// SD CARD INITIALIZATION
// ============================================================

void SDsetup() {

  Serial.println();
  Serial.println("--- SD CARD INITIALIZATION ---");

  SDconn = false;

  writeToScreen("SD INITIALIZING", "Please Wait...");

  // Initialize SPI using your PCB pin assignments.
  Serial.println("Initializing SPI...");

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  Serial.println("SPI initialized.");

  // Initialize SD card at a slower clock for troubleshooting.
  Serial.println("Attempting SD.begin() at 400 kHz...");

  if (!SD.begin(SD_CS, SPI, 400000)) {

    Serial.println("ERROR: SD card failed to connect.");
    Serial.println("Check card, wiring, power, and SPI pins.");

    writeToScreen("SD CARD ERROR", "Check Connection");

    SDconn = false;
    return;
  }

  Serial.println("SD card connected!");

  writeToScreen("SD CARD FOUND", "Checking Card...");

  // Display card type.
  uint8_t cardType = SD.cardType();

  if (cardType == CARD_NONE) {

    Serial.println("ERROR: No SD card detected.");

    writeToScreen("NO SD CARD", "Check Card");

    SDconn = false;
    return;

  } else if (cardType == CARD_MMC) {

    Serial.println("Card type: MMC");

  } else if (cardType == CARD_SD) {

    Serial.println("Card type: SDSC");

  } else if (cardType == CARD_SDHC) {

    Serial.println("Card type: SDHC/SDXC");
  }

  // Display card capacity.
  uint64_t cardSize = SD.cardSize() / (1024 * 1024);

  Serial.print("Card size: ");
  Serial.print(cardSize);
  Serial.println(" MB");

  // ==========================================================
  // CREATE PRIVASEE DIRECTORY
  // ==========================================================

  writeToScreen("SD DIRECTORY", "Checking Files...");

  Serial.println("Checking Privasee directory...");

  if (!SD.exists("/Privasee")) {

    if (SD.mkdir("/Privasee")) {

      Serial.println("Created /Privasee directory.");

    } else {

      Serial.println("ERROR: Could not create directory.");

      writeToScreen("DIRECTORY ERROR", "Cannot Create");

      SDconn = false;
      return;
    }

  } else {

    Serial.println("Privasee directory already exists.");
  }

  // ==========================================================
  // GENERATE A UNIQUE LOG FILE NAME
  // ==========================================================

  int i = 1;

  while (i < 1000) {

    snprintf(filename, sizeof(filename),
             "/Privasee/log_%02d.txt", i);

    if (!SD.exists(filename)) {
      break;
    }

    i++;
  }

  if (i >= 1000) {

    Serial.println("ERROR: No available log filenames.");

    writeToScreen("LOG FILE ERROR", "No Names Left");

    SDconn = false;
    return;
  }

  Serial.print("Creating log file: ");
  Serial.println(filename);

  writeToScreen("CREATING LOG", "Please Wait...");

  // ==========================================================
  // OPEN LOG FILE
  // ==========================================================

  dataFile = SD.open(filename, FILE_WRITE);

  if (!dataFile) {

    Serial.println("ERROR: Could not open log file.");

    writeToScreen("LOG FILE ERROR", "Cannot Open File");

    SDconn = false;
    return;
  }

  dataFile.println("Timestamp, Baseline, Error_Value, Module");
  dataFile.flush();

  Serial.println("Log file created successfully.");

  writeToScreen("SD CARD READY", "Logging Enabled");
  delay(1000);

  SDconn = true;

  Serial.println("SD CARD READY.");
  Serial.println("------------------------------");
}

// ============================================================
// WRITE DATA TO SD CARD
// ============================================================

void SDwrite(float Baseline, float Error_Value, unsigned long time, String module) {

  if (!SDconn) {

    Serial.println("ERROR: SD card is not connected.");

    writeToScreen("SD CARD ERROR", "Logging Failed");

    return;
  }

  if (!dataFile) {

    Serial.println("ERROR: Log file is not open.");

    writeToScreen("LOG FILE ERROR", "Logging Failed");

    return;
  }

  Serial.println("SDwrite");

  // Timestamp
  dataFile.print(time);
  dataFile.print(", ");

  // Baseline
  dataFile.print(Baseline);
  dataFile.print(", ");

  // Error value
  dataFile.print(Error_Value);
  dataFile.print(", ");

  // Module
  dataFile.println(module);

  // Ensure data is written to the card.
  dataFile.flush();

  Serial.println("Data written to SD card.");

  writeToScreen("DATA LOGGED", module.c_str());
}

// ============================================================
// IR CALIBRATION & DETECTION
// ============================================================

void calibrateIR() {
  if (IRAnalogPin < 0) {
    Serial.println("IR sensor not configured. Skipping calibration.");
    return;
  }

  long sum = 0;
  int minVal = 4095;
  int maxVal = 0;

  Serial.println("Starting IR calibration...");
  writeToScreen("IR Calibration", "Keep Area Clear");

  // Sample over 1 second (500 samples * 2ms) to filter out AC lighting flicker
  for (int i = 0; i < 500; i++) {
    int val = analogRead(IRAnalogPin);
    sum += val;

    if (val < minVal) {
      minVal = val;
    }
    if (val > maxVal) {
      maxVal = val;
    }

    delay(2);
  }

  baseline = sum / 500;

  // Measure environmental spread during calibration
  noise = maxVal - minVal;
  if (noise < minCalibratedNoise) {
    noise = minCalibratedNoise;
  }

  calibrated = true;

  Serial.println("Calibration complete:");
  Serial.print("Baseline: ");
  Serial.println(baseline);
  Serial.print("Noise Floor: ");
  Serial.println(noise);
}

bool IR() {
  if (!calibrated || IRAnalogPin < 0) {
    if (buzz_pin >= 0) analogWrite(buzz_pin, maxVolume);
    return false;
  }

  // Enforce cooldown between triggers
  if (millis() - lastTrigger < triggerCooldown) {
    if (buzz_pin >= 0) analogWrite(buzz_pin, 0);
    return false;
  }

  int maxVal = 0;
  int minVal = 4095;

  // Fast sampling window
  for (int i = 0; i < readEntries; i++) {
    int val = analogRead(IRAnalogPin);

    if (val > maxVal) maxVal = val;
    if (val < minVal) minVal = val;

    delayMicroseconds(sampleDelayUS);
  }

  int peak = maxVal - baseline;
  int dip = baseline - minVal;

  // Combine calibrated environmental noise with hardcoded 1,200+ threshold
  int calibratedThresh = (noise * 4) + 50;
  int threshold = max(irMinDelta, calibratedThresh);
  int deltaMag = (peak >= dip) ? peak : dip;

  if (peak >= threshold || dip >= threshold) {
    Serial.println("DETECTED IR");
    Serial.print("Base: ");
    Serial.print(baseline);
    Serial.print(" | Noise: ");
    Serial.print(noise);
    Serial.print(" | Peak: ");
    Serial.print(peak);
    Serial.print(" | Dip: ");
    Serial.print(dip);
    Serial.print(" | Delta: ");
    Serial.print(deltaMag);
    Serial.print(" | Thresh: ");
    Serial.println(threshold);

    // Scale buzzer intensity from threshold up to maxVolume
    int extra = deltaMag - threshold;
    int span = max(1, 4095 - threshold);
    int buzzVal = map(constrain(extra, 0, span), 0, span, 30, maxVolume);
    buzzVal = constrain(buzzVal, 0, maxVolume);

    if (buzz_pin >= 0) {
      analogWrite(buzz_pin, buzzVal);
    }

    lastTrigger = millis();

    SDwrite(baseline, deltaMag, lastTrigger, "IR");
    displayIRDetected(baseline, deltaMag);
    delay(25);

    if (buzz_pin >= 0) {
      analogWrite(buzz_pin, 0);
    }

    return true;
  }

  // Clear buzzer if no trigger
  if (buzz_pin >= 0) {
    analogWrite(buzz_pin, 0);
  }

  return false;
}

void displayIRDetected(int baselineVal, int deltaVal) {
  char line1[17] = "IR DETECTED!";
  char line2[17];

  snprintf(line2, sizeof(line2), "B:%d D:%d", baselineVal, deltaVal);

  writeToScreen(line1, line2);
  delay(500);

  writeToScreen("IR MODE ACTIVE", "Scanning...");
}

void RF() {
  //ESP C5 conversion same as C6
  //if (digitalRead(buttonPin) == HIGH) {
  //checkModeButton();
  //return;
  //}
  int value = analogRead(RFAnalogPin);
  double Vin = value * 3.3 / 4095.0;
  char line1[17] = "";
  char line2[17] = "";
  //printing to LCD

  snprintf(line1, sizeof(line1), "RF Reading: %1.3f", Vin);
  if (Vin < 1.32) {

   //Serial.println(Vin);

    return;
  }  //timer loop
  snprintf(line2, sizeof(line2), "RF : DETECTED");
  delay(100);

  Serial.println(line1);
  writeToScreen(line1, line2);
  SDwrite(1.3, Vin, millis(), "RF");
  analogWrite(buzz_pin, maxVolume);
  //writeToScreen("RF DETECTED", line1);
  delay(500);
  analogWrite(buzz_pin, 0);
}
// ============================================================
// END
// ============================================================
