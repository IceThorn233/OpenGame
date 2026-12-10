#include "Benchmark.h"

#if defined(_WIN32)

  OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsBenchmarkException ogPvBsBenchmarkTimerCreate_ImplementedWithQpc(
    struct ogPvBsBenckmarkTimer *const OgMacroTagRestrict pstTimer,
    enum OgBsBenchmarkCreateOptions ufCreateOptions,
    const OgPVoid pvAddtionalData
) OgMacroTagNoException;
#endif
