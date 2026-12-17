/**
 * 吐槽：我在考虑什么兼容性？是想让WindowsNT4(With Visual C++6)跑吗？
 * \brief 我在干些什么啊???
 * \author IceThorn
 * \since Beijing 2026-11-12 19:24:30
 */
/* NOLINTBEGIN(cppcoreguidelines-*) */

#if !defined(OgBaseMacroHeaderTagBase)
#define OgBaseMacroHeaderTagBase 1

/* Anis C89 */
#include <assert.h>
#include <stdlib.h>
#include <stddef.h>
#include <time.h>
/* StdC99 */
#include <string.h>
#include <errno.h>
#include <uchar.h>
#include <stdbool.h>
#include <stdint.h>

#if __STDC_VERSION__ >= 201112L
/* StdC11 */
#include <stdalign.h>
#endif
#if __STDC_VERSION__ >= 201710L
/* StdC17 */
#endif
#if __STDC_VERSION__ >= 202311L
/* StdC23 */
#endif

#if __STDC_VERSION__ >= 201112L && __STDC_VERSION__ < 202311L
#include <stdalign.h>
#endif

#define OgMacroSinceAnsiC(Expression) Expression
#define OgMacroSinceAnsiCStatement(Expression) Expression
/* StdC95 */
#if __STDC_VERSION__ >= 199409L
#define OgMacroSinceC95(Expression) Expression
#define OgMacroSinceC95Statement(Expression) Expression
#else
#define OgMacroSinceC95(Expression)
#define OgMacroSinceC95Statement(Expression)
#endif
/* StdC99 */
#if __STDC_VERSION__ >= 199901L
#define OgMacroSinceC99(Expression) Expression
#define OgMacroSinceC99Statement(Expression) Expression
#else
#define OgMacroSinceC99(Expression)
#define OgMacroSinceC99Statement(Expression)
#endif
/* StdC11 */
#if __STDC_VERSION__ >= 201112L
#define OgMacroSinceC11(Expression) Expression
#define OgMacroSinceC11Statement(Expression) Expression
#else
#define OgMacroSinceC11(Expression)
#define OgMacroSinceC11Statement(Expression)
#endif
/* StdC17 */
#if __STDC_VERSION__ >= 201710L
#define OgMacroSinceC17(Expression) Expression
#define OgMacroSinceC17Statement(Expression) Expression
#else
#define OgMacroSinceC17(Expression)
#define OgMacroSinceC17Statement(Expression)
#endif
/* StdC23 */
#if __STDC_VERSION__ >= 202311L
#define OgMacroSinceC23(Expression) Expression
#define OgMacroSinceC23Statement(Expression) Expression
#define OgMacroC23Attribute(...) [[__VA_ARGS__]]
#define OgMacroBeforeC23(Expression)
#else
#define OgMacroSinceC23(Expression)
#define OgMacroSinceC23Statement(Expression)
#define OgMacroC23Attribute(...)
#define OgMacroBeforeC23(Expression) Expression
#endif

#if __STDC_VERSION__ < 201112L
#define OgMacroOnlyC11(Expression)
#define OgMacroOnlyC11Ex(C11Expression, C23Expression)
#elif 201112L <= __STDC_VERSION__ && __STDC_VERSION__ < 202311L
#define OgMacroOnlyC11(Expression) Expression
#define OgMacroOnlyC11Ex(C11Expression, C23Expression) C11Expression
#else
#define OgMacroOnlyC11(Expression)
#define OgMacroOnlyC11Ex(C11Expression, C23Expression) C23Expression
#endif

#if __STDC_VERSION__ >= 201112L || __cplusplus >= 201103L
#define OgMacroSinceC11OrCpp11(Expression) Expression
#else
#define OgMacroSinceC11OrCpp11(Expression)
#endif

#if !defined OgMacroOptionsEnableNonstandardFixedWidthIntegerTypes
#if defined(__has_include) && __has_include(<stdint.h>)
#include <stdint.h>
#define OgMacroOptionsEnableNonstandardFixedWidthIntegerTypes 0
#else
#define OgMacroOptionsEnableNonstandardFixedWidthIntegerTypes 1
#endif
#endif

#if (defined(__cplusplus) && __cplusplus >= 201103L) || \
    (defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L)
/* https://en.cppreference.com/cpp/language/alignof */
/* https://en.cppreference.com/cpp/language/alignas */
#define OgMacroAlignOf(Expression) alignof(Expression)
#define OgMacroAlignAs(Expression) alignas(Expression)
#define OgMacroStaticAssert static_assert
#elif defined(__STDC_VERSION__) && 201112L <= __STDC_VERSION__ && __STDC_VERSION__ < 202311L
/* https://en.cppreference.com/c/header/stdalign */
#define OgMacroAlignOf(Expression) _Alignof(Expression)
#define OgMacroAlignAs(Expression) _Alignas(Expression)
#define OgMacroStaticAssert _Static_assert
#elif __GNUC__
/* REFERENCE https://gcc.gnu.org/onlinedocs/gcc/Alignment.html */
#define OgMacroAlignOf(Expression) __alignof__(Expression)
#define OgMacroAlignAs(Expression) __attribute__((aligned(Expression)))
#define OgMacroStaticAssert(...)
#elif defined(_MSC_VER)
/* REFERENCE https://learn.microsoft.com/en-us/cpp/cpp/align-cpp */
#include <crtdbg.h>
#define OgMacroAlignOf(Expression) __alignof(Expression)
#define OgMacroAlignAs(Expression) __declspec(align(Expression))
#define OgMacroStaticAssert(BooleanExpression, ...) _STATIC_ASSERT((BooleanExpression))
#endif
#define OgMacroAlignAsType(Expression) OgMacroAlignAs(OgMacroAlignOf(Expression))

#if defined(_MSC_VER)
#define OgMacroMsvc(Expression) Expression
#define OgMacroMsvcDeclspec(Expression) __declspec(Expression)
#define OgMacroGnu(...)
#define OgMacroGnuAttribute(...)
#define OgMacroAlwaysInline __forceinline
#define OgMacroTagRestrict __declspec(restrict)
#define OgMacroTagThreadLocal __declspec(thread)
#define OgMacroTagNoReturn __declspec(noreturn)
#elif defined(__GNUC__) || defined(__clang__)
#define OgMacroMsvc(Expression)
#define OgMacroMsvcDeclspec(Expression)
#define OgMacroGnu(...) __VA_ARGS__
#define OgMacroGnuAttribute(...) __attribute__((__VA_ARGS__))
#define OgMacroAlwaysInline __attribute__((__always_inline__))
#define OgMacroTagRestrict __restrict__
#define OgMacroTagThreadLocal __thread
#define OgMacroTagNoReturn __attribute__((noreturn))
#else
#define OgMacroMsvc(...)
#define OgMacroMsvcDeclspec(Expression)
#define OgMacroGnu(...)
#define OgMacroGnuAttribute(...)
#define OgMacroAlwaysInline
#define OgMacroTagRestrict OgMacroSinceC99(restrict)
#define OgMacroTagThreadLocal OgMacroOnlyC11Ex(_Thread_local, thread_local)
#define OgMacroTagNoReturn OgMacroOnlyC11Ex(_Noreturn, [[noreturn]])
#endif

#if defined(_WIN32)
#if defined(OgMacroOptionsCompileSource) || OgMacroOptionsCompileSource
#define OpenGameApi __declspec(dllexport)
#else
#define OpenGameApi __declspec(dllimport)
#endif
#else
#if defined(OgMacroOptionsCompileSource) || OgMacroOptionsCompileSource
#define OpenGameApi
#else
#define OpenGameApi extern
#endif
#endif

#define OgMacroTagNoException OgMacroCpp(noexcept)
#define OgMacroBooleanToString(Expression) \
    ((OgMacroStaticCast(bool, Expression)) ? "true" : "false")

#if !defined(OgMacroTagRestrict)
#define OgMacroTagRestrict OgMacroSinceC11(restrict)
#endif

#if defined(__cplusplus)
#define OgMacroC(...)
#define OgMacroCStatement(Expression)
#define OgMacroCpp(...) __VA_ARGS__
#define OgMacroCppStatement(Expression) Expression
#define OgMacroCBlockBegin \
    extern "C" \
    {
#define OgMacroCBlockEnd }
#define OgMacroUIntPtrCast(Expression) (reinterpret_cast<OgUIntPtr>(Expression))
#define OgMacroStaticCast(Type, Expression) (static_cast<Type>(Expression))
#define OgMacroReinterpretCast(Type, Expression) (reinterpret_cast<Type>(Expression))
#else
#define OgMacroC(...) __VA_ARGS__
#define OgMacroCStatement(Expression) Expression
#define OgMacroCpp(...)
#define OgMacroCppStatement(Expression)
#define OgMacroCBlockBegin
#define OgMacroCBlockEnd
#define OgMacroUIntPtrCast(Expression) ((OgUIntPtr)(Expression))
#define OgMacroStaticCast(Type, Expression) ((Type)(Expression))
#define OgMacroReinterpretCast(Type, Expression) ((Type)(OgPVoid)(Expression))
#endif

#if __STDC_VERSION__ >= 202311L || __cplusplus >= 201103L
#define OgNullptr nullptr
#elif defined(__cplusplus)
#define OgNullptr 0L
#else
#define OgNullptr ((OgPVoid)0)
#endif

#if defined(__cplusplus) && __cplusplus >= 201103L
#define OgMacroSinceCpp11(...) __VA_ARGS__
#else
#define OgMacroSinceCpp11(...)
#endif

#define OgStatementHasFlag(Value, Flag) (((Value) & (Flag)) == (Flag))
#define OgStatementSetEmunFlag(Variable, Flag) \
    ((*OgMacroReinterpretCast(unsigned int *, &(Variable))) = (Flag))
#define OgStatementIfSwitch(IfConditionExpression, SwitchExpression) \
    if((IfConditionExpression)) \
        switch((SwitchExpression))

OgMacroCBlockBegin

typedef char OgCharacter, *OgString;
typedef signed char OgSignedCharater;
typedef unsigned char OgUnsignedCharater;
typedef int8_t OgSignedInteger8, OgInteger8, OgSignedByte, OgSByte;
typedef uint8_t OgUnsignedInteger8, OgUnsignedByte, OgByte;
typedef int16_t OgSignedInteger16, OgInteger16;
typedef uint16_t OgUnsignedInteger16;
typedef int32_t OgSignedInteger32, OgInteger32;
typedef uint32_t OgUnsignedInteger32;
typedef int64_t OgSignedInteger64, OgInteger64;
typedef uint64_t OgUnsignedInteger64;
typedef int64_t OgSignedIntegerSize;
typedef uint64_t OgUnsignedIntegerSize;
typedef intptr_t OgIntPtr, OgPointerSizedSignedInteger;
typedef uintptr_t OgUIntPtr, OgPointerSizedUnsignedInteger;
typedef void *OgPVoid;
typedef const void *OgPCVoid;

typedef uint8_t OgBoolean, Og8BitBoolean;
typedef uint32_t Og32BitBoolean;

#define OgFalse 0
#define OgTrue 1
#define OgBooleanFalse UINT8_C(0)
#define OgBooleanTrue UINT8_C(1)
#define Og8BitBooleanFalse UINT8_C(0)
#define Og8BitBooleanTrue UINT8_C(1)
#define Og32BitBooleanFalse UINT32_C(0)
#define Og32BitBooleanTrue UINT32_C(1)

#define OgMacroSignedInteger8Constant(Value) INT8_C(Value)
#define OgMacroUnsignedInteger8Constant(Value) UINT8_C(Value)
#define OgMacroSignedInteger16Constant(Value) INT16_C(Value)
#define OgMacroUnsignedInteger16Constant(Value) UINT16_C(Value)
#define OgMacroSignedInteger32Constant(Value) INT32_C(Value)
#define OgMacroUnsignedInteger32Constant(Value) UINT32_C(Value)
#define OgMacroSignedInteger64Constant(Value) INT64_C(Value)
#define OgMacroUnsignedInteger64Constant(Value) UINT64_C(Value)
#define OgMacroSignedIntegerSizeConstant(Value) INT64_C(Value)
#define OgMacroUnsignedIntegerSizeConstant(Value) UINT64_C(Value)

#define OgConstantSingedIntegerSizeMax OgMacroSignedIntegerSizeConstant(0x00FFFFFFFFFFFFFF)
#define OgConstantUnsingedIntegerSizeMax OgMacroUnsignedIntegerSizeConstant(0x00FFFFFFFFFFFFFF)

typedef const char OgConstantCharacter, *OgConstantString;
typedef const char *OgConstantString;

#if defined(OgMacroOptionsEnableUnicode) && OgMacroOptionsEnableUnicode
typedef const wchar_t OgConstantWidthCharacter, *OgConstantWidthString;
typedef wchar_t OgWidthCharacter, *OgWidthString;
#if defined(__cplusplus) && defined(__cpp_char8_t)
typedef const char8_t OgConstantUtf8Character, *OgConstantUtf8String;
typedef char8_t OgUtf8Character, *OgUtf8String;
#else
typedef const char OgConstantUtf8Character, *OgConstantUtf8String;
typedef char OgUtf8Character, *OgUtf8String;
#endif
#if (defined(__STDC_UTF_16__) && defined(__STDC_UTF_32__)) || __cplusplus >= 201103L
typedef const char16_t OgConstantUtf16Character, *OgConstantUtf16String;
typedef char16_t OgUtf16Character, *OgUtf16String;
typedef const char32_t OgConstantUtf32Character, *OgConstantUtf32String;
typedef char32_t OgUtf32Character, *OgUtf32String;
#else
typedef const uint16_t OgConstantUtf16Character, *OgConstantUtf16String;
typedef uint16_t OgUtf16Character, *OgUtf16String;
typedef const uint32_t OgConstantUtf32Character, *OgConstantUtf32String;
typedef uint32_t OgUtf32Character, *OgUtf32String;
#endif
#endif


/* NOLINTEND(cppcoreguidelines-*) */
OgMacroCBlockEnd
#endif
