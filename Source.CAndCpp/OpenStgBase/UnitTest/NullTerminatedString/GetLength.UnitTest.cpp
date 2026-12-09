#include <catch2/catch_all.hpp>
#include <OpenStg/Base/String.h>
#include <OpenStg/Base/More/String.h>
#include <random>
#include <OpenStg/Base/More/Memory.h>

constexpr unsigned int c_uRepeatTimes = 1024;

TEST_CASE(
    "enum OgBsStringException OgBsNullTerminatedStringGetLength"
    "(OgConstantString,OgUnsignedIntegerSize *const)",
    "[OpenStg::Base::String]"
)
{
    std::string szTestString(1024, 'S');
    std::mt19937 rgIntegerGenerator((std::random_device()()));
    std::uniform_int_distribution<unsigned int> uidDistribution(1, 1024 * 1024);
    unsigned int uRandomStringLength = 0;
    OgUnsignedIntegerSize uNullTerminatedStringUnsafeGetLengthLength = 0;
    const struct OgBsMrNullTerminatedStringUnsafeGetLength *rgNullTerminatedStringUnsafeGetLength =
        OgNullptr;
    OgBsMoreMemoryNullTerminatedStringGetLength(
        &rgNullTerminatedStringUnsafeGetLength, &uNullTerminatedStringUnsafeGetLengthLength
    );
    std::span<const struct OgBsMrNullTerminatedStringUnsafeGetLength>
        spNullTerminatedStringUnsafeGetLength(
            rgNullTerminatedStringUnsafeGetLength,
            static_cast<size_t>(uNullTerminatedStringUnsafeGetLengthLength)
        );
    for(const auto &st : spNullTerminatedStringUnsafeGetLength)
    {
        SECTION(st.szName)
        {
            for(size_t uTime = 0; uTime < c_uRepeatTimes; uTime += 8)
            {
                uRandomStringLength = uidDistribution(rgIntegerGenerator);
                szTestString = std::string(uRandomStringLength, 's');
                REQUIRE(st.fn(szTestString.c_str()) == szTestString.size());
            }
        }
    }
}
