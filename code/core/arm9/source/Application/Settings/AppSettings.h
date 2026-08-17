#pragma once
#include "DisplaySettings.h"
#include "RunSettings.h"
#include "GameSettings.h"
#include "DebugSettings.h"

class AppSettings
{
public:
    /// @brief The version of the settings file format. Absent or 1 means the original
    ///        format, which every shipped config uses and which is read exactly as before.
    ///        Higher values opt in to keys added later.
    u32 configVersion = 1;

    /// @brief Settings related to how the GBA game is displayed.
    DisplaySettings displaySettings;

    /// @brief Settings related to the execution of the GBA game.
    RunSettings runSettings;

    /// @brief Game related settings.
    GameSettings gameSettings;

    /// @brief Diagnostics.
    DebugSettings debugSettings;
};
