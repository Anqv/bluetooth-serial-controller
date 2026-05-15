#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include "LEDController.h"
#include <Arduino.h>

class CommandParser {
public:
  CommandParser();

  bool processChar(char c);
  void execute(LEDController& led);

private:
  String m_buffer;
  bool m_complete;

  enum CommandType {
    CMD_NONE,
    CMD_R,
    CMD_G,
    CMD_B,
    CMD_RND,
    CMD_ON,
    CMD_OFF,
    CMD_FLASH,
    CMD_STEADY,
    CMD_HUE,
    CMD_HUE_OFF,
    CMD_SPEED,
    CMD_SAT,
    CMD_BRIGHT
  };

  CommandType parseCommand(const String& cmd, int& value);
};

#endif