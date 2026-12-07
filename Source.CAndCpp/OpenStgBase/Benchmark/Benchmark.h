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
#define OgPvBmStDestroyed UINT64_C(0x0000000000000004)
#define OgPvBmStInvalidStatus UINT64_C(0x0000000000000008)

#if defined(_WIN32)
#endif
#if defined(unix) || defined(__unix__) || defined(__unix)
struct ogPvBsPosixBenckmarkTimer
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
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkCreateOptions,
                OgPVoid
            );
            enum OgBsBenchmarkException (*pfnDestroy)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict
            );
            enum OgBsBenchmarkException (*pfnStart)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnStop)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnSuspend)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnResume)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnGetTotalTime)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
                struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
                enum OgBsBenchmarkOperationOptions ufOperationOptions
            );
            enum OgBsBenchmarkException (*pfnReset)(
                struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
                enum OgBsBenchmarkOperationOptions ufOperationOptions
            );

            enum OgBsBenchmarkCreateOptions efOptions;
        };
    };
};

OgMacroStaticAssert(
    sizeof(struct OgBsStBenckmarkTimer) >= sizeof(struct ogPvBsPosixBenckmarkTimer),
    "Make sure that converting `struct OgBsStBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);
OgMacroStaticAssert(
    OgMacroAlignOf(struct OgBsStBenckmarkTimer) >= OgMacroAlignOf(struct ogPvBsPosixBenckmarkTimer),
    "Make sure that converting `struct OgBsStBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroy_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStart_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStop_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspend_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResume_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden")) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithTimes(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden")) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithTimes(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden")) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException ogPvBsBenchmarkTimerReset_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
#endif

OgMacroCBlockEnd
