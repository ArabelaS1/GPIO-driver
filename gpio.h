//ovaj header fajl je los
//ali moze proc za pocetak
//ovdje cu definistai konstante i
//protipove funkcija
#include "stm32f10x.h"                  // Device header

//-----------DEFINES---------
#define A0 0x00
#define A1 0x01
#define A2 0x02
#define A3 0x03
#define A4 0x04
#define A5 0x05
#define A6 0x06
#define A7 0x07

#define A8 0x08
#define A9 0x09
#define A10 0x0A
#define A11 0x0B
#define A12 0x0C
#define A13 0x0D
#define A14 0x0E
#define A15 0x0F

#define INPUT 0x00
#define OUTPUT 0x01

#define LOW 0x00
#define HIGH 0x01
//-----------END DEFINES---------
//--------------FN---------------
void pinMode(int pin, int mode);
void digitalWrite(int pin, int value);
bool digitalRead(int pin);
//----------END FN---------------