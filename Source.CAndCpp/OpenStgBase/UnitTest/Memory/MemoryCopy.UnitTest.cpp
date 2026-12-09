#include <OpenStg/Base/Memory.h>
#include <catch2/catch_all.hpp>
#include <random>
#include <limits>
#include <span>
#include <stdlib.h>
#include <OpenStg/Base/More/Memory.h>

constexpr inline size_t c_uSourceBufferLength = 1 * 512 * 1024;
constexpr inline size_t c_uDestinationBufferLength =
    c_uSourceBufferLength + OgMacroAlignOf(OgUIntPtr) + 1;
constexpr inline size_t c_uRepeatTimes = 1 * 64;

/* $PWD/Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.c */
TEST_CASE(
    "enum OgBsMemoryManipulationException "
    "OgBsMemoryCopy(OgPVoid,OgUnsignedIntegerSize,OgPCVoid,OgUnsignedIntegerSize)",
    "[OpenStg::Base::Memory]"
)
{
    /* MSVC的已对其内存分配函数不同 */
    /* NOLINTBEGIN(cppcoreguidelines-*,cert-msc32-c,cert-msc51-cpp) */
#if defined(_WIN32)
    const auto lmbDeleter([](auto *pvPtr) {
        _aligned_free(static_cast<OgPVoid>(pvPtr));
    });
    const auto lmbAllcator([](size_t uSize) {
        return _aligned_alloc(uSize, 512);
    });
#else
    const auto lmbDeleter([](auto *pvPtr) -> void {
        free(static_cast<OgPVoid>(pvPtr));
    });
    const auto lmbAllcator([](size_t uSize) -> auto * {
        return aligned_alloc(512, uSize);
    });
#endif
    /* NOLINTEND(cppcoreguidelines-*,cert-msc32-c,cert-msc51-cpp) */

    std::shared_ptr<OgUnsignedByte> upbSource(
        static_cast<OgUnsignedByte *>(lmbAllcator(c_uSourceBufferLength)), lmbDeleter
    );
    std::shared_ptr<OgUnsignedByte> upbDestination(
        static_cast<OgUnsignedByte *>(lmbAllcator(c_uDestinationBufferLength)), lmbDeleter
    );
    if(upbSource == OgNullptr || upbDestination == OgNullptr)
    {
        REQUIRE(OgFalse);
        return;
    }
    const struct OgBsMrMemoryUnsafeCopy *rgst = OgNullptr;
    OgUnsignedIntegerSize uLength = 0;
    OgBsMoreMemoryUnsafeCopy(&rgst, &uLength);
    std::span<OgUnsignedByte> sSource(upbSource.get(), c_uSourceBufferLength);
    std::span<OgUnsignedByte> sDestination(upbDestination.get(), c_uDestinationBufferLength),
        sOffsetDestination;
    std::span<const struct OgBsMrMemoryUnsafeCopy> spMemoryUnsafeCopy(rgst, uLength);
    std::mt19937 rgRandomGenerator((std::random_device()()));
    for(auto &rbByte : sSource)
    {
        rbByte = rgRandomGenerator();
    }
    for(const auto &st : spMemoryUnsafeCopy)
    {
        for(size_t uRepeatTime = 0; uRepeatTime < c_uRepeatTimes; ++uRepeatTime)
        {
            for(size_t uOffset = 0; uOffset < OgMacroAlignOf(OgUIntPtr); ++uOffset)
            {
                memset(
                    OgMacroReinterpretCast(OgPVoid, upbDestination.get()), 0,
                    c_uDestinationBufferLength
                );
                sOffsetDestination = sDestination.subspan(uOffset, c_uSourceBufferLength);
                st.fn(
                    OgMacroReinterpretCast(OgPVoid, sOffsetDestination.data()), sSource.data(),
                    sOffsetDestination.size()
                );
                SECTION(st.szName)
                {
                    REQUIRE(sOffsetDestination.size() == sSource.size());
                    REQUIRE(
                        memcmp(
                            sSource.data(), sOffsetDestination.data(), sOffsetDestination.size()
                        ) == 0
                    );
                    /* 检查是否存在数组越界(上溢) */
                    REQUIRE(sOffsetDestination.end()[1] == 0);
                }
            }
        }
    }
}
