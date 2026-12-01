#include <OpenStg/Base/String.h>

OgMacroGnuAttribute(always_inline, const) static inline
enum OgBsStringException pvOgBsStringAppend(
    OgString OgMacroTagRestrict psDestination,
    OgConstantString OgMacroTagRestrict pcsSource
)
{
    return OgBsStrExcNone;
}
enum OgBsStringException OgBsNullTerminatedStringAppend(
    OgString psDestination,
    OgUnsignedIntegerSize sDestinationLength,
    OgConstantString pcsSource,
    enum OgBsStringManipulationOptions ufStringManipulationOptions
)
{
    return OgBsStrExcNone;
}
