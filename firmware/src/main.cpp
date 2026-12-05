#include <Arduino.h>

constexpr uint8_t LED_PIN = PB0;

// LED turns off if no valid byte arrives from the PC for this long
constexpr uint32_t kTimeoutMs = 1000;

uint32_t lastRxMs = 0;

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial1.setRx(PA10);
  Serial1.setTx(PA9);
  Serial1.begin(115200);

  lastRxMs = millis();
}

void loop()
{
  while (Serial1.available() > 0)
  {
    char c = static_cast<char>(Serial1.read());

    if (c == '1')
    {
      digitalWrite(LED_PIN, HIGH);
      lastRxMs = millis();
    }
    else if (c == '0')
    {
      digitalWrite(LED_PIN, LOW);
      lastRxMs = millis();
    }
  }

  if (millis() - lastRxMs > kTimeoutMs)
    digitalWrite(LED_PIN, LOW);
}