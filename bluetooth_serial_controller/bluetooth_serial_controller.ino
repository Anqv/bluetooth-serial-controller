#include <ChainableLED.h>
#include "LEDController.h"
#include "CommandParser.h"

#define CLK_PIN 13
#define DI_PIN 12

LEDController ledController;
CommandParser commandParser;

void setup() {
  Serial.begin(9600);
  Serial3.begin(38400);

  ledController.begin(CLK_PIN, DI_PIN);

  Serial.println("Bluetooth Serial Controller initialized");
  Serial.println("Waiting for commands on Serial3...");
}

void loop() {
  if (Serial3.available()) {
    char c = Serial3.read();
    if (commandParser.processChar(c)) {
      commandParser.execute(ledController);
    }
  }

  ledController.update();
}