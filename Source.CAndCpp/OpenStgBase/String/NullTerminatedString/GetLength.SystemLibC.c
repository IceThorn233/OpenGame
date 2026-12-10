#include "NullTerminatedString.h"

 
OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_SystemLibC(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException
{
    return strlen(pcsString);
}
