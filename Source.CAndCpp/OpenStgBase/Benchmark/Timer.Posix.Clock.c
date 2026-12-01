#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#if defined(unix) || defined(__unix__) || defined(__unix)
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
#if !defined(OgBaseMacroHeaderTagMemory)
#include <OpenStg/Base/Memory.h>
#endif
#if !defined(OgBaseMacroHeaderTagBenckmark)
#include <OpenStg/Base/Benchmark.h>
#endif
#if !defined(OgBaseMacroHeaderTagBaseBenchmark)
#include "Benchmark.h"
#endif
#define OgConstantNanosecondsInPreSecond ((clock_t)1000000000)

OgMacroGnuAttribute(always_inline) OgMacroMsvc(__forceinline) static inline
void ogPvBsBmDeepCleanupTimer(
    struct ogPvBsStPosixBenckmarkTimer *const pstTimer
)
{
    /* 清除clockid ,tsstPreviousRecordTime 和 tsstTotalTime */
    memset(
        OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstPreviousRecordTime), 0,
        sizeof(struct timespec)
    );
    memset(OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstTotalTime), 0, sizeof(struct timespec));
    (*pstTimer).u64fStatus = OgPvBmStInvalidStatus | OgPvBmStBegun | OgPvBmStEnded;
    (*pstTimer).cidClockId = 0;
}

OgMacroGnuAttribute(always_inline) OgMacroMsvc(__forceinline) static inline
void ogPvBsBmTimespecSubtract(
    /* 被减数 */
    const struct timespec *const OgMacroTagRestrict ptsstMinandum,
    /* 减数 */
    const struct timespec *const OgMacroTagRestrict ptsstSubtraction,
    struct timespec *OgMacroTagRestrict ptsstResult
)
{
    clock_t cSecondDifference = (*ptsstMinandum).tv_sec - (*ptsstSubtraction).tv_sec;
    clock_t cNanosecondDifference = 0;
    if((*ptsstMinandum).tv_nsec < (*ptsstMinandum).tv_nsec)
    {
        --cSecondDifference;
        cNanosecondDifference = (*ptsstMinandum).tv_nsec + OgConstantNanosecondsInPreSecond -
            (*ptsstSubtraction).tv_nsec;
    }
    else
    {
        cNanosecondDifference = (*ptsstMinandum).tv_nsec - (*ptsstSubtraction).tv_nsec;
    }
    (*ptsstResult).tv_sec = cSecondDifference;
    (*ptsstResult).tv_nsec = cNanosecondDifference;
}

OgMacroGnuAttribute(always_inline) OgMacroMsvc(__forceinline) static inline
void ogPvBsBmTimespecAddEqual(
    struct timespec *OgMacroTagRestrict ptsstSum,
    const struct timespec *const OgMacroTagRestrict ptsst2
)
{
    clock_t cNanosecondSum = (*ptsstSum).tv_nsec + (*ptsst2).tv_nsec;
    clock_t cSecondSum =
        (*ptsstSum).tv_sec + (*ptsst2).tv_sec + cNanosecondSum / OgConstantNanosecondsInPreSecond;
    cNanosecondSum %= OgConstantNanosecondsInPreSecond;
    (*ptsstSum).tv_sec = cSecondSum;
    (*ptsstSum).tv_nsec = cNanosecondSum;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreateImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions const efCreateOptions,
    const OgPVoid pvAddtionalData
)
{
    memset(OgMacroStaticCast(OgPVoid, pstTimer), 0, sizeof(struct ogPvBsStPosixBenckmarkTimer));
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    /* 检查参数 */
    switch(OgPvMacroBmCOptGetTimedTarget(efCreateOptions))
    {
    case OgBsBmCOptTimedTargetThread:
        {
            pthread_t pthrId =
                ((pvAddtionalData != OgNullptr)
                        ? *OgMacroReinterpretCast(const pthread_t *, pvAddtionalData)
                        : pthread_self());
            switch(pthread_getcpuclockid(pthrId, &(*pstTimer).cidClockId))
            {
            case ENOENT:
                {
                    e = OgBsBmExcUnrecoverableException;
                    goto labCleanup;
                }
                break;
            case ESRCH:
                {
                    e =
                        ((pvAddtionalData == OgNullptr) ? OgBsBmExcUnrecoverableException
                                                        : OgBsBmExcInvalidParameter);
                    goto labCleanup;
                }
                break;
            default:
                e = OgBsBmExcUnrecoverableException;
                goto labCleanup;
                break;
            }
        }
        break;
    case OgBsBmCOptTimedTargetProcess:
        {
            const pid_t pid =
                ((pvAddtionalData != OgNullptr) ? *OgMacroStaticCast(const pid_t *, pvAddtionalData)
                                                : getpid());
            switch(clock_getcpuclockid(pid, &(*pstTimer).cidClockId))
            {
            case ENOSYS:
                {
                    e = OgBsBmExcNotSupport;
                    goto labCleanup;
                }
                break;
            case EPERM:
                {
                    e = OgBsBmExcInvalidPermission;
                    goto labCleanup;
                }
                break;
            case ESRCH:
                {
                    e =
                        ((pvAddtionalData == OgNullptr) ? OgBsBmExcUnrecoverableException
                                                        : OgBsBmExcInvalidParameter);
                    goto labCleanup;
                }
                break;
            default:
                {
                    /* 未预期错误 */
                    e = OgBsBmExcUnrecoverableException;
                    goto labCleanup;
                }
                break;
            }
        }
        break;
    case OgBsBmCOptTimedTargetMonotonic:
        {
            (*pstTimer).cidClockId = CLOCK_MONOTONIC;
        }
        break;
    default:
        {
            e = OgBsBmExcInvalidParameter;
            goto labCleanup;
        }
        break;
    }
    switch(OgPvMacroBmCOptGetTimedSubject(efCreateOptions))
    {
    case OgBsBmCOptTimedSubjectOnlyRealTime:
        {
            (*pstTimer).efOptions |= OgBsBmCOptTimedSubjectOnlyRealTime;
        }
        break;
    case OgBsBmCOptTimedSubjectBothUserModeAndKernalMode:
        {
            /* ClockT 系列函数无法统计用户模式和内核模式耗时 */
            e = OgBsBmExcNotSupport;
            goto labCleanup;
        }
        break;
    default:
        {
            /* 不支持的参数 */
            e = OgBsBmExcNotSupport;
            goto labCleanup;
        }
        break;
    }
    if(OgStatementHasFlag(efCreateOptions, OgBsBmCOptRecursiveSuspendAndResume))
    {
        OgStatementSetEmunFlag((*pstTimer).efOptions, OgBsBmCOptImplementedWithClock);
    }
    OgStatementSetEmunFlag((*pstTimer).efOptions, OgBsBmCOptImplementedWithClock);
    (*pstTimer).pfnCreate = ogPvBsBenchmarkTimerCreateImplementedWithClock;
    (*pstTimer).pfnStop = ogPvBsBenchmarkTimerStopImplementedWithClock;
    (*pstTimer).pfnStart = ogPvBsBenchmarkTimerStartImplementedWithClock;
    (*pstTimer).pfnDestroy = ogPvBsBenchmarkTimerDestroyImplementedWithClock;
    (*pstTimer).pfnSuspend = ogPvBsBenchmarkTimerSuspendImplementedWithClock;
    (*pstTimer).pfnResume = ogPvBsBenchmarkTimerResumeImplementedWithClock;
    return OgBsBmExcNone;
labCleanup:
    (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
    memset(OgMacroReinterpretCast(OgPVoid, pstTimer), 0, sizeof(struct OgBsStBenckmarkTimer));
    return e;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroyImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer
)
{
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) /* 已销毁的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }
    /* 例行检查 */
    if(OgPvMacroBmCOptGetImplementationMethod((*pstTimer).efOptions) !=
        OgBsBmCOptImplementedWithClock)
    {
        return OgBsBmExcInvalidParameter;
    }
    (*pstTimer).u64fStatus |= OgPvBmStDestroyed;

    /* 没有要释放的系统资源 */
    return OgBsBmExcNone;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerStartImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) || /* 已销毁的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStBegun) || /* 已开始的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStEnded) /* 已停止的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }

    (*pstTimer).u64fStatus |= OgPvBmStBegun;
    OgStatementIfSwitch(
        clock_gettime((*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime) == -1, errno
    )
    {
    /* points outside the accessible address space. */
    /* 理论上不可能发生~~所以我为什么要处理?~~ */
    case EFAULT:
        {
            e = OgBsBmExcUnrecoverableException;
            (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
            goto cleanup;
        }
        break;
    /*
     * The hot-pluggable device (like USB for example) represented by a
     * dynamic clk_id has disappeared after its character device was
     * opened.
     */
    /* 动态对象的clockid无效 */
    /* 真的会有这个问题吗? */
    case ENODEV:
    /*
     * The clockid specified is invalid for one of two reasons.  Either
     * the System-V style hard coded positive value is out of range, or
     * the dynamic clock ID does not refer to a valid instance of a
     * clock object.
     */
    /* clockid错误 */
    case EINVAL:
        {
            e = OgBsBmExcInvalidStatus;
            (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
            goto cleanup;
        }
        break;
    /* 数据溢出 */
    case EOVERFLOW:
        {
            e = OgBsBmExcArithmeticOverflow;
            (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
            goto cleanup;
        }
        break;
    /* 未处理错误 */
    default:
        {
            e = OgBsBmExcUnrecoverableException;
            (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
            goto cleanup;
        }
        break;
    }
    memset(OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstTotalTime), 0, sizeof(struct timespec));
    return OgBsBmExcNone;
cleanup:
    return e;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspendImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    struct timespec tsstCurrent, tsstDifference;
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) || /* 已销毁的 */
        !OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStBegun) || /* 未开始的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStEnded) /* 已停止的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }

    /* 例行检查 */
    if(OgPvMacroBmCOptGetImplementationMethod((*pstTimer).efOptions) !=
        OgBsBmCOptImplementedWithClock)
    {
        e = OgBsBmExcInvalidParameter;
        goto labCleanup;
    }
    if((*pstTimer).u64SuspendCount == 0)
    {
        OgStatementIfSwitch(clock_gettime((*pstTimer).cidClockId, &tsstCurrent) == -1, errno)
        {
            /* points outside the accessible address space. */
            /* 理论上不可能发生~~所以我为什么要处理?~~ */
        case EFAULT:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        /*
         * The hot-pluggable device (like USB for example) represented by a
         * dynamic clk_id has disappeared after its character device was
         * opened.
         */
        /* 动态对象的clockid无效 */
        /* 真的会有这个问题吗? */
        case ENODEV:
        /*
         * The clockid specified is invalid for one of two reasons.  Either
         * the System-V style hard coded positive value is out of range, or
         * the dynamic clock ID does not refer to a valid instance of a
         * clock object.
         */
        /* clockid错误 */
        case EINVAL:
            {
                e = OgBsBmExcInvalidStatus;
                goto labUnconverableCleanup;
            }
            break;
        /* 数据溢出 */
        case EOVERFLOW:
            {
                e = OgBsBmExcArithmeticOverflow;
                goto labUnconverableCleanup;
            }
            break;
        /* 未处理错误 */
        default:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        }
        (*pstTimer).u64SuspendCount += 1;
        ogPvBsBmTimespecSubtract(
            &tsstCurrent, &(*pstTimer).tsstPreviousRecordTime, &tsstDifference
        );
        ogPvBsBmTimespecAddEqual(&(*pstTimer).tsstTotalTime, &tsstDifference);
        memset(
            OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstPreviousRecordTime), 0,
            sizeof(struct timespec)
        );
    }
    else
    {
        if(OgStatementHasFlag((*pstTimer).efOptions, OgBsBmCOptRecursiveSuspendAndResume))
        {
            (*pstTimer).u64SuspendCount += 1;
        }
        else
        {
            e = OgBsBmExcInvalidStatus;
            goto labCleanup;
        }
    }

    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
labCleanup:
    return e;
}
/* Stop */
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStopImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    struct timespec tsstCurrent, tsstDifference;
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) || /* 已销毁的 */
        !OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStBegun) || /* 未开始的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStEnded) /* 已停止的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }

    if((*pstTimer).u64SuspendCount == 0)
    {
        OgStatementIfSwitch(clock_gettime((*pstTimer).cidClockId, &tsstCurrent) == -1, errno)
        {
            /* points outside the accessible address space. */
            /* 理论上不可能发生~~所以我为什么要处理?~~ */
        case EFAULT:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        /*
         * The hot-pluggable device (like USB for example) represented by a
         * dynamic clk_id has disappeared after its character device was
         * opened.
         */
        /* 动态对象的clockid无效 */
        /* 真的会有这个问题吗? */
        case ENODEV:
        /*
         * The clockid specified is invalid for one of two reasons.  Either
         * the System-V style hard coded positive value is out of range, or
         * the dynamic clock ID does not refer to a valid instance of a
         * clock object.
         */
        /* clockid错误 */
        case EINVAL:
            {
                e = OgBsBmExcInvalidStatus;
                goto labUnconverableCleanup;
            }
            break;
        /* 数据溢出 */
        case EOVERFLOW:
            {
                e = OgBsBmExcArithmeticOverflow;
                goto labUnconverableCleanup;
            }
            break;
        /* 未处理错误 */
        default:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        }
        ogPvBsBmTimespecSubtract(
            &tsstCurrent, &(*pstTimer).tsstPreviousRecordTime, &tsstDifference
        );
        ogPvBsBmTimespecAddEqual(&(*pstTimer).tsstTotalTime, &tsstDifference);
    }

    (*pstTimer).u64fStatus |= OgPvBmStEnded;
    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
    return e;
}
/* Resume */
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResumeImplementedWithClock(
    struct ogPvBsStPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    struct timespec tsstCurrent, tsstDifference;
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) || /* 已销毁的 */
        !OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStBegun) || /* 未开始的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStEnded) /* 已停止的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }

    if((*pstTimer).u64SuspendCount == 0)
    {
        e = OgBsBmExcInvalidStatus;
        goto labCleanup;
    }
    else if((*pstTimer).u64SuspendCount == 1)
    {
        OgStatementIfSwitch(clock_gettime((*pstTimer).cidClockId, &tsstCurrent) == -1, errno)
        {
        /* points outside the accessible address space. */
        /* 理论上不可能发生~~所以我为什么要处理?~~ */
        case EFAULT:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        /*
         * The hot-pluggable device (like USB for example) represented by a
         * dynamic clk_id has disappeared after its character device was
         * opened.
         */
        /* 动态对象的clockid无效 */
        /* 真的会有这个问题吗? */
        case ENODEV:
        /*
         * The clockid specified is invalid for one of two reasons.  Either
         * the System-V style hard coded positive value is out of range, or
         * the dynamic clock ID does not refer to a valid instance of a
         * clock object.
         */
        /* clockid错误 */
        case EINVAL:
            {
                e = OgBsBmExcInvalidStatus;
                goto labUnconverableCleanup;
            }
            break;
        /* 数据溢出 */
        case EOVERFLOW:
            {
                e = OgBsBmExcArithmeticOverflow;
                goto labUnconverableCleanup;
            }
            break;
        /* 未处理错误 */
        default:
            {
                e = OgBsBmExcUnrecoverableException;
                goto labUnconverableCleanup;
            }
            break;
        }
        ogPvBsBmTimespecSubtract(
            &tsstCurrent, &(*pstTimer).tsstPreviousRecordTime, &tsstDifference
        );
        ogPvBsBmTimespecAddEqual(&(*pstTimer).tsstTotalTime, &tsstDifference);
        (*pstTimer).tsstPreviousRecordTime = tsstCurrent;
    }
    else if((*pstTimer).u64SuspendCount > OgConstantUnsingedIntegerSizeMax)
    {
        e = OgBsBmExcArithmeticOverflow;
        goto labCleanup;
    }
    else if(OgStatementHasFlag((*pstTimer).efOptions, OgBsBmCOptRecursiveSuspendAndResume))
    {
        (*pstTimer).u64SuspendCount -= 1;
    }
    else
    {
        e = OgBsBmExcInvalidStatus;
        goto labCleanup;
    }
    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
labCleanup:
    return e;
}

#endif
