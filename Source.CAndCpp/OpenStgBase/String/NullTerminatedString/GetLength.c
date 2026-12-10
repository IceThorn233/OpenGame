/*
 * From musl libc.
 * musl/src/strlen.c
 *
 * \copyright Rich Felker
 * \copyright IceThorn
 * \date Beijing 2026-11-06 18:30:22
 *
 * NOTE: 位数特定的
 */
#include "NullTerminatedString.h"
/* NOLINTBEGIN(cppcoreguidelines-*) */

#define ogPvMacroGenerateOgBsMrNullTerminatedStringUnsafeGetLength(f) \
    { \
        .fn = (&f), \
        .szName = (#f), \
    }

static struct OgBsMrNullTerminatedStringUnsafeGetLength const
    s_cfnNullTerminatedStringUnsafeGetLength[] = {
        ogPvMacroGenerateOgBsMrNullTerminatedStringUnsafeGetLength(
            OgBsNullTerminatedStringUnsafeGetLength_MuslLibC
        ),
        ogPvMacroGenerateOgBsMrNullTerminatedStringUnsafeGetLength(
            OgBsNullTerminatedStringUnsafeGetLength_SystemLibC
        ),
};

#if defined(OgMacroBenchmarkOgBsNullTerminatedStringUnsafeGetLength)
#define OgDefinitionOgBsNullTerminatedStringUnsafeGetLength \
    OgMacroBenchmarkOgBsNullTerminatedStringUnsafeGetLength
#else
#define OgDefinitionOgBsNullTerminatedStringUnsafeGetLength \
    OgBsNullTerminatedStringUnsafeGetLength_MuslLibC
#endif

void OgBsMoreMemoryNullTerminatedStringGetLength(
    const struct OgBsMrNullTerminatedStringUnsafeGetLength **const pcrgstOutput,
    OgUnsignedIntegerSize *const puOutputLength
) OgMacroTagNoException
{
    if(pcrgstOutput == OgNullptr || puOutputLength == OgNullptr)
    {
        return;
    }
    *pcrgstOutput = s_cfnNullTerminatedStringUnsafeGetLength;
    *puOutputLength = sizeof(s_cfnNullTerminatedStringUnsafeGetLength) /
        sizeof(struct OgBsMrNullTerminatedStringUnsafeGetLength);
    return;
}

 
enum OgBsStringException OgBsNullTerminatedStringGetLength(
    const OgConstantString OgMacroTagRestrict pcsString,
    OgUnsignedIntegerSize *OgMacroTagRestrict const puLength
) OgMacroTagNoException
{
    if(pcsString == OgNullptr || puLength == OgNullptr)
    {
        return OgBsStrExcInvalidParameter;
    }
    (*puLength) = OgDefinitionOgBsNullTerminatedStringUnsafeGetLength(pcsString);
    return OgBsStrExcNone;
}
/* NOLINTEND(cppcoreguidelines-*) */
