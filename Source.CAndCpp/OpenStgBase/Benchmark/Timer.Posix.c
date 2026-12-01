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

extern
enum OgBsBenchmarkException OgBsBenchmarkTimerCreate(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    const enum OgBsBenchmarkCreateOptions efTimerOptions,
    const OgPVoid pvAddtionalData
)
{
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod(efTimerOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerCreateImplementedWithClock(
                OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer),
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
        {
            if(OgPvMacroBmCOptGetTimedSubject(OgBsBmCOptTimedSubjectOnlyRealTime) ==
                OgBsBmCOptTimedSubjectOnlyRealTime)
            {
                return ogPvBsBenchmarkTimerCreateImplementedWithClock(
                    OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer),
                    efTimerOptions, pvAddtionalData
                );
            }
        }
        break;
    case OgBsBmCOptTimedTargetMonotonic:
        {
            return ogPvBsBenchmarkTimerCreateImplementedWithClock(
                OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer),
                efTimerOptions, pvAddtionalData
            );
        }
        break;
    default:
        return OgBsBmExcInvalidParameter;
        break;
    }
    return OgBsBmExcNone;
}
enum OgBsBenchmarkException OgBsBenchmarkTimerDestroy(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer
)
{
    struct ogPvBsStPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerDestroyImplementedWithClock(pstInternalTimer);
        }
        break;
    default:
        {
            if((*pstInternalTimer).pfnDestroy != OgNullptr)
            {
                return (*pstInternalTimer).pfnDestroy(pstInternalTimer);
            }
        }
    }
    return OgBsBmExcNotSupport;
}
enum OgBsBenchmarkException OgBsBenchmarkTimerStart(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    struct ogPvBsStPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerStartImplementedWithClock(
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
}

enum OgBsBenchmarkException OgBsBenchmarkTimerStop(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    struct ogPvBsStPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerStopImplementedWithClock(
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
}
enum OgBsBenchmarkException OgBsBenchmarkTimerSuspend(
    struct OgBsStBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkOperationOptions ufOperationOptions
)
{
    struct ogPvBsStPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerSuspendImplementedWithClock(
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
)
{
    struct ogPvBsStPosixBenckmarkTimer *pstInternalTimer =
        OgMacroReinterpretCast(struct ogPvBsStPosixBenckmarkTimer *, pstTimer);
    if(pstTimer == OgNullptr)
    {
        return OgBsBmExcInvalidParameter;
    }
    switch(OgPvMacroBmCOptGetImplementationMethod((*pstInternalTimer).efOptions))
    {
    case OgBsBmCOptImplementedWithClock:
        {
            return ogPvBsBenchmarkTimerResumeImplementedWithClock(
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
#endif
