#include "NowDebug.h"

const int UR_DEBUG_LEVEL = -1;

void printDebug(const String &info, int level)
{
    if (level > UR_DEBUG_LEVEL) return;
    Serial.println(info);
}
