
// --- Pin Definitions ---
// Define the pins for the components to make the code easy to read and modify.
const int GAS_SENSOR_PIN = A0;  // Analog pin connected to the MQ-2 sensor's A0 output
const int RED_LED_PIN = 8;      // Digital pin for the red LED (Alarm indicator)
const int GREEN_LED_PIN = 9;    // Digital pin for the green LED (Safe indicator)
const int BUZZER_PIN = 10;      // Digital pin for the buzzer

// --- Configuration ---
// IMPORTANT: You will likely need to change this threshold value.
// See the "Calibration" section in the project guide.
int sensorThreshold = 400;

void setup() {
  // Initialize Serial Communication at 9600 baud rate for debugging.
  // This allows us to see the sensor values on the computer.
  Serial.begin(9600);

  // Set the pin modes for our output components (LEDs and buzzer).
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Give the sensor a moment to warm up before starting the main loop.
  Serial.println("Gas Detector is warming up...");
  digitalWrite(GREEN_LED_PIN, HIGH); // Turn on green LED to show it's active
  delay(20000); // Wait 20 seconds for the sensor to stabilize.
  Serial.println("Sensor is ready.");
}

void loop() {
  // Read the analog value from the gas sensor.
  // This value will be between 0 (no gas) and 1023 (max gas concentration).
  int sensorValue = analogRead(GAS_SENSOR_PIN);

  // Print the current sensor value to the Serial Monitor.
  // This is very helpful for calibration!
  Serial.print("Sensor Value: ");
  Serial.println(sensorValue);

  // Check if the sensor value has crossed our safety threshold.
  if (sensorValue > sensorThreshold) {
    // --- DANGER: Gas Detected ---
    
    // Turn off the green "safe" LED.
    digitalWrite(GREEN_LED_PIN, LOW);
    
    // Turn on the red "danger" LED.
    digitalWrite(RED_LED_PIN, HIGH);
    
    // Sound the alarm buzzer.
    // tone(pin, frequency)
    tone(BUZZER_PIN, 500); 
    
    // You can add a blinking effect for more urgency
    // delay(500);
    // digitalWrite(RED_LED_PIN, LOW);
    // noTone(BUZZER_PIN);
    // delay(500);

  } else {
    // --- SAFE: No Gas Detected ---
    
    // Turn on the green "safe" LED.
    digitalWrite(GREEN_LED_PIN, HIGH);
    
    // Turn off the red "danger" LED.
    digitalWrite(RED_LED_PIN, LOW);
    
    // Turn off the buzzer.
    noTone(BUZZER_PIN);
  }

  // A small delay to make the Serial Monitor readings easier to follow.
  delay(500); 
}
