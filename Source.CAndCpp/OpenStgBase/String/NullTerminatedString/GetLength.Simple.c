#include "NullTerminatedString.h"

OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_Simple(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException
{
    OgMacroC(register) size_t uLength = 0;
    for(; *pcsString; ++pcsString, ++uLength)
    {
    }
    return uLength;
}
