#include <OpenStg/Base/Memory.h>
#include <catch2/catch_all.hpp>
#include <random>
#include <limits>
#include <span>
#include <stdlib.h>
#include <OpenStg/Base/More/Memory.h>

constexpr inline size_t c_uSourceBufferLength = 128 * 1024 * 1024;
constexpr inline size_t c_uDestinationBufferLength =
    c_uSourceBufferLength + OgMacroAlignOf(OgUIntPtr) + 1;
constexpr inline int c_iSeed = 114514;

/* NOLINTBEGIN(cppcoreguidelines-*,cert-msc32-c,cert-msc51-cpp) */

/* $PWD/Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.c */
TEST_CASE(
    "enum OgBsMemoryManipulationException "
    "OgBsMemoryCopy(OgPVoid,OgUnsignedIntegerSize,OgPCVoid,OgUnsignedIntegerSize)",
    "[OpenStg::Base::Memory]"
)
{
#if defined(_WIN32)
    OgUnsignedByte *pbSource = OgMacroReinterpretCast(
        OgUnsignedByte *,
        _aligned_malloc(uSourceBufferLength, OgMacroAlignOf(OgUnsignedInteger64) * 4)
    );
    OgUnsignedByte *pbDestination = OgMacroReinterpretCast(
        OgUnsignedByte *,
        _aligned_malloc(uDestinationBufferLength, OgMacroAlignOf(OgUnsignedInteger64) * 4)
    );
#else
    OgUnsignedByte *pbSource = OgMacroReinterpretCast(
        OgUnsignedByte *,
        aligned_alloc(OgMacroAlignOf(OgUnsignedInteger64) * 4, c_uSourceBufferLength)
    );
    OgUnsignedByte *pbDestination = OgMacroReinterpretCast(
        OgUnsignedByte *,
        aligned_alloc(OgMacroAlignOf(OgUnsignedInteger64) * 4, c_uDestinationBufferLength)
    );
#endif

    const struct OgBsStMemoryUnsafeCopy *rgst = OgNullptr;
    OgUnsignedIntegerSize uLength = 0;
    OgBsMoreMemoryUnsafeCopy(&rgst, &uLength);
    if(pbSource == OgNullptr || pbDestination == OgNullptr)
    {
        REQUIRE(false);
        return;
    }
    memset(OgMacroReinterpretCast(OgPVoid, pbSource), 0, c_uSourceBufferLength);
    memset(OgMacroReinterpretCast(OgPVoid, pbDestination), 0, c_uDestinationBufferLength);
    std::span<OgUnsignedByte> sSource{pbSource, c_uSourceBufferLength};
    std::span<OgUnsignedByte> sDestination{pbDestination, c_uDestinationBufferLength};
    std::span<const struct OgBsStMemoryUnsafeCopy> sst{rgst, uLength};
    std::mt19937 rgRandomGenerator{c_iSeed};
    for(size_t uIndex = 0; uIndex < sSource.size(); ++uIndex)
    {
        sSource[uIndex] = rgRandomGenerator();
    }
    for(const auto &st : sst)
    {
        for(size_t uOffset = 0; uOffset < OgMacroAlignOf(OgUIntPtr); ++uOffset)
        {
            std::span<OgUnsignedByte> sOffsetDestination =
                sDestination.subspan(uOffset, c_uSourceBufferLength);
            st.fn(
                OgMacroReinterpretCast(OgPVoid, sOffsetDestination.data()), sSource.data(),
                sOffsetDestination.size()
            );
            REQUIRE(sOffsetDestination.size() == sSource.size());
            REQUIRE(
                memcmp(sSource.data(), sOffsetDestination.data(), sOffsetDestination.size()) == 0
            );
            /* 检查是否存在数组越界(上溢) */
            REQUIRE(sOffsetDestination.data()[sOffsetDestination.size() + 1] == 0);
            memset(
                OgMacroStaticCast(OgPVoid, sOffsetDestination.data()), 0, sOffsetDestination.size()
            );
        }
    }

#if defined(_WIN32)
    _aligned_free(OgMacroReinterpretCast(OgPVoid, pbSource));
    _aligned_free(OgMacroReinterpretCast(OgPVoid, pbDestination));
#else
    free(OgMacroReinterpretCast(OgPVoid, pbSource));
    free(OgMacroReinterpretCast(OgPVoid, pbDestination));
#endif
}

/* NOLINTEND(cppcoreguidelines-*,cert-msc32-c,cert-msc51-cpp) */
