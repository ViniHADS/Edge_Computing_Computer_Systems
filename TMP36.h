#ifndef TMP36_h
#define TMP36_h

class TMP36
{
public:
    TMP36(int pin, float voltage = 5.0); // Constructor
    float getCelsius();
    float getFahrenheit();

private:
    int _pin;
    float _voltage;
};
#endif