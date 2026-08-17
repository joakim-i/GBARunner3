#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/// @brief Searched for the given 32 bit aligned 16 byte pattern in the given data with
///        length dataLength. The 4 words of the pattern are assumed to be unique.
/// @param data A 32 bit aligned pointer to the data to search in.
/// @param dataLength The length of the data to search in in bytes.
/// @param pattern The 16 byte pattern to search for.
/// @return When successful returns a pointer to the found pattern in data, or nullptr otherwise.
extern const u32* mem_fastSearch16(const u32* data, u32 dataLength, const u32* pattern);

/// @brief Searches for a 32 bit aligned pattern of patternWords words.
///        Unlike mem_fastSearch16 the length is variable, which allows matching only the
///        leading, position independent part of a function. The trailing words of a
///        function often hold a bl displacement or a pc relative literal offset, and those
///        move between builds even when the function itself is unchanged, so a fixed 16
///        byte pattern can fail to recognise the very same routine.
/// @param data A 32 bit aligned pointer to the data to search in.
/// @param dataLength The length of the data to search in in bytes.
/// @param pattern The pattern to search for.
/// @param patternWords The number of words in the pattern.
/// @return When successful returns a pointer to the found pattern in data, or nullptr otherwise.
static inline const u32* mem_searchWords(const u32* data, u32 dataLength,
                                         const u32* pattern, u32 patternWords)
{
    if (patternWords == 0 || dataLength < patternWords * 4)
        return 0;

    u32 lastIndex = (dataLength / 4) - patternWords;
    for (u32 i = 0; i <= lastIndex; i++)
    {
        if (data[i] != pattern[0])
            continue;

        u32 j = 1;
        while (j < patternWords && data[i + j] == pattern[j])
            j++;

        if (j == patternWords)
            return &data[i];
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
