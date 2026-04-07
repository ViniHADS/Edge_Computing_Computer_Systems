#ifndef HCSR04_H
#define HCSR04_H

class HCSR04
{
public:
    HCSR04(int trigPin, int echoPin);
    long measureDistanceCm();

private:
    int _trigPin;
    int _echoPin;
};
#endif