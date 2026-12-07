#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <PubSubClient.h>

// ==================== Wi-Fi ====================

const char* ssid = "Velxio-GUEST";
const char* password = "";

bool wifiConnected = false;

unsigned long lastRetry = 0;
const unsigned long retryInterval = 5000;


// ==================== LCD 1602 I2C ====================

LiquidCrystal_I2C lcd(0x27, 16, 2);


// ==================== Sensors ====================

const int trigPinExit = 5;
const int echoPinExit = 32;

const int trigPinEntry = 21;
const int echoPinEntry = 33;

const int trigPinSlotA = 19;
const int echoPinSlotA = 34;

const int trigPinSlotB = 18;
const int echoPinSlotB = 35;

const float Threshold_dis_forenex = 50;
const float Threshold_dis_forslot = 150;


// ==================== Servo Motors ====================

const int servoPinEntry = 13;
const int servoPinExit = 12;

Servo entryGate;
Servo exitGate;

const int gateOpenAngle = 90;
const int gateClosedAngle = 0;

unsigned long entryGateUntil = 0;
unsigned long exitGateUntil = 0;

const unsigned long gateOpenDuration = 2500;


// ==================== RGB LED ====================

const int redPin = 25;
const int greenPin = 26;
const int bluePin = 27;


// ==================== Piezo Buzzer ====================

const int buzzerPin = 14;


// ==================== System Variables ====================

bool previousEntryDetected = false;
bool previousExitDetected = false;


// ==================== MQTT ====================
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* mqtt_topic = "sleet/smartparking/status";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastMqttRetry = 0;
unsigned long lastPublish = 0;
// Function declarations
void checkWiFi();
void checkMQTT();
float getDistance(int trigPin, int echoPin);

// ==================== Setup ====================
void setup() {

  Serial.begin(115200);


  // LCD Initialization

  Wire.begin(22, 23);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Parking");

  lcd.setCursor(0, 1);
  lcd.print("System Starting");


  // MQTT Initialization
  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setBufferSize(512);
  mqttClient.setSocketTimeout(2);

  // Sensors Initialization

  pinMode(trigPinEntry, OUTPUT);
  pinMode(echoPinEntry, INPUT);

  pinMode(trigPinExit, OUTPUT);
  pinMode(echoPinExit, INPUT);

  pinMode(trigPinSlotA, OUTPUT);
  pinMode(echoPinSlotA, INPUT);

  pinMode(trigPinSlotB, OUTPUT);
  pinMode(echoPinSlotB, INPUT);


  // Entry Servo

  entryGate.setPeriodHertz(50);
  entryGate.attach(servoPinEntry, 500, 2400);
  entryGate.write(gateClosedAngle);


  // Exit Servo

  exitGate.setPeriodHertz(50);
  exitGate.attach(servoPinExit, 500, 2400);
  exitGate.write(gateClosedAngle);


  // RGB LED

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);


  // Buzzer

  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);


  // Initial RGB Color

  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, LOW);
  digitalWrite(bluePin, HIGH);


  // ==================== Wi-Fi Initialization ====================

  WiFi.mode(WIFI_STA);

  WiFi.begin(ssid, password);

  lastRetry = millis();

  Serial.println("Connecting to WiFi...");


  Serial.println("Smart Parking System Initialized");

  delay(2000);

  lcd.clear();

}


// ==================== Loop ====================

void loop() {


  // ==================== Read Sensors ====================

  float distEntry = getDistance(trigPinEntry, echoPinEntry);

  float distExit = getDistance(trigPinExit, echoPinExit);

  float distSlotA = getDistance(trigPinSlotA, echoPinSlotA);

  float distSlotB = getDistance(trigPinSlotB, echoPinSlotB);


  // Print Sensor Readings

  Serial.printf(
    "Entry: %.1f cm | Exit: %.1f cm | Slot A: %.1f cm | Slot B: %.1f cm\n",
    distEntry, distExit, distSlotA, distSlotB
  );

  // ==================== Entry Detection ====================

  bool entryDetected =
    (distEntry > 0 && distEntry < Threshold_dis_forenex);

  if (entryDetected) {

    Serial.println("  -> [Entry]: Entry Detected");

  }


  // ==================== Exit Detection ====================

  bool exitDetected =
    (distExit > 0 && distExit < Threshold_dis_forenex);

  if (exitDetected) {

    Serial.println("  -> [Exit]: Exit Detected");

  }


  // ==================== Slot A ====================

  bool slotAOccupied =
    (distSlotA > 0 && distSlotA < Threshold_dis_forslot);

  if (slotAOccupied) {

    Serial.println("  -> [Slot A]: Occupied");

  }
  else {

    Serial.println("  -> [Slot A]: Available");

  }


  // ==================== Slot B ====================

  bool slotBOccupied =
    (distSlotB > 0 && distSlotB < Threshold_dis_forslot);

  if (slotBOccupied) {

    Serial.println("  -> [Slot B]: Occupied");

  }
  else {

    Serial.println("  -> [Slot B]: Available");

  }


  // ==================== Parking Status ====================

  bool readingsValid =
    (distSlotA > 0 && distSlotB > 0);

  bool parkingFull =
    slotAOccupied && slotBOccupied;

  int availableSlots = 0;

  if (readingsValid) {

    availableSlots =
      2 - (int)slotAOccupied - (int)slotBOccupied;

  }

  Serial.printf("Available Slots: %d / 2\n", availableSlots);


  // ==================== LCD Display ====================

  lcd.setCursor(0, 0);

  if (!readingsValid) {

    lcd.print("Sensor Error    ");

  }
  else {

    lcd.print("A:");

    lcd.print(slotAOccupied ? "FULL" : "FREE");

    lcd.print(" B:");

    lcd.print(slotBOccupied ? "FULL" : "FREE");

    lcd.print("   ");

  }


  lcd.setCursor(0, 1);

  if (readingsValid) {

    lcd.print("Available: ");

    lcd.print(availableSlots);

    lcd.print("/2  ");

  }
  else {

    lcd.print("Available: --   ");

  }


  // ==================== RGB LED Control ====================

  if (!readingsValid) {

    // Blue: Sensor Error

    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, HIGH);

  }
  else if (parkingFull) {

    // Red: Parking Full

    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);

  }
  else {

    // Green: Parking Available

    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

  }


  // ==================== Piezo Buzzer Control ====================

  if (readingsValid && parkingFull) {

    digitalWrite(
      buzzerPin,
      (millis() % 1000 < 200) ? HIGH : LOW
    );

  }
  else {

    digitalWrite(buzzerPin, LOW);

  }


  // ==================== Entry Gate Control ====================

  if (entryDetected && !previousEntryDetected && !parkingFull) {

    entryGateUntil = millis() + gateOpenDuration;

    Serial.println("  -> [Entry Gate]: Opening");

  }


  // ==================== Exit Gate Control ====================

  if (exitDetected && !previousExitDetected) {

    exitGateUntil = millis() + gateOpenDuration;

    Serial.println("  -> [Exit Gate]: Opening");

  }


  // Update Previous States

  previousEntryDetected = entryDetected;
  previousExitDetected = exitDetected;


  // Entry Servo

  bool entryGateOpen = millis() < entryGateUntil;

  if (entryGateOpen) {

    entryGate.write(gateOpenAngle);

  }
  else {

    entryGate.write(gateClosedAngle);

  }


  // Exit Servo

  bool exitGateOpen = millis() < exitGateUntil;

  if (exitGateOpen) {

    exitGate.write(gateOpenAngle);

  }
  else {

    exitGate.write(gateClosedAngle);

  }


  // ==================== Wi-Fi Control ====================

  checkWiFi();

  // ==================== MQTT Publish ====================

  checkMQTT();

  if (WiFi.status() == WL_CONNECTED && mqttClient.connected() &&
      millis() - lastPublish >= 1000) {

    lastPublish = millis();

    char message[300];

    snprintf(message, sizeof(message),
      "{\"entry\":%.1f,\"exit\":%.1f,"
      "\"slotA\":\"%s\",\"slotB\":\"%s\","
      "\"available\":%d,\"status\":\"%s\","
      "\"entryGate\":\"%s\",\"exitGate\":\"%s\"}",

      distEntry,
      distExit,

      distSlotA <= 0 ? "ERROR" :
      (slotAOccupied ? "FULL" : "FREE"),

      distSlotB <= 0 ? "ERROR" :
      (slotBOccupied ? "FULL" : "FREE"),

      readingsValid ? availableSlots : -1,

      !readingsValid ? "SENSOR ERROR" :
      (parkingFull ? "FULL" : "AVAILABLE"),

      entryGateOpen ? "OPEN" : "CLOSED",
      exitGateOpen ? "OPEN" : "CLOSED"
    );

    if (mqttClient.publish(mqtt_topic, message)) {
      Serial.println(message);
    } else {
      Serial.println("MQTT publish failed");
    }
  }



  Serial.println("--------------------------------------------------");

  delay(500);

}


// ==================== Wi-Fi Function ====================

void checkWiFi() {

  if (WiFi.status() == WL_CONNECTED) {

    if (!wifiConnected) {

      wifiConnected = true;

      Serial.println("WiFi Connected Successfully!");

      Serial.print("IP Address: ");

      Serial.println(WiFi.localIP());

    }

  }
  else {

    if (wifiConnected) {

      wifiConnected = false;

      Serial.println("WiFi Disconnected!");

    }


    // Retry connection every 5 seconds

    if (millis() - lastRetry >= retryInterval) {

      lastRetry = millis();

      Serial.println("Reconnecting to WiFi...");

      WiFi.reconnect();

    }

  }

}


// ==================== Distance Measurement Function ====================

float getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);

  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);

  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);


  long duration = pulseIn(echoPin, HIGH, 15000);


  if (duration == 0) {

    return 0.0;

  }


  float distance = duration * 0.0343 / 2.0;

  return distance;

}

void checkMQTT() {

  if (WiFi.status() != WL_CONNECTED) {
    return;
  }

  if (!mqttClient.connected()) {

    if (millis() - lastMqttRetry >= 5000) {

      lastMqttRetry = millis();

      Serial.println("Connecting to MQTT...");

      char clientId[40];

      snprintf(clientId, sizeof(clientId),
               "Parking-%llX",
               (unsigned long long)ESP.getEfuseMac());

      if (mqttClient.connect(clientId)) {

        Serial.println("MQTT Connected!");

      } else {

        Serial.print("MQTT Failed: ");
        Serial.println(mqttClient.state());

      }
    }
  }

  if (mqttClient.connected()) {
    mqttClient.loop();
  }
}