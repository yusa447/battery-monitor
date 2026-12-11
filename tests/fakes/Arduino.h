#pragma once
#include <stdint.h>
#include <cstddef>

constexpr int INPUT = 0, OUTPUT = 1, INPUT_PULLUP = 2;
constexpr int LOW = 0, HIGH = 1, ADC_2_5db = 1;
extern uint32_t fakeMilliVolts[64];
extern unsigned fakeReadIndex;
extern int fakeMode[40], fakeOutput[40], fakeInput[40];
extern int fakeReadPins[40], fakeResolution, fakeAttenuation, fakeAdcPin;

inline void pinMode(int pin, int mode) { fakeMode[pin] = mode; }
inline void digitalWrite(int pin, int value) { fakeOutput[pin] = value; }
inline int digitalRead(int pin) { ++fakeReadPins[pin]; return fakeInput[pin]; }
inline void analogReadResolution(int bits) { fakeResolution = bits; }
inline void analogSetPinAttenuation(int pin, int attenuation) { fakeAdcPin=pin; fakeAttenuation=attenuation; }
inline uint32_t analogReadMilliVolts(int pin) { fakeAdcPin=pin; return fakeMilliVolts[fakeReadIndex++ % 64]; }
inline void delayMicroseconds(int) {}
