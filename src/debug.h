#ifndef DEBUG_H
#define DEBUG_H

#include <Arduino.h>

extern const int DEBUG_LEVEL;

void printDebug(const String &info, int level = 0);

#endif // DEBUG_H
