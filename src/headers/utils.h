#pragma once

#include <stdint.h>
#include <stdlib.h>
#include <time.h>

int assignID(void) {
  static int id = 0;
  return id++;
}

int getFlag(uint32_t flags, uint32_t flag) { return (flags >> flag) & 1u; }
void setFlag(uint32_t *flags, uint32_t flag) { (*flags) |= 1u << flag; }
void unsetFlag(uint32_t *flags, uint32_t flag) { (*flags) &= ~(1u << flag); }

void initRandomEngine() { srand(time(NULL)); }

int getRandomInt(int min, int max) {
  return min + (min - max) * (float)(rand()) / RAND_MAX;
}

float getRandomFloat(float min, float max) {
  return min + (min - max) * (float)(rand()) / RAND_MAX;
}

float getRandomUnit() { return getRandomFloat(0, 1.0f); }
