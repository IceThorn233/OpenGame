#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif
#if !defined(OgBaseMacroHeaderTagBenckmark)
#include <OpenStg/Base/Benchmark.h>
#endif
#if defined(_WIN32)
#include <windows.h>
#endif

#include <time.h>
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

struct ogPvBsBenckmarkTimer
{
    union
    {
        OgMacroAlignAsType(OgUIntPtr) OgUnsignedByte
            pbTypeSpecialData[OgConstantOgBsBenckmarkTimerDataSize];
        OgMacroAlignAsType(OgUIntPtr) struct
        {
            OgUnsignedInteger64 u64SuspendCount;
            OgUnsignedInteger64 u64fStatus;
            union
            {
#if defined(unix) || defined(__unix__) || defined(__unix)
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
#endif
#if defined(_WIN32)
                struct
                {
                    LARGE_INTEGER liQpcPreviousRecordTime;
                    struct OgBsBenchmarkTimespec bmtsstWin32QpcTotalTime;
                };
#endif
            };
            enum OgBsBenchmarkException (*pfnCreate)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkCreateOptions,
                OgPVoid
            );
            enum OgBsBenchmarkException (*pfnDestroy)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict
            );
            enum OgBsBenchmarkException (*pfnStart)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnStop)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnSuspend)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnResume)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnGetTotalTime)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                struct OgBsBenchmarkTimespec *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );
            enum OgBsBenchmarkException (*pfnReset)(
                struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict,
                enum OgBsBenchmarkOperationOptions
            );

            enum OgBsBenchmarkCreateOptions efOptions;
        };
    };
};

OgMacroStaticAssert(
    sizeof(struct OgBsBenckmarkTimer) >= sizeof(struct ogPvBsBenckmarkTimer),
    "Make sure that converting `struct OgBsBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);
OgMacroStaticAssert(
    OgMacroAlignOf(struct OgBsBenckmarkTimer) >= OgMacroAlignOf(struct ogPvBsBenckmarkTimer),
    "Make sure that converting `struct OgBsBenckmarkTimer` to `struct OgBsPvStBenckmarkTimer` is "
    "safe."
);

#if defined(unix) || defined(__unix__) || defined(__unix)
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroy_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStart_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStop_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspend_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResume_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerReset_ImplementedWithClock(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1, 2))
OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithTimes(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

/*
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithTimes(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;
*/
#endif
#if defined(_WIN32)

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroy_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStart_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStop_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspend_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResume_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1)) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerReset_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow, visibility("hidden"), nonnull(1, 2))
OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
#endif

OgMacroCBlockEnd
