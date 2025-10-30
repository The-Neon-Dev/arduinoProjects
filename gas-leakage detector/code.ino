// Gas Leakage Warning System

// --- LIBRARIES ---
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- OLED DISPLAY CONFIGURATION ---
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


const char* ssid = "Christ College of Engineering";
const char* password = "Christ#2023";
const char* ntfy_topic = "gas-leakage-alert"; 

// --- PIN DEFINITIONS ---
const int GAS_SENSOR_PIN = 34;   // Analog Pin for MQ-2 AOUT
const int GREEN_LED_PIN = 26;
const int RED_LED_PIN = 25;
const int BUZZER_PIN = 27;
const int RESET_BUTTON_PIN = 14;

// --- THRESHOLD & STATE VARIABLES ---
// **IMPORTANT**: Calibrate this value! In a clean air environment, note the
// "Gas Level" reading from the display/serial monitor. Set this threshold
// a few hundred points higher. Start around 700 and adjust.
const int GAS_THRESHOLD = 700; 
int gasValue = 0;
bool alarmActive = false;
bool notificationSent = false;

void setup() {
  Serial.begin(115200);

  // Initialize OLED Display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Loop forever if display fails
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("Gas Warning System");
  display.println("Initializing...");
  display.display();
  delay(2000);

  // Set pin modes
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RESET_BUTTON_PIN, INPUT_PULLUP); // Enable internal pull-up for the button

  // Connect to Wi-Fi
  connectToWiFi();
}

void loop() {
  // Read the analog value from the gas sensor
  gasValue = analogRead(GAS_SENSOR_PIN);
  Serial.print("Gas Level: ");
  Serial.println(gasValue);

  // Main logic: check if gas level is above or below the threshold
  if (gasValue > GAS_THRESHOLD) {
    if (!alarmActive) { // If the alarm wasn't already active, trigger it
      alarmActive = true;
      notificationSent = false; 
    }
  } else {
    if (alarmActive) { // If the alarm was active, reset the state
      alarmActive = false;
    }
    setNormalState();
  }

  // If the alarm is active, run the alarm sequence
  if (alarmActive) {
    setAlarmState();
    if (!notificationSent && WiFi.status() == WL_CONNECTED) {
      sendNotification();
      notificationSent = true;
    }
  }
  
  // Check if reset button is pressed while the alarm is active
  if (alarmActive && digitalRead(RESET_BUTTON_PIN) == LOW) {
    Serial.println("Reset button pressed. Silencing buzzer.");
    digitalWrite(BUZZER_PIN, LOW); // Turn off the buzzer
    displayBuzzerSilenced();
    delay(1500); // Wait to prevent multiple triggers
  }

  delay(1000); // Wait for a second before the next reading
}


// --- HELPER FUNCTIONS ---

void setNormalState() {
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  displayNormal();
}

void setAlarmState() {
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH); // The reset button logic will handle silencing it
  displayWarning();
}

void connectToWiFi() {
  Serial.print("Connecting to WiFi...");
  display.clearDisplay();
  display.setCursor(0,10);
  display.print("Connecting WiFi");
  display.display();
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    display.print(".");
    display.display();
  }
  Serial.println(" Connected!");
  display.clearDisplay();
  display.setCursor(0,10);
  display.println("WiFi Connected!");
  display.display();
  delay(1000);
}

void sendNotification() {
  HTTPClient http;
  String url = "http://maker.ifttt.com/trigger/" + String(ifttt_event_name) + "/with/key/" + String(ifttt_api_key);
  
  Serial.print("Sending notification to IFTTT...");
  http.begin(url);
  int httpCode = http.GET();

  if (httpCode > 0) {
    if (httpCode == HTTP_CODE_OK) {
      Serial.println(" Notification sent successfully!");
    }
  } else {
    Serial.printf(" Request failed, error: %s\n", http.errorToString(httpCode).c_str());
  }
  http.end();
}

// --- DISPLAY FUNCTIONS ---

void displayNormal() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 5);
  display.print("Gas Level: ");
  display.print(gasValue);
  display.setCursor(25, 35);
  display.setTextSize(2);
  display.print("SAFE");
  display.display();
}

void displayWarning() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 5);
  display.print("Gas Level: ");
  display.print(gasValue);
  display.setCursor(15, 35);
  display.setTextSize(2);
  display.print("!DANGER!");
  display.display();
}

void displayBuzzerSilenced() {
    display.clearDisplay();
    display.setCursor(15, 10);
    display.setTextSize(2);
    display.println("ALARM");
    display.setCursor(10, 35);
    display.println("SILENCED");
    display.display();
}