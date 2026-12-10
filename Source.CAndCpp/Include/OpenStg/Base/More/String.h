#if !defined(OgBaseMacroHeaderTagBaseMoreString)
#define OgBaseMacroHeaderTagBaseMoreString 1
#if !defined(OgBaseMacroHeaderTagString)
#include <OpenStg/Base/String.h>
#endif
OgMacroCBlockBegin

/* NOLINTBEGIN(cppcoreguidelines-*) */

struct OgBsMrNullTerminatedStringUnsafeGetLength
{
    OgUnsignedIntegerSize (*const fn)(OgConstantString OgMacroTagRestrict) OgMacroTagNoException;
    const OgConstantString szName;
};

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
void OgBsMoreMemoryNullTerminatedStringGetLength(
    const struct OgBsMrNullTerminatedStringUnsafeGetLength **const pcrgstOutput,
    OgUnsignedIntegerSize *const puOutputLength
) OgMacroTagNoException;
/* NOLINTEND(cppcoreguidelines-*) */

OgMacroCBlockEnd
#endif
