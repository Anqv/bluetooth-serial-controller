#include "LEDController.h"
#include <Arduino.h>

LEDController::LEDController()
  : m_led(nullptr), m_red(0), m_green(0), m_blue(0),
    m_on(true), m_flashMode(false), m_hueMode(false),
    m_speed(500), m_saturation(1.0), m_brightness(0.5),
    m_lastUpdate(0), m_hue(0.0) {
}

void LEDController::begin(byte clkPin, byte dataPin) {
  m_led = new ChainableLED(clkPin, dataPin, NUM_LEDS);
  setRGB(0, 255, 0);
}

void LEDController::setRGB(byte r, byte g, byte b) {
  m_red = constrain(r, 0, 255);
  m_green = constrain(g, 0, 255);
  m_blue = constrain(b, 0, 255);
  if (m_on && !m_flashMode) {
    m_led->setColorRGB(0, m_red, m_green, m_blue);
  }
}

byte LEDController::getRed() const { return m_red; }
byte LEDController::getGreen() const { return m_green; }
byte LEDController::getBlue() const { return m_blue; }

void LEDController::setOn(bool on) {
  m_on = on;
  if (m_on && !m_flashMode) {
    m_led->setColorRGB(0, m_red, m_green, m_blue);
  } else {
    m_led->setColorRGB(0, 0, 0, 0);
  }
}

bool LEDController::isOn() const { return m_on; }

void LEDController::setFlashMode(bool enable) {
  m_flashMode = enable;
  m_lastUpdate = millis();
  if (!m_on) {
    m_led->setColorRGB(0, 0, 0, 0);
  }
}

bool LEDController::isFlashing() const { return m_flashMode; }

void LEDController::setHueMode(bool enable) {
  m_hueMode = enable;
  if (enable && m_on && !m_flashMode) {
    m_hue = 0.0;
  }
}

bool LEDController::isHueCycling() const { return m_hueMode; }

void LEDController::setSpeed(unsigned long speed) {
  m_speed = constrain(speed, 0, 10000);
}

unsigned long LEDController::getSpeed() const { return m_speed; }

void LEDController::setSaturation(float sat) {
  m_saturation = constrain(sat, 0.0, 1.0);
}

float LEDController::getSaturation() const { return m_saturation; }

void LEDController::setBrightness(float bright) {
  m_brightness = constrain(bright, 0.0, 1.0);
}

float LEDController::getBrightness() const { return m_brightness; }

void LEDController::setRandomColor() {
  setRGB(random(256), random(256), random(256));
}

void HSVtoRGB(float h, float s, float v, byte* r, byte* g, byte* b) {
  int i = int(h * 6);
  float f = h * 6 - i;
  float p = v * (1 - s);
  float q = v * (1 - f * s);
  float t = v * (1 - (1 - f) * s);

  switch (i % 6) {
    case 0: *r = v * 255; *g = t * 255; *b = p * 255; break;
    case 1: *r = q * 255; *g = v * 255; *b = p * 255; break;
    case 2: *r = p * 255; *g = v * 255; *b = t * 255; break;
    case 3: *r = p * 255; *g = q * 255; *b = v * 255; break;
    case 4: *r = t * 255; *g = p * 255; *b = v * 255; break;
    case 5: *r = v * 255; *g = p * 255; *b = q * 255; break;
  }
}

void LEDController::update() {
  unsigned long now = millis();

  if (m_flashMode && m_on) {
    if (now - m_lastUpdate >= m_speed / 2) {
      m_lastUpdate = now;
      static bool flashState = false;
      flashState = !flashState;
      if (flashState) {
        m_led->setColorRGB(0, m_red, m_green, m_blue);
      } else {
        m_led->setColorRGB(0, 0, 0, 0);
      }
    }
  }

  if (m_hueMode && m_on && !m_flashMode) {
    if (now - m_lastUpdate >= m_speed) {
      m_lastUpdate = now;
      m_hue += 0.01;
      if (m_hue > 1.0) m_hue = 0.0;
      byte r, g, b;
      HSVtoRGB(m_hue, m_saturation, m_brightness, &r, &g, &b);
      m_led->setColorRGB(0, r, g, b);
    }
  }
}

void LEDController::printStatus() {
  Serial.print("r");
  Serial.print(m_red);
  Serial.print(" g");
  Serial.print(m_green);
  Serial.print(" b");
  Serial.print(m_blue);
  Serial.print(" on=");
  Serial.print(m_on ? "true" : "false");
  Serial.print(" flash=");
  Serial.print(m_flashMode ? "true" : "false");
  Serial.print(" hue=");
  Serial.print(m_hueMode ? "true" : "false");
  Serial.print(" speed=");
  Serial.print(m_speed);
  Serial.print(" sat=");
  Serial.print(m_saturation);
  Serial.print(" bright=");
  Serial.println(m_brightness);
}