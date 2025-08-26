#pragma once

#include "ui_action.h"

struct UIEvent
{
    UIAction action;
    const char *route; // e.g., "home", "settings" (nullable for non-nav)
};
