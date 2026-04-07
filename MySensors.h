#include <Arduino.h>

// ==========================================
// 1. TMP36 CLASS LOGIC
// ==========================================
class TMP36
{
public:
  TMP36(int pin, float voltage = 5.0)
  {
    _pin = pin;
    _voltage = voltage;
  }

  float getCelsius()
  {
    int reading = analogRead(_pin);
    float voltage = reading * (_voltage / 1024.0);
    return (voltage - 0.5) * 100.0;
  }

private:
  int _pin;
  float _voltage;
};

// ==========================================
// 2. HCSR04 CLASS LOGIC
// ==========================================
class HCSR04
{
public:
  HCSR04(int trigPin, int echoPin)
  {
    _trigPin = trigPin;
    _echoPin = echoPin;
    pinMode(_trigPin, OUTPUT);
    pinMode(_echoPin, INPUT);
  }

  float measureDistanceCm()
  {
    digitalWrite(_trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(_trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(_trigPin, LOW);

    long duration = pulseIn(_echoPin, HIGH);
    // Speed of sound is ~0.034 cm/us. Divide by 2 for the round trip.
    return duration * 0.034 / 2.0;
  }

private:
  int _trigPin;
  int _echoPin;
};

// ==========================================
// 3. YOUR ACTUAL SKETCH
// ==========================================

TMP36 myTemp(A0);     // Sensor on A0
HCSR04 mySonar(7, 6); // Trig on 7, Echo on 6

void setup()
{
  Serial.begin(9600);
}

void loop()
{
  float temp = myTemp.getCelsius();
  float dist = mySonar.measureDistanceCm();

  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print(" C | Distance: ");
  Serial.print(dist);
  Serial.println(" cm");

  delay(500);
}