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

/* NOLINTBEGIN(cppcoreguidelines-*) */

enum OgBsBenchmarkException OgBsBenchmarkTimerCreate(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkCreateOptions efTimerOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException
{
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    memset(OgMacroReinterpretCast(OgPVoid, pstTimer), 0, sizeof(struct OgBsStBenckmarkTimer));
    switch(OgPvMacroBmCOptGetImplementationMethod(efTimerOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerCreate_ImplementedWithClock(
                OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer),
                efTimerOptions, pvAddtionalData
            );
        }
        break;
    case 0:
        break;
    default:
        return OgBsBmExcNotSupport;
        break;
    }
    switch(OgPvMacroBmCOptGetTimedTarget(efTimerOptions))
    {
    case OgBsBmCOptTimedTargetThread:
    case OgBsBmCOptTimedTargetProcess:
    case OgBsBmCOptTimedTargetRealtime:
    case OgBsBmCOptTimedTargetMonotonic:
        {
            return ogPvBsBenchmarkTimerCreate_ImplementedWithClock(
                OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer),
                efTimerOptions, pvAddtionalData
            );
        }
        break;
    default:
        return OgBsBmExcInvalidParameter;
        break;
    }
    return OgBsBmExcNone;
} /* End of `OgBsBenchmarkTimerCreate` */
enum OgBsBenchmarkException OgBsBenchmarkTimerDestroy(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerDestroy_ImplementedWithClock(pstInternalTimer);
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnDestroy != OgNullptr)
            {
                return (*pstInternalTimer).pfnDestroy(pstInternalTimer);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
} /* End of `OgBsBenchmarkTimerDestroy` */
enum OgBsBenchmarkException OgBsBenchmarkTimerStart(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerStart_ImplementedWithClock(
                pstInternalTimer, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnStart != OgNullptr)
            {
                return (*pstInternalTimer).pfnStart(pstInternalTimer, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
} /* End of `OgBsBenchmarkTimerStart` */

enum OgBsBenchmarkException OgBsBenchmarkTimerStop(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerStop_ImplementedWithClock(
                pstInternalTimer, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnStop != OgNullptr)
            {
                return (*pstInternalTimer).pfnStop(pstInternalTimer, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
} /* End of `OgBsBenchmarkTimerStop` */
enum OgBsBenchmarkException OgBsBenchmarkTimerSuspend(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerSuspend_ImplementedWithClock(
                pstInternalTimer, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnSuspend != OgNullptr)
            {
                return (*pstInternalTimer).pfnSuspend(pstInternalTimer, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
}

enum OgBsBenchmarkException OgBsBenchmarkTimerResume(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerResume_ImplementedWithClock(
                pstInternalTimer, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnResume != OgNullptr)
            {
                return (*pstInternalTimer).pfnResume(pstInternalTimer, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
}
enum OgBsBenchmarkException OgBsBenchmarkTimerGetTotalTime(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    struct OgBsBenchmarkTimespec *const OgMacroTagRestrict pstTimespec,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    memset(OgMacroReinterpretCast(OgPVoid, pstTimespec), 0, sizeof(struct OgBsBenchmarkTimespec));
    if(pstTimer == OgNullptr && pstTimespec == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerGetTotalTime_ImplementedWithTimes(
                pstInternalTimer, pstTimespec, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnGetTotalTime != OgNullptr)
            {
                return (*pstInternalTimer)
                    .pfnGetTotalTime(pstInternalTimer, pstTimespec, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
}

enum OgBsBenchmarkException OgBsBenchmarkTimerReset(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
) OgMacroTagNoException
{
    struct ogPvBsPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsPosixBenckmarkTimer *, pstTimer);
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerReset_ImplementedWithClock(
                pstInternalTimer, ufOperationOptions
            );
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnGetTotalTime != OgNullptr)
            {
                return (*pstInternalTimer).pfnReset(pstInternalTimer, ufOperationOptions);
            }
        }
        break;
    }
    return OgBsBmExcNotSupport;
}
/* NOLINTEND(cppcoreguidelines-*) */
#endif
