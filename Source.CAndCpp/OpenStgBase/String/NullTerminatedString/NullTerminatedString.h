#if !defined(OgBaseMacroHeaderTagString)
#include <OpenStg/Base/String.h>
#endif
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagBaseMoreString)
#include <OpenStg/Base/More/String.h>
#endif

OgMacroCBlockBegin

/* REFERENCE "https://git.musl-libc.org/cgit/musl/tree/src/string/strlen.c" */
OgMacroGnuAttribute(nonnull(1), nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_MuslLibC(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException;

OgMacroGnuAttribute(nonnull(1), nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_SystemLibC(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException;

OgMacroGnuAttribute(nonnull(1), nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
OgUnsignedIntegerSize OgBsNullTerminatedStringUnsafeGetLength_Simple(
    OgConstantString OgMacroTagRestrict pcsString
) OgMacroTagNoException;

OgMacroCBlockEnd
