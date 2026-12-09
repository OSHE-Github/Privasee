/*
DISCLAMBER

UNKOWN BUG CAUSING A BOOTLOOP WITH THIS SOFTWARE. MAY BE ANOTHER ISSUE BUT IT HAPPENS AT THE WIIF.BEGIN COMMAND

PLEASE US camera_detector.ino
*/
  #include <SD.h>
  #include <SPI.h>
  #include <Arduino.h>
  #include <LiquidCrystal.h>
  #include <WiFi.h>
  #include "esp_wifi.h"

  // ============================================================
  // WIFI SETTINGS
  // ============================================================

  const char* ssid = "MilfHouse"; // your wifi here
  const char* password = "shortpant372"; // your wifi here  

  // ============================================================
  // DECLARING STEADY VARIABLES
  // ============================================================

  // GPIO Inputs / Outputs
  const int IRAnalogPin = 2;  // IR input pin
  const int RFAnalogPin = 19;  // RF input pin
  const int buzz_pin = 0;     // Pin for buzzer

  //buzzermay cause issues

  // Mode selection button
  // External pull-down resistor connects GPIO to GND.
  // Button connects GPIO to 3.3V when pressed.
  const int buttonPin = 1;
  //may cause issues


  // SD Card
  const int sck = 7;
  const int miso = 21;
  const int mosi = 6;
  const int cs = 8;

  char logFile[32];
  char packetLog[32];

  // LCD pins
  const int LCD_RS = 9;
  const int LCD_EN = 20;
  const int LCD_DB4 = 22;
  const int LCD_DB5 = 23;
  const int LCD_DB6 = 25; // grounded!!!!!!!!!
  const int LCD_DB7 = 20;

  // LCD constructor: RS, EN, D4, D5, D6, D7
  LiquidCrystal lcd(
    LCD_RS,
    LCD_EN,
    LCD_DB4,
    LCD_DB5,
    LCD_DB6,
    LCD_DB7);

  // ============================================================
  // GLOBALS
  // ============================================================

  // IR Variables
  int baseline = 0;
  int noise = 0;
  bool calibrated = false;
  bool sdReady = false;
I would like to use my accommodations for this exam for time and a half.  Please let me know if you need anything else.
  unsigned long lastIRcall = 0;
  unsigned long lastTrigger = 0;
  unsigned long lastButtonPress = 0;

  const int triggerCooldown = 500;

  // Can change for each person
  const int readEntries = 100;
  const int sampleDelayUS = 50;

  // Mode selection
  // Button = 1 : IR
  // Button = 2 : RF
  // Button = 3 : Wi-Fi

  int button = 1;
  bool lastButtonState = LOW;

  // ============================================================
  // WIFI GLOBALS
  // ============================================================

  // Access Point Information
  uint8_t apMac[6] = {0};
  uint8_t monitorChannel = 0;

  bool wifiConnected = false;
  bool wifiMonitoring = false;

  // Traffic Counters
  volatile uint64_t downloadBytes = 0;
  volatile uint64_t uploadBytes = 0;

  volatile uint32_t downloadPackets = 0;
  volatile uint32_t uploadPackets = 0;

  // Protect counters between Wi-Fi callback and main loop
  portMUX_TYPE trafficMux = portMUX_INITIALIZER_UNLOCKED;

  // Traffic display timing
  uint64_t lastDownloadBytes = 0;
  uint64_t lastUploadBytes = 0;

  unsigned long lastWifiUpdate = 0;

  float downloadMbps = 0;
  float uploadMbps = 0;
  float totalMbps = 0;

  // ============================================================
  // FUNCTION DECLARATIONS
  // ============================================================

  void LCD_setup();
  void writeToScreen(const char* line1, const char* line2);
  void checkModeButton();

  void createLogFiles();
  void calibrateIR();
  bool IR();
  void RF();

  void logData(unsigned long time, int value);
  void logEvent(const char* event);

  void powerOn();
  void postCalibrate();

  void connectWiFi();
  void startWifiMonitor();
  void stopWifiMonitor();
  void updateWifiTraffic();
  void wifiSnifferCallback(void* buf, wifi_promiscuous_pkt_type_t type);

  bool macEquals(const uint8_t* a, const uint8_t* b);
  void printMac(const uint8_t* mac);

  // ============================================================
  // SETUP
  // ============================================================

  void setup()
  {
    Serial.begin(921600);

    pinMode(buzz_pin, OUTPUT);
    pinMode(buttonPin, INPUT);

    analogWrite(buzz_pin, 0);

    LCD_setup();

    // Startup jingle
    powerOn();

    // --------------------------------------------------------
    // SD CARD SETUP
    // --------------------------------------------------------

    Serial.println("Initializing SPI...");

    SPI.begin(sck, miso, mosi, cs);

    Serial.println("Initializing SD card...");

    if (!SD.begin(cs, SPI))
    {
      Serial.println("SD card failed!");

      writeToScreen("SD Card Error", "Check Card/Wiring");

      delay(1500);
    }
    else
    {
      uint8_t cardType = SD.cardType();

      if (cardType == CARD_NONE)
      {
        Serial.println("No SD card attached.");

        writeToScreen("No SD Card", "Check Card");

        delay(1500);
      }
      else
      {
        sdReady = true;

        Serial.println("SD card initialized.");

        createLogFiles();
      }
    }

    // --------------------------------------------------------
    // WIFI CONNECTION
    // --------------------------------------------------------

    connectWiFi();

    // --------------------------------------------------------
    // IR CALIBRATION
    // --------------------------------------------------------

    writeToScreen("IR Calibration", "Keep Area Clear");

    calibrateIR();

    // Startup completion sound
    postCalibrate();

    writeToScreen("Privasee Ready", "Mode: IR");

    Serial.println("Ready.");
  }

  // ============================================================
  // MAIN LOOP
  // ============================================================

  void loop()
  {
    checkModeButton();

    // --------------------------------------------------------
    // MODE 1: IR DETECTION
    // --------------------------------------------------------

    if (button == 1)
    {
      if (millis() - lastIRcall >= 50)
      {
        IR();

        lastIRcall = millis();
      }
    }

    // --------------------------------------------------------
    // MODE 2: RF DETECTION
    // --------------------------------------------------------

    else if (button == 2)
    {
      RF();
    }

    // --------------------------------------------------------
    // MODE 3: WIFI TRAFFIC MONITOR
    // --------------------------------------------------------

    else if (button == 3)
    {
      if (wifiConnected)
      {
        updateWifiTraffic();
      }
      else
      {
        analogWrite(buzz_pin, 0);
      }
    }
  }

  // ============================================================
  // LCD SETUP
  // ============================================================

  void LCD_setup()
  {
    lcd.begin(16, 2);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Privasee");

    lcd.setCursor(0, 1);
    lcd.print("Initializing...");
  }

  // ============================================================
  // LCD DISPLAY
  // ============================================================

  void writeToScreen(const char* line1, const char* line2)
  {
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(line1);

    lcd.setCursor(0, 1);
    lcd.print(line2);
  }

  // ============================================================
  // MODE SELECTION BUTTON
  // ============================================================

  void checkModeButton()
  {
    bool currentButtonState = digitalRead(buttonPin);

    // Detect button press
    if (currentButtonState == HIGH && lastButtonState == LOW)
    {
      if (millis() - lastButtonPress > 250)
      {
        lastButtonPress = millis();

        // Cycle through three modes
        button++;

        if (button > 3)
        {
          button = 1;
        }

        Serial.println();
        Serial.println("==========================================");

        // ------------------------------------------------------
        // IR MODE
        // ------------------------------------------------------

        if (button == 1)
        {
          stopWifiMonitor();

          writeToScreen("Privasee", "Mode: IR");

          Serial.println("MODE 1: IR DETECTION");
        }

        // ------------------------------------------------------
        // RF MODE
        // ------------------------------------------------------

        else if (button == 2)
        {
          stopWifiMonitor();

          writeToScreen("Privasee", "Mode: RF");

          Serial.println("MODE 2: RF DETECTION");
        }

        // ------------------------------------------------------
        // WIFI MODE
        // ------------------------------------------------------

        else if (button == 3)
        {
          if (wifiConnected)
          {
            startWifiMonitor();

            writeToScreen("WiFi Monitor", "Traffic Active");

            Serial.println("MODE 3: WIFI MONITOR");
          }
          else
          {
            writeToScreen("WiFi Offline", "Check Connection");

            Serial.println("WiFi is not connected.");
          }
        }

        Serial.println("==========================================");
      }
    }

    lastButtonState = currentButtonState;
  }

  // ============================================================
  // WIFI CONNECTION
  // ============================================================

  void connectWiFi()
  {
    Serial.println();
    Serial.println("==========================================");
    Serial.println("CONNECTING TO WIFI");
    Serial.println("==========================================");

    WiFi.mode(WIFI_STA);

    Serial.print("Connecting to: ");
    Serial.println(ssid);

    writeToScreen("Connecting WiFi", ssid);

    WiFi.begin(ssid, password);

    unsigned long startTime = millis();

    // Wait up to 15 seconds for connection
    while (WiFi.status() != WL_CONNECTED &&
          millis() - startTime < 15000)
    {
      delay(500);

      Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("WiFi connection failed.");

      wifiConnected = false;

      writeToScreen("WiFi Failed", "Check Network");

      delay(1500);

      return;
    }

    wifiConnected = true;

    Serial.println("Connected!");
    Serial.println();

    // --------------------------------------------------------
    // PRINT ESP32 IP
    // --------------------------------------------------------

    Serial.print("ESP32 IP: ");
    Serial.println(WiFi.localIP());

    // --------------------------------------------------------
    // GET ACCESS POINT BSSID
    // --------------------------------------------------------

    uint8_t* bssid = WiFi.BSSID();

    if (bssid != nullptr)
    {
      memcpy(apMac, bssid, 6);
    }

    Serial.print("AP BSSID: ");

    printMac(apMac);

    Serial.println();

    // --------------------------------------------------------
    // GET WIFI CHANNEL
    // --------------------------------------------------------

    monitorChannel = WiFi.channel();

    Serial.print("WiFi Channel: ");
    Serial.println(monitorChannel);

    // --------------------------------------------------------
    // SIGNAL STRENGTH
    // --------------------------------------------------------

    Serial.print("RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");

    Serial.println();

    // Register callback, but do not enable monitoring yet
    esp_wifi_set_promiscuous(false);

    esp_wifi_set_promiscuous_rx_cb(
      &wifiSnifferCallback
    );

    Serial.println("WiFi connection ready.");
  }

  // ============================================================
  // WIFI PROMISCUOUS MODE CONTROL
  // ============================================================

  void startWifiMonitor()
  {
    if (!wifiConnected)
    {
      Serial.println("Cannot start WiFi monitor.");

      return;
    }

    if (wifiMonitoring)
    {
      return;
    }

    Serial.println("Enabling promiscuous mode...");

    // Reset traffic counters
    portENTER_CRITICAL(&trafficMux);

    downloadBytes = 0;
    uploadBytes = 0;

    downloadPackets = 0;
    uploadPackets = 0;

    portEXIT_CRITICAL(&trafficMux);

    lastDownloadBytes = 0;
    lastUploadBytes = 0;

    lastWifiUpdate = millis();

    // Enable WiFi packet callback
    esp_wifi_set_promiscuous_rx_cb(
      &wifiSnifferCallback
    );

    // Keep the channel obtained from WiFi.channel()
    esp_err_t result = esp_wifi_set_promiscuous(true);

    if (result == ESP_OK)
    {
      wifiMonitoring = true;

      Serial.println("Promiscuous mode enabled.");

      Serial.print("Monitoring AP: ");

      printMac(apMac);

      Serial.println();

      Serial.print("Channel: ");
      Serial.println(monitorChannel);

      Serial.println();
      Serial.println("==========================================");
      Serial.println("DOWNLOAD        UPLOAD        TOTAL");
      Serial.println("==========================================");
    }
    else
    {
      Serial.println("Failed to enable promiscuous mode.");

      wifiMonitoring = false;
    }
  }

  // ============================================================
  // STOP WIFI MONITORING
  // ============================================================

  void stopWifiMonitor()
  {
    if (!wifiMonitoring)
    {
      return;
    }

    Serial.println("Disabling promiscuous mode...");

    esp_wifi_set_promiscuous(false);

    wifiMonitoring = false;

    Serial.println("WiFi monitoring stopped.");
  }

  // ============================================================
  // WIFI HELPERS
  // ============================================================

  bool macEquals(const uint8_t* a, const uint8_t* b)
  {
    for (int i = 0; i < 6; i++)
    {
      if (a[i] != b[i])
      {
        return false;
      }
    }

    return true;
  }

  void printMac(const uint8_t* mac)
  {
    for (int i = 0; i < 6; i++)
    {
      if (i > 0)
      {
        Serial.print(":");
      }

      if (mac[i] < 16)
      {
        Serial.print("0");
      }

      Serial.print(mac[i], HEX);
    }
  }

  // ============================================================
  // WIFI PROMISCUOUS CALLBACK
  // ============================================================

  void wifiSnifferCallback(
    void* buf,
    wifi_promiscuous_pkt_type_t type)
  {
    // Only process DATA frames
    if (type != WIFI_PKT_DATA)
    {
      return;
    }

    wifi_promiscuous_pkt_t* packet =
      (wifi_promiscuous_pkt_t*)buf;

    uint8_t* frame = packet->payload;

    // Check minimum MAC header length
    if (packet->rx_ctrl.sig_len < 24)
    {
      return;
    }

    /*
      802.11 MAC header:

      Offset 0-1   = Frame Control
      Offset 2-3   = Duration
      Offset 4-9   = Address 1
      Offset 10-15 = Address 2
      Offset 16-21 = Address 3
      Offset 22-23 = Sequence Control
    */

    uint16_t frameControl =
      frame[0] |
      ((uint16_t)frame[1] << 8);

    // Frame type
    uint8_t frameType =
      (frameControl >> 2) & 0x03;

    // We only want DATA frames
    if (frameType != 2)
    {
      return;
    }

    // To DS / From DS bits
    bool toDS =
      (frameControl & (1 << 8)) != 0;

    bool fromDS =
      (frameControl & (1 << 9)) != 0;

    // Address pointers
    uint8_t* addr1 = &frame[4];
    uint8_t* addr2 = &frame[10];

    /*
      Normal infrastructure WiFi:

      DOWNLOAD:

      AP -> Client

      FromDS = 1
      ToDS   = 0

      Address 2 = AP
      Address 1 = Client


      UPLOAD:

      Client -> AP

      FromDS = 0
      ToDS   = 1

      Address 1 = AP
      Address 2 = Client
    */

    uint16_t packetLength =
      packet->rx_ctrl.sig_len;

    // --------------------------------------------------------
    // DOWNLOAD
    // --------------------------------------------------------

    if (fromDS && !toDS)
    {
      // AP must be the transmitter
      if (macEquals(addr2, apMac))
      {
        portENTER_CRITICAL(&trafficMux);

        downloadBytes += packetLength;
        downloadPackets++;

        portEXIT_CRITICAL(&trafficMux);
      }
    }

    // --------------------------------------------------------
    // UPLOAD
    // --------------------------------------------------------

    else if (toDS && !fromDS)
    {
      // AP must be the receiver
      if (macEquals(addr1, apMac))
      {
        portENTER_CRITICAL(&trafficMux);

        uploadBytes += packetLength;
        uploadPackets++;

        portEXIT_CRITICAL(&trafficMux);
      }
    }

    /*
      If both ToDS and FromDS are set, this is generally
      a WDS/bridge frame. We ignore those here because
      we're interested in normal client <-> AP traffic.
    */
  }

  // ============================================================
  // WIFI TRAFFIC CALCULATION
  // ============================================================

  void updateWifiTraffic()
  {
    if (!wifiMonitoring)
    {
      return;
    }

    // Update once per second
    if (millis() - lastWifiUpdate < 1000)
    {
      return;
    }

    // --------------------------------------------------------
    // CALCULATE ELAPSED TIME
    // --------------------------------------------------------

    unsigned long currentTime = millis();

    float elapsedSeconds =
      (currentTime - lastWifiUpdate) / 1000.0;

    lastWifiUpdate = currentTime;

    // --------------------------------------------------------
    // COPY VOLATILE COUNTERS
    // --------------------------------------------------------

    uint64_t currentDownload;
    uint64_t currentUpload;

    uint32_t currentDownloadPackets;
    uint32_t currentUploadPackets;

    portENTER_CRITICAL(&trafficMux);

    currentDownload = downloadBytes;
    currentUpload = uploadBytes;

    currentDownloadPackets = downloadPackets;
    currentUploadPackets = uploadPackets;

    portEXIT_CRITICAL(&trafficMux);

    // --------------------------------------------------------
    // CALCULATE BYTES DURING THIS INTERVAL
    // --------------------------------------------------------

    uint64_t downloadDelta =
      currentDownload - lastDownloadBytes;

    uint64_t uploadDelta =
      currentUpload - lastUploadBytes;

    lastDownloadBytes = currentDownload;
    lastUploadBytes = currentUpload;

    // --------------------------------------------------------
    // CONVERT TO MBPS
    // --------------------------------------------------------

    downloadMbps =
      ((float)downloadDelta * 8.0) /
      elapsedSeconds /
      1000000.0;

    uploadMbps =
      ((float)uploadDelta * 8.0) /
      elapsedSeconds /
      1000000.0;

    totalMbps =
      downloadMbps + uploadMbps;

    // --------------------------------------------------------
    // PRINT RESULTS
    // --------------------------------------------------------

    Serial.print("Download: ");
    Serial.print(downloadMbps, 2);
    Serial.print(" Mbps");

    Serial.print("    Upload: ");
    Serial.print(uploadMbps, 2);
    Serial.print(" Mbps");

    Serial.print("    Total: ");
    Serial.print(totalMbps, 2);
    Serial.println(" Mbps");

    // --------------------------------------------------------
    // PACKET COUNTERS
    // --------------------------------------------------------

    Serial.print("Packets - Down: ");
    Serial.print(currentDownloadPackets);

    Serial.print("  Up: ");
    Serial.println(currentUploadPackets);

    // --------------------------------------------------------
    // RSSI
    // --------------------------------------------------------

    Serial.print("RSSI: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");

    Serial.println("------------------------------------------");
  }

  // ============================================================
  // SD CARD / LOG FILE SETUP
  // ============================================================

  void createLogFiles()
  {
    // Find an unused IR log file
    Serial.println("Finding new IR log file...");

    uint8_t i = 1;
    bool foundIRLog = false;

    for (; i <= 99; i++)
    {
      snprintf(logFile, sizeof(logFile), "/log_%02d.txt", i);

      if (!SD.exists(logFile))
      {
        foundIRLog = true;
        break;
      }
    }

    if (!foundIRLog)
    {
      Serial.println("IR log files are full.");

      sdReady = false;

      return;
    }

    // Find an unused event log file
    bool foundEventLog = false;

    for (uint8_t j = 1; j <= 99; j++)
    {
      snprintf(packetLog, sizeof(packetLog), "/events_%02d.txt", j);

      if (!SD.exists(packetLog))
      {
        foundEventLog = true;
        break;
      }
    }

    if (!foundEventLog)
    {
      Serial.println("Event log files are full.");

      sdReady = false;

      return;
    }

    // Create IR log and write header
    File file = SD.open(logFile, FILE_WRITE);

    if (file)
    {
      file.println("time,value");

      file.close();

      Serial.print("IR log created: ");
      Serial.println(logFile);
    }
    else
    {
      Serial.println("Failed to create IR log.");

      sdReady = false;

      return;
    }

    // Create event log
    File eventFile = SD.open(packetLog, FILE_WRITE);

    if (eventFile)
    {
      eventFile.println("time,event");

      eventFile.close();

      Serial.print("Event log created: ");
      Serial.println(packetLog);
    }
    else
    {
      Serial.println("Failed to create event log.");

      sdReady = false;
    }
  }

  // ============================================================
  // IR CALIBRATION
  // ============================================================

  void calibrateIR()
  {
    long sum = 0;

    int minVal = 4095;
    int maxVal = 0;

    Serial.println("Starting IR calibration...");

    for (int i = 0; i < 500; i++)
    {
      int val = analogRead(IRAnalogPin);

      sum += val;

      if (val < minVal)
      {
        minVal = val;
      }

      if (val > maxVal)
      {
        maxVal = val;
      }

      delay(2);
    }

    baseline = sum / 500;

    noise = maxVal - minVal;

    Serial.println("Calibration complete:");

    Serial.print("Baseline: ");
    Serial.println(baseline);

    Serial.print("Noise: ");
    Serial.println(noise);

    calibrated = true;
  }

  // ============================================================
  // IR DETECTION
  // ============================================================

  bool IR()
  {
    if (!calibrated)
    {
      analogWrite(buzz_pin, 0);

      return false;
    }

    int maxVal = 0;
    int minVal = 4095;

    for (int i = 0; i < readEntries; i++)
    {
      int val = analogRead(IRAnalogPin);

      if (val > maxVal)
      {
        maxVal = val;
      }

      if (val < minVal)
      {
        minVal = val;
      }

      delayMicroseconds(sampleDelayUS);
    }

    int peak = maxVal - baseline;
    int dip = baseline - minVal;

    int threshold = noise * 5 + 100;

    // Cooldown between detections
    if (millis() - lastTrigger < triggerCooldown)
    {
      analogWrite(buzz_pin, 0);

      return false;
    }

    if (peak > threshold || dip > threshold)
    {
      Serial.println("DETECTED IR");

      Serial.print("Baseline: ");
      Serial.print(baseline);

      Serial.print(" | Noise: ");
      Serial.print(noise);

      Serial.print(" | Peak: ");
      Serial.print(peak);

      Serial.print(" | Dip: ");
      Serial.print(dip);

      Serial.print(" | Threshold: ");
      Serial.println(threshold);

      // Calculate buzzer output
      int buzzVal = 0;

      if (maxVal > 0)
      {
        buzzVal = (int)(((double)baseline / maxVal) * 256 + 10);
      }

      if (dip > peak && baseline > 0)
      {
        buzzVal = (int)(((double)minVal / baseline) * 256 + 10);
      }

      buzzVal = constrain(buzzVal, 0, 255);

      analogWrite(buzz_pin, buzzVal);

      Serial.print("Buzz: ");
      Serial.println(buzzVal);

      lastTrigger = millis();

      // Log detection event
      char eventText[128];

      snprintf(
        eventText,
        sizeof(eventText),
        "DETECTED IR max:%d min:%d base:%d peak:%d dip:%d",
        maxVal,
        minVal,
        baseline,
        peak,
        dip);

      logEvent(eventText);

      writeToScreen("IR DETECTED!", "Check Area");

      delay(25);

      analogWrite(buzz_pin, 0);

      return true;
    }

    analogWrite(buzz_pin, 0);

    return false;
  }

  // ============================================================
  // RF DETECTION PLACEHOLDER
  // ============================================================

  void RF()
  {
    // Placeholder only.
    // Add your RF detection algorithm here.

    static unsigned long lastRFRead = 0;

    if (millis() - lastRFRead >= 250)
    {
      int rfValue = analogRead(RFAnalogPin);

      Serial.print("RF sensor reading: ");
      Serial.println(rfValue);

      lastRFRead = millis();
    }
  }

  // ============================================================
  // LOGGING SENSOR VALUES
  // ============================================================

  void logData(unsigned long time, int value)
  {
    Serial.print(time);
    Serial.print(",");
    Serial.println(value);

    if (!sdReady)
    {
      return;
    }

    File file = SD.open(logFile, FILE_APPEND);

    if (file)
    {
      file.print(time);
      file.print(",");
      file.println(value);

      file.close();
    }
    else
    {
      Serial.println("Failed to open IR log.");
    }
  }

  // ============================================================
  // LOGGING EVENTS
  // ============================================================

  void logEvent(const char* event)
  {
    if (!sdReady)
  //const int sck = 22;
  //const int miso = 21;
  //const int mosi = 20;
  //const int cs = 19;

    {
      Serial.println("SD unavailable; event not saved.");

      return;
    }

    File file = SD.open(packetLog, FILE_APPEND);

    if (file)
    {
      file.print(millis());
      file.print(",");
      file.println(event);

      file.close();

      Serial.println("Event logged to SD card.");
    }
    else
    {
      Serial.println("Failed to open event log.");
    }
  }

  // ============================================================
  // AUDIO
  // ============================================================

  // Todo find more unique audios
  void powerOn()
  {
    analogWrite(buzz_pin, 255);
    delay(350);

    analogWrite(buzz_pin, 0);
    delay(100);

    analogWrite(buzz_pin, 40);
    delay(350);

    analogWrite(buzz_pin, 0);
    delay(100);

    analogWrite(buzz_pin, 100);
    delay(350);

    analogWrite(buzz_pin, 0);
  }

  // Audio to indicate calibration is complete
  void postCalibrate()
  {
    analogWrite(buzz_pin, 255);
    delay(350);

    analogWrite(buzz_pin, 0);
    delay(100);

    analogWrite(buzz_pin, 40);
    delay(350);

    analogWrite(buzz_pin, 0);
    delay(100);

    analogWrite(buzz_pin, 100);
    delay(350);

    analogWrite(buzz_pin, 0);
  }
