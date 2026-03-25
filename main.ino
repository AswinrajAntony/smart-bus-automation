/**
 * ============================================================
 *  Smart Bus Automation System — Firmware
 *  RFID-Based Automatic Fare Collection & Passenger Tracking
 * ============================================================
 *  Author      : Aswin Raj A
 *  Institution : KGiSL Institute of Technology, Coimbatore
 *  Published   : IEEE ICEES 2025
 *  Platform    : ESP32
 *  Protocols   : SPI (RFID), I2C (LCD), HTTP (Server Sync)
 * ============================================================
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ================= WIFI CREDENTIALS =================
// Replace with your WiFi credentials
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ================= SERVER CONFIG =================
// Replace with your backend server URL
String serverName = "http://your-server.com/bus/api.php";

// ================= RFID PIN CONFIG =================
#define SS_PIN  5   // GPIO 5  → RC522 SS (SDA)
#define RST_PIN 4   // GPIO 4  → RC522 RST
MFRC522 mfrc522(SS_PIN, RST_PIN);

// ================= LCD CONFIG (I2C) =================
// Default I2C address: 0x27 | 16 columns x 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ================= BUZZER PIN =================
#define BUZZER 16   // GPIO 16 → Active Buzzer

// ================= RFID CARD SETTINGS =================
// Set your RFID card UID (read via Serial Monitor first)
String validUID = "YOUR_CARD_UID";   // e.g. "D2039004"
String userID   = "1001";            // Linked user ID

// ================= STATE VARIABLES =================
String currentUID    = "";
bool   travelStarted = false;

unsigned long lastScanTime = 0;
const unsigned long scanDelay = 3000;   // 3-second debounce


// ============================================================
//  BUZZER HELPER
//  times    : number of beeps
//  duration : duration of each beep in ms
// ============================================================
void beep(int times, int duration) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(duration);
    digitalWrite(BUZZER, LOW);
    delay(200);
  }
}


// ============================================================
//  SETUP
// ============================================================
void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi");

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1000);

  // Initialize RFID
  SPI.begin();
  mfrc522.PCD_Init();
  Serial.println("RFID Reader Ready.");

  lcd.clear();
  lcd.print("Scan RFID Card");
}


// ============================================================
//  MAIN LOOP
// ============================================================
void loop() {

  // Enforce scan debounce
  if (millis() - lastScanTime < scanDelay) return;

  // Wait for card presence
  if (!mfrc522.PICC_IsNewCardPresent()) return;
  if (!mfrc522.PICC_ReadCardSerial())   return;

  lastScanTime = millis();

  // Read and format UID
  String cardUID = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) cardUID += "0";
    cardUID += String(mfrc522.uid.uidByte[i], HEX);
  }
  cardUID.toUpperCase();
  Serial.println("Scanned UID: " + cardUID);

  lcd.clear();

  // ── INVALID CARD ──────────────────────────────────────────
  if (cardUID != validUID) {
    Serial.println("Invalid card.");
    lcd.print("Invalid Card!");
    beep(1, 600);     // Long single beep
    delay(2000);
    lcd.clear();
    lcd.print("Scan RFID Card");
    return;
  }

  // ── CHECK-IN ──────────────────────────────────────────────
  if (!travelStarted) {
    currentUID    = cardUID;
    travelStarted = true;

    Serial.println("CHECK-IN: Travel started for User " + userID);
    lcd.setCursor(0, 0);
    lcd.print("Travel Started");
    lcd.setCursor(0, 1);
    lcd.print("User: " + userID);

    beep(1, 150);     // Short single beep
    sendToServer(userID, "checkin");
  }

  // ── CHECK-OUT ─────────────────────────────────────────────
  else {
    if (cardUID == currentUID) {
      travelStarted = false;

      Serial.println("CHECK-OUT: Travel finished for User " + userID);
      lcd.setCursor(0, 0);
      lcd.print("Travel Finished");
      lcd.setCursor(0, 1);
      lcd.print("Deducting...");

      beep(2, 150);   // Double beep
      sendToServer(userID, "checkout");

    } else {
      // Different card scanned during active trip
      Serial.println("Wrong card scanned during active trip.");
      lcd.print("Wrong Card!");
      beep(1, 600);
      delay(2000);
    }
  }

  mfrc522.PICC_HaltA();
}


// ============================================================
//  SERVER COMMUNICATION
//  Sends HTTP GET request to backend API
//  uid  : user ID
//  type : "checkin" or "checkout"
// ============================================================
void sendToServer(String uid, String type) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected. Cannot reach server.");
    lcd.clear();
    lcd.print("WiFi Error");
    return;
  }

  HTTPClient http;
  String fullURL = serverName + "?uid=" + uid + "&type=" + type;

  Serial.println("HTTP Request: " + fullURL);

  http.begin(fullURL);
  int httpResponseCode = http.GET();

  lcd.clear();

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Server Response [" + String(httpResponseCode) + "]: " + response);
    lcd.print(response);
  } else {
    Serial.println("Server Error: " + String(httpResponseCode));
    lcd.print("Server Error");
  }

  http.end();
  delay(3000);

  lcd.clear();
  lcd.print("Scan RFID Card");
}
