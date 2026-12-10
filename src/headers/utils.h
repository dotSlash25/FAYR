#pragma once

#include <stdint.h>

int assignID(void) {
  static int id = 0;
  return id++;
}

int getFlag(uint32_t flags, uint32_t flag) { return (flags >> flag) & 1u; }
void setFlag(uint32_t *flags, uint32_t flag) { (*flags) |= 1u << flag; }
void unsetFlag(uint32_t *flags, uint32_t flag) { (*flags) &= ~(1u << flag); }
