#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif

#include "Memory.h"
#include <stdlib.h>

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <immintrin.h>
#endif

/* NOLINTBEGIN(cppcoreguidelines-*) */

 
void OgBsMemoryUnsafeCopy_SystemLibC(
    OgPVoid OgMacroTagRestrict const pvDestination,
    OgPCVoid OgMacroTagRestrict const pcvSource,
    OgUnsignedIntegerSize const ucCount
) OgMacroTagNoException
{
    memcpy(pvDestination, pcvSource, ucCount);
}
/* NOLINTEND(cppcoreguidelines-*) */
