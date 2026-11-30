#include <TM1637Display.h>

#define CLK 2
#define DIO 3

#define RED 8
#define YELLOW 9
#define GREEN 10

TM1637Display display(CLK, DIO);

void countdown(int seconds) {

  unsigned long startTime = millis();
  unsigned long duration = seconds * 1000UL;

  while (millis() - startTime < duration) {

    unsigned long elapsed = millis() - startTime;
    unsigned long remaining = duration - elapsed;

    int value = (remaining + 9) / 10;

    display.showNumberDecEx(
      value,
      0b01000000,
      true
    );
  }
}

void setup() {

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

  display.setBrightness(7);
  display.clear();
}

void loop() {

  // RED - 10 seconds
  digitalWrite(RED, HIGH);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);

  countdown(10);

  // GREEN - 10 seconds
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);

  countdown(10);

  // YELLOW - 5 seconds
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  digitalWrite(YELLOW, HIGH);

  countdown(5);
}