#pragma once
#include <string.h>
#include "Fat/ff.h"
#include "IOutputStream.h"

/// @brief Output stream that appends to a file on the storage GBARunner is running from.
///        Every write is synced, so the log survives a hang or a power off, which is what
///        makes it usable for diagnosing games that never reach the menu.
///        The FIL is supplied by the caller so it can be placed in ewram, like the other
///        file handles; it is far too large for the default bss section in vram.
class FileOutputStream : public IOutputStream
{
    FIL* _file = nullptr;

public:
    bool TryOpen(FIL* file, const TCHAR* path)
    {
        memset(file, 0, sizeof(FIL));
        if (f_open(file, path, FA_CREATE_ALWAYS | FA_WRITE) != FR_OK)
            return false;

        _file = file;
        return true;
    }

    void Write(const char* str) override
    {
        if (!_file)
            return;

        UINT bytesWritten;
        f_write(_file, str, strlen(str), &bytesWritten);
        f_sync(_file);
    }

    void Flush() override
    {
        if (_file)
            f_sync(_file);
    }
};
