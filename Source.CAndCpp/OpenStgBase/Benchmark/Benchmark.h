#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif
#if !defined(OgBaseMacroHeaderTagBenckmark)
#include <OpenStg/Base/Benchmark.h>
#endif

#define OgPvMacroBmCOptGetTimedTarget(Expression) \
    (OgMacroStaticCast(enum OgBsBenchmarkCreateOptions, (Expression)) & 0x0000000F)
#define OgPvMacroBmCOptGetTimedSubject(Expression) \
    (OgMacroStaticCast(enum OgBsBenchmarkCreateOptions, (Expression)) & 0x000000F0)
#define OgPvMacroBmCOptGetImplementationMethod(Expression) \
    (OgMacroStaticCast(enum OgBsBenchmarkCreateOptions, (Expression)) & 0x00000F00)

OgMacroCBlockBegin

#define OgPvBmStBegun UINT64_C(0x0000000000000001)
#define OgPvBmStEnded UINT64_C(0x0000000000000002)
#define OgPvBmStInvalidStatus UINT64_C(0x0000000000000004)
#define OgPvBmStDestroyed UINT64_C(0x0000000000000008)

#if defined(_WIN32)
#endif
#if defined(unix) || defined(__unix__) || defined(__unix)
struct ogPvBsStPosixBenckmarkTimer
{
    union
    {
        OgMacroAlignAsType(OgUIntPtr) OgUnsignedByte
            pbTypeSpecialData[OgConstantOgBsStBenckmarkTimerDataSize];
        OgMacroAlignAsType(OgUIntPtr) struct
        {
            OgUnsignedInteger64 u64SuspendCount;
            OgUnsignedInteger64 u64fStatus;
            union
            {
                struct
                {
                    struct timespec tsstPreviousRecordTime;
                    struct timespec tsstTotalTime;
                    clockid_t cidClockId;
                };
                struct
                {
                    struct timespec tsstUserCpuTimeUsed;
                    struct timespec tsstSystemCpuTimeUsed;
                    struct timespec tsstPreviousRecordSystemTime;
                };
            };
            enum OgBsBenchmarkException (*pfnCreate)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkCreateOptions,
                OgPVoid
            );
            enum OgBsBenchmarkException (*pfnDestroy)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict
            );
            enum OgBsBenchmarkException (*pfnStart)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnStop)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnSuspend)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnResume)(
                struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkCreateOptions efOptions;
        };
    };
};

OgMacroStaticAssert(
    sizeof(struct OgBsStBenckmarkTimer) >= sizeof(struct ogPvBsStPosixBenckmarkTimer),
    "Make sure that converting `struct OgBsStBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);
OgMacroStaticAssert(
    OgMacroAlignOf(struct OgBsStBenckmarkTimer) >=
        OgMacroAlignOf(struct ogPvBsStPosixBenckmarkTimer),
    "Make sure that converting `struct OgBsStBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreateImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
);
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroyImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer
);
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStartImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
);
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStopImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
);
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspendImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
);

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResumeImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
);
OgMacroGnuAttribute(nothrow, visibility("hidden")) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreateImplementedWithTimes(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
);
#endif

OgMacroCBlockEnd
