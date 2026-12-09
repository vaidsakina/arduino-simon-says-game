# Arduino Simon Says Memory Game

A 5-LED, 5-button Simon Says memory game built with Arduino, featuring startup and game-over audio cues on a buzzer and sequence tracking up to 50 steps.

## Pinout
- **LEDs:** Pins `8, 9, 10, 11, 12` (configured as `OUTPUT`, with current-limiting resistors)
- **Pushbuttons:** Pins `3, 4, 5, 6, 7` (configured as `INPUT_PULLUP`, active-low when pressed to `GND`)
- **Buzzer:** Pin `13` (configured as `OUTPUT`, driven with `tone()` / `noTone()`)

## How It Works
1. Press any button (`pins 3–7`) when idle to start the game.
2. A startup melody plays and the 5 LEDs light up sequentially.
3. Each round adds a random LED index (`0–4`) to a 50-step sequence and plays it back.
4. Repeat the sequence using the buttons; a wrong press triggers the game-over tone, flashes all LEDs three times, and resets the round.
5. Open the **Serial Monitor** at `9600` baud to view round and input logs.

## File Included
- `simon_says.ino` — Main Arduino sketch
