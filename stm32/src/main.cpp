#include <Arduino.h>

constexpr uint8_t LED_PIN = PB0;

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial1.setRx(PA10);
  Serial1.setTx(PA9);
  Serial1.begin(115200);
}

void loop()
{
  while (Serial1.available() > 0)
  {
    char c = static_cast<char>(Serial1.read());

    if (c == '1')
      digitalWrite(LED_PIN, HIGH);
    else if (c == '0')
      digitalWrite(LED_PIN, LOW);
  }
}