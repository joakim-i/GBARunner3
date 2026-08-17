#pragma once
#include "common.h"

class DebugSettings
{
public:
    /// @brief Specifies whether GBARunner writes a log of what it is doing to
    ///        /_gba/gbarunner3.log. Off by default: every line is synced to the card so the
    ///        log survives a hang, which makes it useful for diagnosing a game that never
    ///        reaches the menu, and too slow to leave on while playing.
    bool16 fileLog = false;
};
