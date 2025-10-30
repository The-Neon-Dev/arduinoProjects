// --- Libraries ---
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- Pin Definitions ---
const int buttonPins[] = {7, 6, 5, 4}; // Pins for the push buttons
const int ledPins[] = {12, 11, 10, 9}; // Pins for the LEDs
const int buzzerPin = 8;
const int NUM_LEDS = 4; // Total number of LEDs/buttons

// --- LCD Setup ---
// Initialize the LCD with its I2C address (e.g., 0x27), width, and height.
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Game Variables ---
int sequence[100];       // Array to store the generated sequence
int playerSequence[100]; // Array to store the player's input
int level = 1;           // Current game level
int highScore = 0;       // NEW: Variable to store the high score
bool gameInProgress = false; // NEW: Tracks if a game is currently being played

// --- Setup Function ---
// This runs once when the Arduino is powered on or reset.
void setup() {
  // Initialize Serial Monitor for debugging
  Serial.begin(9600);

  // Initialize LED pins as outputs
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(ledPins[i], OUTPUT);
  }

  // Initialize button pins as inputs with pull-up resistors
  for (int i = 0; i < NUM_LEDS; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  // Initialize buzzer pin as an output
  pinMode(buzzerPin, OUTPUT);

  // Seed the random number generator from an unconnected analog pin
  randomSeed(analogRead(0));

  // Initialize the LCD
  lcd.init();
  lcd.backlight();
  
  // Show the initial start screen
  showStartScreen();
}

// --- Main Loop ---
// This function runs repeatedly after setup().
void loop() {
  if (gameInProgress) {
    // --- This is the main game logic loop ---
    runGameRound();
  } else {
    // --- If the game is not in progress, wait for a button press to start ---
    checkForStart();
  }
}

// --- Function to Display the Start Screen ---
void showStartScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Memory Challenge");
  lcd.setCursor(0, 1);
  lcd.print("Press to Start");
}

// --- Function to Check for Game Start ---
void checkForStart() {
  // Check if any of the buttons have been pressed
  for (int i = 0; i < NUM_LEDS; i++) {
    if (digitalRead(buttonPins[i]) == LOW) {
      gameInProgress = true; // Start the game
      delay(200); // Simple debounce
      return; // Exit the function once a press is detected
    }
  }
}

// --- Function to Run a Single Game Round ---
void runGameRound() {
  // Display the current level on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(level);

  // Generate and display the sequence for the current level
  generateSequence();
  playSequence();

  // Get the player's input
  getPlayerInput();

  // Check if the player's sequence is correct
  if (checkSequence()) {
    // Player was correct
    lcd.setCursor(0, 1);
    lcd.print("    Correct!    ");
    correctFeedback();
    level++; // Increase the level
    delay(1000); // Pause before the next round
  } else {
    // Player was incorrect
    gameOver(); // This function will display the score and handle game over
    gameInProgress = false; // The game is now over
    level = 1; // Reset the level for the next game
    delay(1000); // Short pause
    showStartScreen(); // Show the start screen again
  }
}

// --- Function to Generate the Sequence ---
void generateSequence() {
  // Add one new random color to the end of the sequence
  sequence[level - 1] = random(0, NUM_LEDS);
}

// --- Function to Play the LED Sequence ---
void playSequence() {
  lcd.setCursor(0, 1);
  lcd.print("   Watch...     ");
  delay(500);
  
  // NEW: The speed increases as the level gets higher
  // map(value, fromLow, fromHigh, toLow, toHigh)
  int playSpeed = map(level, 1, 15, 400, 150); 
  // Constrain the speed so it doesn't get impossibly fast or too slow
  playSpeed = constrain(playSpeed, 150, 400);

  // Loop through the sequence up to the current level
  for (int i = 0; i < level; i++) {
    int ledIndex = sequence[i];
    digitalWrite(ledPins[ledIndex], HIGH);
    tone(buzzerPin, 440 + ledIndex * 100, playSpeed * 0.8); // Play a unique tone for each LED
    delay(playSpeed);
    digitalWrite(ledPins[ledIndex], LOW);
    delay(playSpeed / 2);
  }
}

// --- Function to Get Player's Input ---
void getPlayerInput() {
  lcd.setCursor(0, 1);
  lcd.print("   Repeat...    ");
  int buttonPressCount = 0;
  while (buttonPressCount < level) {
    // Check each button
    for (int i = 0; i < NUM_LEDS; i++) {
      // If a button is pressed (reads LOW)
      if (digitalRead(buttonPins[i]) == LOW) {
        playerSequence[buttonPressCount] = i; // Record which button was pressed

        // Visual and audio feedback for the button press
        digitalWrite(ledPins[i], HIGH);
        tone(buzzerPin, 440 + i * 100, 150);
        delay(250);
        digitalWrite(ledPins[i], LOW);

        buttonPressCount++; // Move to the next input

        // Wait for the button to be released to avoid multiple reads
        while (digitalRead(buttonPins[i]) == LOW);
        delay(50); // Small debounce delay
      }
    }
  }
}

// --- Function to Check if Player's Sequence is Correct ---
bool checkSequence() {
  for (int i = 0; i < level; i++) {
    if (sequence[i] != playerSequence[i]) {
      return false; // Return false immediately if a mismatch is found
    }
  }
  return true; // Return true if the whole sequence matches
}

// --- Function for Correct Sequence Feedback ---
void correctFeedback() {
  // Quickly flash some LEDs to show success
  for (int i = 0; i < 3; i++) {
    digitalWrite(ledPins[0], HIGH);
    digitalWrite(ledPins[2], HIGH);
    tone(buzzerPin, 1000, 80);
    delay(100);
    digitalWrite(ledPins[0], LOW);
    digitalWrite(ledPins[2], LOW);
    delay(100);
  }
}

// --- Function for Game Over Sequence ---
void gameOver() {
  // NEW: Check if the player set a new high score
  int currentScore = level - 1;
  if (currentScore > highScore) {
    highScore = currentScore;
  }

  // Flash all LEDs and play a descending tone
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], HIGH);
  }

  tone(buzzerPin, 400, 250);
  delay(250);
  tone(buzzerPin, 300, 250);
  delay(250);
  tone(buzzerPin, 200, 500);
  delay(500);

  // Turn off all LEDs
  for (int i = 0; i < 4; i++) {
    digitalWrite(ledPins[i], LOW);
  }

  // Display final score and high score on the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Score: " + String(currentScore));
  lcd.setCursor(0, 1);
  lcd.print("High Score: " + String(highScore));
  delay(4000); // Show the score for 4 seconds
}