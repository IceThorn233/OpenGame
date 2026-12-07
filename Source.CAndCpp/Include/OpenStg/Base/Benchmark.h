#if !defined(OgBaseMacroHeaderTagBenckmark)
#define OgBaseMacroHeaderTagBenckmark 1
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
OgMacroCBlockBegin

/* NOLINTBEGIN(cppcoreguidelines-*) */

/**
 * @enum OgBsBenckmarkException
 * @brief Exception of the benchmark.
 */
enum OgBsBenchmarkException
{
    /**
     * @var OgBsBenchmarkException OgBsBmExcNone
     * @brief No exception.
     */
    OgBsBmExcNone = 0x00000000,
    /**
     * @var OgBsBenckmarkException OgBsBmExcInvalidParameter
     * @brief Parameter is invaild.
     */
    OgBsBmExcInvalidParameter = 0x00000001,
    /*
     * @var OgBsBenckmarkException OgBsBmExcArithmeticOverflow
     * @brief Cause when arithmetic overflow.
     */
    OgBsBmExcArithmeticOverflow = 0x00000002,
    /*
     * @var OgBsBenckmarkException OgBsBmExcInvalidStatus
     * @brief Object status is invaild.
     */
    OgBsBmExcInvalidStatus = 0x00000003,
    /**
     * @var OgBsBenckmarkException OgBsBmExcUnrecoverableEvent
     * @brief The caller does not have permission to access the CPU-time clock
     */
    OgBsBmExcUnrecoverableException = 0x70000001,
    /**
     * @var OgBsBenckmarkException OgBsBmExcNotSupport
     * @brief The kernel does not support.
     */
    OgBsBmExcNotSupport = 0x40000002,
    /**
     * @var OgBsBenckmarkException OgBsBmExcNotSupport
     * @brief The kernel does not support.
     */
    OgBsBmExcInvalidPermission = 0x40000004,
    /**
     * @var OgBsBenchmarkException OgBsBmAyachiNene
     * @brief Ciallo～(∠・ω< )⌒★
     */
    OgBsBmExcAyachiNene = 0x0d000721,
};

/**
 * @enum OgBsBenchmarkOptions
 * @brief Options about benchmark operation.
 */
enum OgBsBenchmarkCreateOptions
{
    /**
     * @var OgBsBenchmarkOptions OgBsBmOptNone
     * @brief No options.
     */
    OgBsBmCOptNone = 0x00000000,
    OgBsBmCOptTimedTargetThread = 0x00000001,
    OgBsBmCOptTimedTargetProcess = 0x00000002,
    OgBsBmCOptTimedTargetMonotonic = 0x00000003,
    OgBsBmCOptTimedTargetRealtime = 0x00000004,
    OgBsBmCOptTimedSubjectOnlyRealTime = 0x00000010,
    OgBsBmCOptTimedSubjectBothUserModeAndKernalMode = 0x00000020,
    OgBsBmCOptImplementedByUser = 0x00000000,
#if defined(unix) || defined(__unix) || defined(__unix__)
    OgBsBmCOptImplementedWithClock = 0x00000100,
    OgBsBmCOptImplementedWithTimes = 0x00000200,
#endif
    /**
     * @var OgBsBenchmarkOptions OgBsBmOptRecursiveSuspendingAndResume
     * @brief Suspend and Resume is recursive.
     */
    OgBsBmCOptRecursiveSuspendAndResume = 0x00010000,
    /**
     * @var OgBsBenchmarkOptions OgBsBmCOptStartOnCreate
     * @brief Suspend and Resume is recursive.
     */
    OgBsBmCOptStartOnCreation = 0x00020000,
    /**
     * @var OgBsBenchmarkOptions OgBsBmOptDefault
     * @brief Default configuration.
     */
    OgBsBmCOptDefault = OgBsBmCOptTimedTargetThread | OgBsBmCOptTimedSubjectOnlyRealTime,
    /**
     * @var OgBsBenchmarkOptions OgBsBmOptAyachiNene
     * @brief Ciallo～(∠・ω< )⌒★
     */
    OgBsBmCOptAyachiNene = 0x0d000721,
};
struct OgBsBenchmarkTimespec
{
    OgUnsignedInteger64 u64Seconds;
    OgUnsignedInteger64 u64Nanoseconds;
};

enum OgBsBenchmarkOperationOptions
{
    OgBsBmOpOptNone = 0,
    OgBsBmOpOptSuspendAtStart = 0x00000001
};
#define OgConstantOgBsStBenckmarkTimerDataSize 256
#define OgConstantOgBsStBenckmarkTimerHiddenVariableSize 8
struct OgBsStBenckmarkTimer
{
    OgMacroAlignAsType(OgUIntPtr) OgUnsignedByte
        pbTypeSpecialData[OgConstantOgBsStBenckmarkTimerDataSize];
};

/**
 * @brief Create timer for benchmark.
 *
 * @param[out] pstTimer A pointer to a `OgBsStBenckmarkTimer` structure what will be filled.
 * @param ufTimerOptions Flags about timer creation.
 * @return Return a value to indicate what went wrong.
 * @retval OgBsBmExcNone Success.
 */
OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerCreate(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkCreateOptions ufTimerOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerDestroy(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerStart(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerStop(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerSuspend(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerResume(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerGetTotalTime(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;

OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) extern
enum OgBsBenchmarkException OgBsBenchmarkTimerReset(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException;
OgMacroCBlockEnd

/* NOLINTEND(cppcoreguidelines-*) */

#endif
