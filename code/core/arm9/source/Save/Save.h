#pragma once
#include "Fat/ff.h"
#include "SaveTypeInfo.h"
#include "GbaSaveShared.h"

#define SAVE_DATA_FILL              0xFF
#define SAVE_DATA_SIZE              (32 * 1024)
#define ISNITRO_SAVE_BUFFER         ((vu8*)0x02480000)
#define ISNITRO_SAVE_BUFFER_SIZE    (128 * 1024)

extern u8 gSaveData[SAVE_DATA_SIZE];
extern FIL gSaveFile;
extern gba_save_shared_t gGbaSaveShared;

extern u32 emu_vblankIrqSkipSaveCheckInstruction;

bool sav_tryPatchFunction(const u32* signature, u32 saveSwiNumber, void* patchFunction);

/// @brief As sav_tryPatchFunction, but with a signature of a variable number of words so
///        that only the position independent leading part of a function has to match.
/// @param signature The signature to search for.
/// @param signatureWords The number of words in the signature.
/// @param saveSwiNumber The save swi number to redirect the function to.
/// @param patchFunction The replacement function.
/// @return True if the function was found and patched, or false otherwise.
bool sav_tryPatchFunctionWords(const u32* signature, u32 signatureWords,
                               u32 saveSwiNumber, void* patchFunction, bool searchHiCode);

/// @brief Redirects the function at the given rom address to a save swi, without searching
///        for a signature. Used when a settings file names the address directly.
/// @param gbaAddress The rom address of the function to patch.
/// @param saveSwiNumber The save swi number to redirect the function to.
/// @param patchFunction The replacement function.
/// @return True if the address was in the rom and was patched, or false otherwise.
bool sav_patchFunctionAt(u32 gbaAddress, u32 saveSwiNumber, void* patchFunction);
void sav_initializeSave(const SaveTypeInfo* saveTypeInfo, const char* savePath);

#ifdef __cplusplus
extern "C" {
#endif

u8 sav_readSaveByteFromFile(u32 offset);
void sav_writeSaveByteToFile(u32 offset, u8 data);
void sav_flushSaveFile(void);
void sav_writeSaveToFile(void);

#ifdef __cplusplus
}
#endif
