#include "NullTerminatedString.h"

/* 0x0101010101010101*/
#define OgConstantLowBits \
    OgMacroStaticCast(OgUIntPtr, -1) / OgMacroStaticCast(OgUnsignedCharater, -1)
/* 0x8080808080808080*/
#define OgConstantHighBit \
    OgMacroStaticCast(OgUIntPtr, OgConstantLowBits << (sizeof(OgUnsignedCharater) * 8 - 1))

/* REFERENCE "https://git.musl-libc.org/cgit/musl/tree/src/string/strlen.c" */
OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_MuslLibC(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException
{
    /* register 关键字以提升性能(MSVC除外)  */
    OgMacroC(register) const OgUIntPtr *OgMacroGnuAttribute(may_alias) uwWord = OgNullptr;
    OgMacroC(register) OgConstantCharacter *pcPointerToCharacter = pcsString;
    /* 对齐字节 */
    for(; OgMacroUIntPtrCast(pcPointerToCharacter) % (OgMacroAlignOf(OgPVoid) != 0);
        ++pcPointerToCharacter)
    {
        if(*pcPointerToCharacter == '\0')
        {
            return OgMacroStaticCast(OgUIntPtr, pcPointerToCharacter - pcsString);
        }
    }
    /* 快速遍历是否有0 */
    for(uwWord = OgMacroReinterpretCast(const OgUIntPtr *, pcPointerToCharacter);
        !((*uwWord - OgConstantLowBits) & ~(*uwWord) & OgConstantHighBit); ++uwWord)
    {
        /* NOLINTNEXTLINE(clang-analyzer-deadcode.DeadStores) */
        pcPointerToCharacter = OgMacroReinterpretCast(OgConstantCharacter *, uwWord);
    }
    pcPointerToCharacter = OgMacroReinterpretCast(OgConstantCharacter *, uwWord);
    for(; (*pcPointerToCharacter) != '\0'; ++pcPointerToCharacter)
    {
    }
    return OgMacroStaticCast(OgUnsignedIntegerSize, pcPointerToCharacter - pcsString);
}
