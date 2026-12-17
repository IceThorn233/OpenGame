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
#include <sys/times.h>

/* NOLINTBEGIN(cppcoreguidelines-*) */
OgMacroGnuAttribute(nothrow, visibility("hidden")) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithTimes(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
);
/* NOLINTEND(cppcoreguidelines-*) */
#endif
