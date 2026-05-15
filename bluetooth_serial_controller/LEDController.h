#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <ChainableLED.h>

#define NUM_LEDS 1

class LEDController {
public:
  LEDController();

  void begin(byte clkPin, byte dataPin);

  void setRGB(byte r, byte g, byte b);
  byte getRed() const;
  byte getGreen() const;
  byte getBlue() const;

  void setOn(bool on);
  bool isOn() const;

  void setFlashMode(bool enable);
  bool isFlashing() const;

  void setHueMode(bool enable);
  bool isHueCycling() const;

  void setSpeed(unsigned long speed);
  unsigned long getSpeed() const;

  void setSaturation(float sat);
  float getSaturation() const;

  void setBrightness(float bright);
  float getBrightness() const;

  void setRandomColor();
  void update();

  void printStatus();

private:
  ChainableLED* m_led;
  byte m_red;
  byte m_green;
  byte m_blue;
  bool m_on;
  bool m_flashMode;
  bool m_hueMode;
  unsigned long m_speed;
  float m_saturation;
  float m_brightness;
  unsigned long m_lastUpdate;
  float m_hue;
};

#endif