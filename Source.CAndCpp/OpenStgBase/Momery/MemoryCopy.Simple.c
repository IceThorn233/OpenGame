#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif

#include "Memory.h"

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <immintrin.h>
#endif

/* NOLINTBEGIN(cppcoreguidelines-*) */

 
void OgBsMemoryUnsafeCopy_Simple(
    OgPVoid OgMacroTagRestrict const pvDestination,
    OgPCVoid OgMacroTagRestrict const pcvSource,
    OgUnsignedIntegerSize const ucCount
) OgMacroTagNoException
{
    OgUnsignedByte *OgMacroTagRestrict const pbDestination =
        OgMacroStaticCast(OgUnsignedByte *, pvDestination);
    const OgUnsignedByte *OgMacroTagRestrict const pcbSource =
        OgMacroStaticCast(const OgUnsignedByte *, pcvSource);
    for(OgUnsignedIntegerSize uIndex = 0; uIndex < ucCount; ++uIndex)
    {
        pbDestination[uIndex] = pcbSource[uIndex];
    }
}

/* NOLINTEND(cppcoreguidelines-*) */
