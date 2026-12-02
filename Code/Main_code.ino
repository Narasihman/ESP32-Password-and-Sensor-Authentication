// Code for ESP32 based two factor password system
// MAKE SURE TO GIVE CORRECT PIN NUMBER IN DEFINITION & KEYPAD ROW,COLUMN PINS

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// --- COMPONENT SETUP ---
// Initialize the LCD. 0x27 is the most common I2C address. 
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// Our new updated ESP32 pins for sensors and buzzer
const int irPin = 27;
const int touchPin = 32;
const int buzzerPin = 33;

// Setting up the 4x4 Keypad
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// The new safe D13 to D26 pins for the keypad
byte rowPins[ROWS] = {13, 14, 16, 17};                  // NOTE: GIVE CORRECT CONNECTIONS OF KEYPAD MATRIX TO GPIO PIN IN ESP32 FOR ROW
byte colPins[COLS] = {18, 19, 25, 26};                  // NOTE: GIVE CORRECT CONNECTIONS OF KEYPAD MATRIX TO GPIO PIN IN ESP32 FOR COLUMN 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// --- PROJECT RULES ---
String inputPassword = "";
String correctPassword = "1234";
int systemState = 0; // The "brain" starts at step 0

void setup() {
  // Tell the ESP32 what each pin is doing
  pinMode(irPin, INPUT);
  pinMode(touchPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  // Turn off buzzer initially just in case
  digitalWrite(buzzerPin, LOW);

  // Wake up the LCD screen
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); 
  lcd.print("System is ready");
}

void loop() {
  
  // --- PHASE 0: The IR Sensor Watch ---
  // The system ONLY cares about the IR sensor right now.
  if (systemState == 0) {
    int irValue = digitalRead(irPin);
    
    // When the IR sensor sees something, it sends a LOW signal
    if (irValue == LOW) { 
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("User Found");
      beep(200); // Short beep
      
      systemState = 1; // Advance the brain to Phase 1
      delay(1000);     // Pause for 1 second to let the user react
    }
  }

  // --- PHASE 1: The Touch Sensor Watch ---
  // The system ONLY cares about the Touch sensor now.
  else if (systemState == 1) {
    int touchValue = digitalRead(touchPin);
    
    // When touched, it sends a HIGH signal
    if (touchValue == HIGH) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Touch detected");
      
      // The 3-second long beep
      digitalWrite(buzzerPin, HIGH);
      delay(3000); 
      digitalWrite(buzzerPin, LOW);

      // Change the screen to ask for the password
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Enter 4 digit");
      lcd.setCursor(0, 1);
      lcd.print("password: ");
      
      systemState = 2; // Advance the brain to Phase 2
    }
  }

  // --- PHASE 2: The Keypad Watch ---
  // The system ONLY cares about you typing now.
  else if (systemState == 2) {
    char key = keypad.getKey(); 

    if (key) { // If a button was pressed...
      beep(100); // Tiny beep for every button press
      inputPassword += key; // Save the key to memory

      // Show the key on the screen (it will print next to "password: ")
      lcd.print(key);

      // When the 4th button is pressed, check the password
      if (inputPassword.length() == 4) {
        
        if (inputPassword == correctPassword) {
          // Success!
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("1234 is the");
          lcd.setCursor(0, 1);
          lcd.print("correct password");
          
          delay(2000); // Leave it on screen for 2 seconds
          
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Hello Siman");
          
          systemState = 3; // Advance the brain to Phase 3 (End)
          
        } else {
          // Failure!
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Wrong Password");
          delay(2000); // Leave the warning on screen for 2 seconds
          
          // Clear memory and reset the screen to try again
          inputPassword = "";
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Enter 4 digit");
          lcd.setCursor(0, 1);
          lcd.print("password: ");
        }
      }
    }
  }

  // --- PHASE 3: The End State ---
  // The project is finished.
  else if (systemState == 3) {
    digitalWrite(buzzerPin, HIGH); // Continuous beep forever
  }
}

// Our helper tool to make short beeps easy to code
void beep(int duration) {
  digitalWrite(buzzerPin, HIGH);
  delay(duration);
  digitalWrite(buzzerPin, LOW);
}
