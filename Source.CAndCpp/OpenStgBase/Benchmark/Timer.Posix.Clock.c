#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <inttypes.h>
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
#define OgConstantNanosecondsInPreSecond ((clock_t)(1000 * 1000 * 1000))

/* NOLINTBEGIN(cppcoreguidelines-*) */

OgMacroGnuAttribute(always_inline, nothrow) OgMacroMsvc(__forceinline)
OgMacroMsvcDeclspec(nothrow) static inline
void ogPvBsBmDeepCleanupTimer(
    struct ogPvBsPosixBenckmarkTimer *const pstTimer
) OgMacroTagNoException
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

OgMacroGnuAttribute(always_inline, nothrow) OgMacroMsvcDeclspec(nothrow)
OgMacroMsvc(__forceinline) static inline
void ogPvBsBmTimespecSubtract(
    /* 被减数 */
    const struct timespec *const OgMacroTagRestrict ptsstMinandum,
    /* 减数 */
    const struct timespec *const OgMacroTagRestrict ptsstSubtraction,
    struct timespec *OgMacroTagRestrict ptsstResult
) OgMacroTagNoException
{
    time_t cSecondDifference = (*ptsstMinandum).tv_sec - (*ptsstSubtraction).tv_sec;
    time_t cNanosecondDifference = 0;
    if((*ptsstMinandum).tv_nsec < (*ptsstSubtraction).tv_nsec)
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

OgMacroGnuAttribute(always_inline, nothrow) OgMacroMsvcDeclspec(nothrow)
OgMacroMsvc(__forceinline) static inline
void ogPvBsBmTimespecAddEqual(
    struct timespec *OgMacroTagRestrict ptsstSum,
    const struct timespec *const OgMacroTagRestrict ptsst2
) OgMacroTagNoException
{
    time_t cNanosecondSum = (*ptsstSum).tv_nsec + (*ptsst2).tv_nsec;
    if(cNanosecondSum >= OgConstantNanosecondsInPreSecond)
    {
        cNanosecondSum -= OgConstantNanosecondsInPreSecond;
        (*ptsstSum).tv_sec += 1;
    }
    (*ptsstSum).tv_sec += (*ptsst2).tv_sec;
    (*ptsstSum).tv_nsec = cNanosecondSum;
}

OgMacroGnuAttribute(always_inline, nothrow) OgMacroMsvcDeclspec(nothrow)
OgMacroMsvc(__forceinline) static inline
enum OgBsBenchmarkException ogPvBsBmClockGetTimespec(
    const clockid_t cidClockId,
    struct timespec *const ptsstPreviousRecordTime,
    struct timespec *const ptsstTotalTime
) OgMacroTagNoException
{
    struct timespec tsstCurrent, tsstDifference;
    OgStatementIfSwitch(clock_gettime(cidClockId, &tsstCurrent) == -1, errno)
    {
        /* points outside the accessible address space. */
        /* 理论上不可能发生~~所以我为什么要处理?~~ */
    case EFAULT:
        {
            return OgBsBmExcUnrecoverableException;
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
            return OgBsBmExcInvalidStatus;
        }
        break;
    /* 数据溢出 */
    case EOVERFLOW:
        {
            return OgBsBmExcArithmeticOverflow;
        }
        break;
    /* 未处理错误 */
    default:
        {
            return OgBsBmExcUnrecoverableException;
        }
        break;
    }
    ogPvBsBmTimespecSubtract(&tsstCurrent, ptsstPreviousRecordTime, &tsstDifference);
    ogPvBsBmTimespecAddEqual(ptsstTotalTime, &tsstDifference);
    (*ptsstPreviousRecordTime) = tsstCurrent;
    return OgBsBmExcNone;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions const efCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException
{
    memset(OgMacroStaticCast(OgPVoid, pstTimer), 0, sizeof(struct ogPvBsPosixBenckmarkTimer));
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
            case 0:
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
            case 0:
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
    case OgBsBmCOptTimedTargetRealtime:
        {
            (*pstTimer).cidClockId = CLOCK_REALTIME;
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
            OgStatementSetEmunFlag((*pstTimer).efOptions, OgBsBmCOptTimedSubjectOnlyRealTime);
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
    if(OgStatementHasFlag(efCreateOptions, OgBsBmCOptStartOnCreation))
    {
        return ogPvBsBenchmarkTimerStart_ImplementedWithClock(pstTimer, OgBsBmOpOptNone);
    }
    OgStatementSetEmunFlag((*pstTimer).efOptions, OgBsBmCOptImplementedWithClock);
    (*pstTimer).pfnCreate = ogPvBsBenchmarkTimerCreate_ImplementedWithClock;
    (*pstTimer).pfnStop = ogPvBsBenchmarkTimerStop_ImplementedWithClock;
    (*pstTimer).pfnStart = ogPvBsBenchmarkTimerStart_ImplementedWithClock;
    (*pstTimer).pfnDestroy = ogPvBsBenchmarkTimerDestroy_ImplementedWithClock;
    (*pstTimer).pfnSuspend = ogPvBsBenchmarkTimerSuspend_ImplementedWithClock;
    (*pstTimer).pfnResume = ogPvBsBenchmarkTimerResume_ImplementedWithClock;
    (*pstTimer).pfnGetTotalTime = ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithTimes;
    (*pstTimer).pfnReset = ogPvBsBenchmarkTimerReset_ImplementedWithClock;
    return OgBsBmExcNone;
labCleanup:
    (*pstTimer).u64fStatus |= OgPvBmStInvalidStatus;
    memset(OgMacroReinterpretCast(OgPVoid, pstTimer), 0, sizeof(struct OgBsStBenckmarkTimer));
    return e;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerDestroy_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException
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

enum OgBsBenchmarkException ogPvBsBenchmarkTimerStart_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    if(
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStDestroyed) || /* 已销毁的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStBegun) || /* 已开始的 */
        OgStatementHasFlag((*pstTimer).u64fStatus, OgPvBmStEnded) || /* 已停止的 */
        ((*pstTimer).u64SuspendCount != 0) /* 已挂起的 */ /* 真的会有这样的未初始化对象吗? */
    )
    {
        return OgBsBmExcInvalidStatus;
    }

    if(OgStatementHasFlag(ufOperationOptions, OgBsBmOpOptSuspendAtStart))
    {
        memset(
            OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstTotalTime), 0, sizeof(struct timespec)
        );
        memset(
            OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstPreviousRecordTime), 0,
            sizeof(struct timespec)
        );
        (*pstTimer).u64SuspendCount += 1;
    }
    else
    {
        OgStatementIfSwitch(
            clock_gettime((*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime) == -1, errno
        )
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
    }
    (*pstTimer).u64fStatus |= OgPvBmStBegun;

    memset(OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstTotalTime), 0, sizeof(struct timespec));
    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
    return e;
}

enum OgBsBenchmarkException ogPvBsBenchmarkTimerSuspend_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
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
        return OgBsBmExcInvalidParameter;
    }
    if((*pstTimer).u64SuspendCount == 0)
    {
        e = ogPvBsBmClockGetTimespec(
            (*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime, &(*pstTimer).tsstTotalTime
        );
        (*pstTimer).u64SuspendCount += 1;
        if(e != OgBsBmExcNone)
        {
            goto labUnconverableCleanup;
        }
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
            return OgBsBmExcInvalidStatus;
        }
    }
    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
    return e;
}
/* Stop */
enum OgBsBenchmarkException ogPvBsBenchmarkTimerStop_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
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
        e = ogPvBsBmClockGetTimespec(
            (*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime, &(*pstTimer).tsstTotalTime
        );
        if(e != OgBsBmExcNone)
        {
            goto labUnconverableCleanup;
        }
    }

    (*pstTimer).u64fStatus |= OgPvBmStEnded;
    return OgBsBmExcNone;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
    return e;
}

/* Resume */
/* 恢复计时 */
enum OgBsBenchmarkException ogPvBsBenchmarkTimerResume_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    enum OgBsBenchmarkException e = OgBsBmExcNone;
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
        OgStatementIfSwitch(
            clock_gettime((*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime) == -1, errno
        )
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
        (*pstTimer).u64SuspendCount -= 1;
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

enum OgBsBenchmarkException ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithTimes(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{

    enum OgBsBenchmarkException e = OgBsBmExcNone;
    struct timespec tsstTotalTime = (*pstTimer).tsstTotalTime;
    OgUnsignedInteger64 u64fStatus = (*pstTimer).u64fStatus;

    if(
        OgStatementHasFlag(u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        !OgStatementHasFlag(u64fStatus, OgPvBmStBegun) /* 未开始的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }
    if(OgStatementHasFlag(u64fStatus, OgPvBmStDestroyed) /* 已销毁的 */ ||
        OgStatementHasFlag(u64fStatus, OgPvBmStEnded) /* 已停止的 */ ||
        (*pstTimer).u64SuspendCount != 0 /* 已挂起的 */)
    {
        (*pstTimespec).u64Seconds =
            OgMacroStaticCast(OgUnsignedInteger64, (*pstTimer).tsstTotalTime.tv_sec);
        (*pstTimespec).u64Nanoseconds =
            OgMacroStaticCast(OgUnsignedInteger64, (*pstTimer).tsstTotalTime.tv_nsec);
        return OgBsBmExcNone;
    }
    e = ogPvBsBmClockGetTimespec(
        (*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime, &tsstTotalTime
    );
    if(e != OgBsBmExcNone)
    {
        (*pstTimespec).u64Seconds = UINT64_C(0);
        (*pstTimespec).u64Nanoseconds = UINT64_C(0);
        return e;
    }
    else
    {
        (*pstTimespec).u64Seconds =
            OgMacroReinterpretCast(OgUnsignedInteger64, tsstTotalTime.tv_sec);
        (*pstTimespec).u64Nanoseconds =
            OgMacroReinterpretCast(OgUnsignedInteger64, tsstTotalTime.tv_nsec);
        return OgBsBmExcNone;
    }
}
enum OgBsBenchmarkException ogPvBsBenchmarkTimerReset_ImplementedWithClock(
    struct ogPvBsPosixBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{

    OgUnsignedInteger64 u64fStatus = (*pstTimer).u64fStatus;
    if(
        OgStatementHasFlag(u64fStatus, OgPvBmStInvalidStatus) || /* 状态错误 */
        !OgStatementHasFlag(u64fStatus, OgPvBmStBegun) || /* 未开始的 */
        OgStatementHasFlag(u64fStatus, OgPvBmStEnded) || /* 已结束的 */
        OgStatementHasFlag(u64fStatus, OgPvBmStDestroyed) /* 已销毁的 */
    )
    {
        return OgBsBmExcInvalidStatus;
    }
    enum OgBsBenchmarkException e = OgBsBmExcNone;
    OgStatementIfSwitch(
        clock_gettime((*pstTimer).cidClockId, &(*pstTimer).tsstPreviousRecordTime) == -1, errno
    )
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
    memset(OgMacroReinterpretCast(OgPVoid, &(*pstTimer).tsstTotalTime), 0, sizeof(struct timespec));
    return e;
labUnconverableCleanup:
    ogPvBsBmDeepCleanupTimer(pstTimer);
    return e;
}
/* NOLINTEND(cppcoreguidelines-*) */
#endif
