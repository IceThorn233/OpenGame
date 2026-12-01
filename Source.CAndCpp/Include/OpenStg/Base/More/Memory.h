#if !defined(OgBaseMacroHeaderTagBaseMoreMemory)
#define OgBaseMacroHeaderTagBaseMoreMemory 1
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
OgMacroCBlockBegin

struct OgBsStMemoryUnsafeCopy
{
    void (*const fn)(
        OgPVoid OgMacroTagRestrict pvDestination,
        OgPCVoid OgMacroTagRestrict pcvSource,
        OgUnsignedIntegerSize uCount
    );
    const OgConstantString szName;
};

void OgBsMoreMemoryUnsafeCopy(
    const struct OgBsStMemoryUnsafeCopy **const pcrgstOutput,
    OgUnsignedIntegerSize *const puLengthOutput
);

OgMacroCBlockEnd
#endif
