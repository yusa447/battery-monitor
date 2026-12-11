#pragma once
#include <stdint.h>

void beginLevelLeds();
void updateLevelLeds(uint32_t now);
uint8_t activeLevelLedCount();
