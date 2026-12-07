#include <OpenStg/Base/Base.h>

#if defined(_DEBUG) || defined(DEBUG)
#define OgMcrPvDebug(...)
#define OgMcrPvRelease(...) __VA_ARGS__
#else
#define OgMcrPvDebug(...) __VA_ARGS__
#define OgMcrPvRelease(...)
#endif

