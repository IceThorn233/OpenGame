#if !defined(OgBaseMacroHeaderTagBaseMoreMemory)
#define OgBaseMacroHeaderTagBaseMoreMemory 1
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
OgMacroCBlockBegin

/* NOLINTBEGIN(cppcoreguidelines-*) */

struct OgBsMrMemoryUnsafeCopy
{
    void (*const fn)(
        OgPVoid OgMacroTagRestrict pvDestination,
        OgPCVoid OgMacroTagRestrict pcvSource,
        OgUnsignedIntegerSize uCount
    );
    const OgConstantString szName;
};

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
void OgBsMoreMemoryUnsafeCopy(
    const struct OgBsMrMemoryUnsafeCopy **const pcrgstOutput,
    OgUnsignedIntegerSize *const puOutputLength
) OgMacroTagNoException;

/* NOLINTEND(cppcoreguidelines-*) */
OgMacroCBlockEnd
#endif
