const int leds[] = {8, 9, 10, 11, 12}; // leds pins
const int buttons[] = {3, 4, 5, 6, 7}; // buttons pins
const int buzzer_pin = 13; // buzzer pin 

int playerIndex = 0;
int memory[50] = {};
int memoryCount = 0;
int user_input = 0;
int ardiuno_input;

int Read_b_pins;
bool gameStarted = false;


// Game start sound
void gameStartSound() {
  tone(buzzer_pin, 523);
  delay(150);

  tone(buzzer_pin, 659);
  delay(150);

  tone(buzzer_pin, 784);
  delay(150);

  tone(buzzer_pin, 1047);
  delay(300);

  noTone(buzzer_pin);
}


// Game over sound
void gameOverSound() {
  tone(buzzer_pin, 600);
  delay(300);

  tone(buzzer_pin, 450);
  delay(300);

  tone(buzzer_pin, 300);
  delay(500);

  noTone(buzzer_pin);
}


void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(leds[i], OUTPUT);
    pinMode(buttons[i], INPUT_PULLUP);
  }

  pinMode(buzzer_pin, OUTPUT);

  Serial.begin(9600);
}


void loop() {

  // Wait for the player to start the game
  for (int i = 0; i < 5; i++) {
    Read_b_pins = digitalRead(buttons[i]);

    if (Read_b_pins == LOW && !gameStarted) {

      gameStarted = true;

      Serial.println("Game starts");

      // Startup animation with sound
      gameStartSound();

      for (int j = 0; j < 5; j++) {
        digitalWrite(leds[j], HIGH);
        delay(1000);
      }

      for (int k = 0; k < 5; k++) {
        digitalWrite(leds[k], LOW);
      }

      // Start the game rounds
      while (true) {

        // Arduino adds one new move to the sequence
        if (memoryCount >= 50) {
          Serial.println("Memory full! Game over.");

          gameOverSound();

          gameStarted = false;
          return;
        }

        ardiuno_input = random(0, 5);
        memory[memoryCount] = ardiuno_input;
        memoryCount++;

        Serial.println("Arduino sequence:");

        for (int j = 0; j < memoryCount; j++) {
          digitalWrite(leds[memory[j]], HIGH);
          delay(600);
          digitalWrite(leds[memory[j]], LOW);
          delay(300);
        }

        // Player repeats the complete sequence
        playerIndex = 0;

        while (playerIndex < memoryCount) {
          bool buttonPressed = false;

          for (int b = 0; b < 5; b++) {
            if (digitalRead(buttons[b]) == LOW) {

              user_input = b;
              buttonPressed = true;

              Serial.print("Player pressed index: ");
              Serial.println(user_input);

              digitalWrite(leds[user_input], HIGH);
              delay(250);
              digitalWrite(leds[user_input], LOW);

              // Wait for the player to release the button
              while (digitalRead(buttons[b]) == LOW) {
                delay(10);
              }

              if (memory[playerIndex] == user_input) {
                playerIndex++;
              }

              else {
                Serial.println("Wrong button! Game over.");

                // Game over sound
                gameOverSound();

                for (int x = 0; x < 3; x++) {
                  for (int y = 0; y < 5; y++) {
                    digitalWrite(leds[y], HIGH);
                  }
                  delay(250);

                  for (int y = 0; y < 5; y++) {
                    digitalWrite(leds[y], LOW);
                  }
                  delay(250);
                }

                gameStarted = false;
                memoryCount = 0;
                return;
              }

              break;
            }
          }

          if (!buttonPressed) {
            delay(10);
          }
        }

        Serial.println("Correct! Next round.");
        delay(700);
      }
    }
  }
}
