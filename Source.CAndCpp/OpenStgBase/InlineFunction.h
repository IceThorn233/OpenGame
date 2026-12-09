#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif

/* NOLINTBEGIN(cppcoreguidelines-*) */
#if defined(_DEBUG) || defined(DEBUG)
#define OgMcrPvDebug(...)
#define OgMcrPvRelease(...) __VA_ARGS__
#define OgPvConstantIsRelease OgFalse
#define OgPvConstantIsDebug OgTrue
#else
#define OgMcrPvDebug(...) __VA_ARGS__
#define OgMcrPvRelease(...)
#define OgPvConstantIsRelease OgTrue
#define OgPvConstantIsDebug OgFalse
/* NOLINTEND(cppcoreguidelines-*) */
#endif
