#pragma once
#include "Enums/GbaSaveType.h"

class GameSettings
{
public:
    /// @brief Specifies the save type to use.
    GbaSaveType saveType = GbaSaveType::Auto;

    /// @brief Rom addresses of the game's flash routines, or 0 when the settings file does
    ///        not provide them. GBARunner normally locates these by searching for byte
    ///        signatures of the routines as compiled by agbcc, which never match roms built
    ///        with a modern toolchain. Settings files of configVersion 2 and up can name the
    ///        addresses directly, so such a rom can be supported without a new build.
    ///        All four must be given for them to be used.
    u32 flashIdentifyAddress = 0;
    u32 flashReadAddress = 0;
    u32 flashVerifySectorAddress = 0;
    u32 flashVerifyAddress = 0;

    /// @brief Gets whether the settings file named every flash routine address.
    bool HasFlashFunctionAddresses() const
    {
        return flashIdentifyAddress && flashReadAddress &&
               flashVerifySectorAddress && flashVerifyAddress;
    }
};
