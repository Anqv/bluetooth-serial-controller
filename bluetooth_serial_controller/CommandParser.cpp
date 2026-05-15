#include "CommandParser.h"

CommandParser::CommandParser() : m_complete(false) {
}

bool CommandParser::processChar(char c) {
  if (c == '\n' || c == '\r') {
    if (m_buffer.length() > 0) {
      m_complete = true;
      return true;
    }
    return false;
  }

  if (c == ' ') {
    if (m_buffer.length() > 0) {
      m_complete = true;
      return true;
    }
    return false;
  }

  m_buffer += c;
  return false;
}

void CommandParser::execute(LEDController& led) {
  if (!m_complete || m_buffer.length() == 0) {
    m_buffer = "";
    m_complete = false;
    return;
  }

  int value = 0;
  CommandType cmd = parseCommand(m_buffer, value);

  switch (cmd) {
    case CMD_R:
      led.setRGB(value, led.getGreen(), led.getBlue());
      break;
    case CMD_G:
      led.setRGB(led.getRed(), value, led.getBlue());
      break;
    case CMD_B:
      led.setRGB(led.getRed(), led.getGreen(), value);
      break;
    case CMD_RND:
      led.setRandomColor();
      break;
    case CMD_ON:
      led.setOn(true);
      break;
    case CMD_OFF:
      led.setOn(false);
      break;
    case CMD_FLASH:
      led.setFlashMode(true);
      break;
    case CMD_STEADY:
      led.setFlashMode(false);
      break;
    case CMD_HUE:
      led.setHueMode(true);
      break;
    case CMD_HUE_OFF:
      led.setHueMode(false);
      break;
    case CMD_SPEED:
      led.setSpeed(value);
      break;
    case CMD_SAT:
      led.setSaturation(value / 100.0);
      break;
    case CMD_BRIGHT:
      led.setBrightness(value / 100.0);
      break;
    default:
      break;
  }

  led.printStatus();

  m_buffer = "";
  m_complete = false;
}

CommandParser::CommandType CommandParser::parseCommand(const String& cmd, int& value) {
  cmd.trim();

  if (cmd.startsWith("r") && cmd.length() > 1) {
    value = cmd.substring(1).toInt();
    return CMD_R;
  }
  if (cmd.startsWith("g") && cmd.length() > 1) {
    value = cmd.substring(1).toInt();
    return CMD_G;
  }
  if (cmd.startsWith("b") && cmd.length() > 1) {
    value = cmd.substring(1).toInt();
    return CMD_B;
  }
  if (cmd.startsWith("speed ")) {
    value = cmd.substring(6).toInt();
    return CMD_SPEED;
  }
  if (cmd.startsWith("sat ")) {
    float sat = cmd.substring(4).toFloat();
    value = int(sat * 100);
    return CMD_SAT;
  }
  if (cmd.startsWith("bright ")) {
    float bright = cmd.substring(7).toFloat();
    value = int(bright * 100);
    return CMD_BRIGHT;
  }

  if (cmd == "rnd") return CMD_RND;
  if (cmd == "on") return CMD_ON;
  if (cmd == "off") return CMD_OFF;
  if (cmd == "flash") return CMD_FLASH;
  if (cmd == "steady") return CMD_STEADY;
  if (cmd == "hue") return CMD_HUE;
  if (cmd == "hue_off") return CMD_HUE_OFF;

  return CMD_NONE;
}