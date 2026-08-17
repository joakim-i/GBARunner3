#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/// @brief Processes one ARM instruction and applies JIT patches if needed.
/// @param ptr A pointer to the instruction to process.
/// @return True if JIT processing can continue after this instruction, or false otherwise.
bool jit_processArmInstruction(u32* ptr);

/// @brief Processes a block of ARM instructions starting at ptr.
/// @param ptr The start of the block of ARM instructions to process.
void jit_processArmBlock(u32* ptr);

/// @brief Checks whether the given ARM instruction is one that jit_processArmInstruction
///        recognizes and patches. This is used to validate the manual JIT patch addresses
///        from a game specific settings file against the rom that is actually loaded.
/// @param instruction The instruction to check.
/// @return True if the instruction is recognized by the JIT, or false otherwise.
bool jit_isPatchableArmInstruction(u32 instruction);

#ifdef __cplusplus
}
#endif
