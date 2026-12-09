#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif
#if !defined(OgBaseMacroHeaderTagBaseMoreMemory)
#include <OpenStg/Base/More/Memory.h>
#endif

OgMacroCBlockBegin

#if (defined(OgMacroOptionsEnableSseAndSse2) && OgMacroOptionsEnableSseAndSse2) && \
    (defined(__SSE2__) && __SSE2__) && (defined(__SSE__) && __SSE__)
/* REFERENCE SIMD: https://github.com/skywind3000/FastMemcpy */
OgMacroGnuAttribute(target("sse"), target("sse2"), nonnull(1, 2), nothrow)
OgMacroMsvcDeclspec(nothrow) extern
void OgBsMemoryUnsafeCopy_SseAndSse2(
    OgPVoid OgMacroTagRestrict pvDestination,
    OgPCVoid OgMacroTagRestrict pcvSource,
    OgUnsignedIntegerSize uCount
) OgMacroTagNoException;
#endif
#if (defined(OgMacroOptionsEnableAvx) && OgMacroOptionsEnableAvx) && (defined(__AVX__) && __AVX__)
/* REFERENCE SIMD: https://github.com/skywind3000/FastMemcpy */
OgMacroGnuAttribute(target("avx"), nonnull(1, 2), nothrow) OgMacroMsvcDeclspec(nothrow) extern
void OgBsMemoryUnsafeCopy_Avx(
    OgPVoid OgMacroTagRestrict const pvDestination,
    OgPCVoid OgMacroTagRestrict const pcvSource,
    OgUnsignedIntegerSize uCount
) OgMacroTagNoException;
#endif

/* REFERENCE: https://en.cppreference.com/c/string/byte/memcpy */
OgMacroGnuAttribute(nonnull(1, 2), nothrow) OgMacroMsvcDeclspec(nothrow) extern
void OgBsMemoryUnsafeCopy_FromMuslLibC(
    OgPVoid OgMacroTagRestrict pvDestination,
    OgPCVoid OgMacroTagRestrict pcvSource,
    OgUnsignedIntegerSize uCount
) OgMacroTagNoException;

/* REFERENCE MUSLC MEMCPY: https://git.musl-libc.org/cgit/musl/tree/src/string/memcpy.c */
OgMacroGnuAttribute(nonnull(1, 2), nothrow) OgMacroMsvcDeclspec(nothrow) extern
void OgBsMemoryUnsafeCopy_SystemLibC(
    OgPVoid OgMacroTagRestrict pvDestination,
    OgPCVoid OgMacroTagRestrict pcvSource,
    OgUnsignedIntegerSize uCount
) OgMacroTagNoException;

OgMacroGnuAttribute(nonnull(1, 2), nothrow) OgMacroMsvcDeclspec(nothrow) extern
void OgBsMemoryUnsafeCopy_Simple(
    OgPVoid OgMacroTagRestrict pvDestination,
    OgPCVoid OgMacroTagRestrict pcvSource,
    OgUnsignedIntegerSize uCount
) OgMacroTagNoException;

OgMacroCBlockEnd
