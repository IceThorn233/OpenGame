#include <cstdio>
#include <unistd.h>
#include <OpenStg/Base/Benchmark.h>
#include <OpenStg/Base/More/Memory.h>
#include <stdlib.h>
#if defined(__cplusplus) && __cplusplus >= 202302L
import std;
#else
#endif

constexpr inline size_t c_uSourceBufferLength = 128 * 1024 * 1024;
/* 这里预留了偏移量 */
constexpr inline size_t c_uDestinationBufferLength =
    c_uSourceBufferLength + OgMacroAlignOf(OgUIntPtr) + 1;
/* 随机数生成种子 */
constexpr inline OgUnsignedInteger64 c_iSeed = UINT64_C(1145141919810);

[[noreturn, gnu::noreturn, gnu::nothrow]]
OgMacroMsvcDeclspec(noreturn) OgMacroMsvcDeclspec(nothrow) OgMacroGnuAttribute(noreturn, nothrow)
void exitWithMessage(
    std::string_view svMessage
) noexcept
{
    /* NOLINTBEGIN(cppcoreguidelines-*,cert-err33-c) */
    fprintf(stderr, "%s\n", svMessage.data());
    /* NOLINTEND(cppcoreguidelines-*,cert-err33-c) */
    std::terminate();
    _Exit(EXIT_FAILURE);
}

int main(
    const int iArgc, const char *const *rgszArgv
)
{
    /* NOLINTBEGIN(cppcoreguidelines-*,cert-err33-c) */
    const auto lmbdDeleter = [](OgUnsignedByte *pAlignedMemory) {
#if defined(_WIN32)
#else
        free(pAlignedMemory);
#endif
    };
    const auto lmbAllocator = [](OgUnsignedIntegerSize uSize) -> auto * {
#if defined(_WIN32)
        return _aligned_alloc(
            OgMacroStaticCast(size_t, uSize), OgMacroAlignOf(OgUnsignedInteger64) * 4
        );
#else
        return aligned_alloc(
            OgMacroAlignOf(OgUnsignedInteger64) * 4, OgMacroStaticCast(size_t, uSize)
        );
#endif
    };

    std::shared_ptr<OgUnsignedByte[]> spbSource(
        OgMacroReinterpretCast(OgUnsignedByte *, lmbAllocator(c_uSourceBufferLength)), lmbdDeleter
    );
    std::shared_ptr<OgUnsignedByte[]> spbDestination(
        OgMacroReinterpretCast(OgUnsignedByte *, lmbAllocator(c_uSourceBufferLength)), lmbdDeleter
    );
    /* NOLINTEND(cppcoreguidelines-*,cert-err33-c) */

    if(spbSource == OgNullptr || spbDestination == OgNullptr)
    {
        exitWithMessage(std::format("No memory."));
    }

    struct OgBsBenckmarkTimer stBmTimer{};
    struct OgBsBenchmarkTimespec stBsTimespec{};
    const struct OgBsMrMemoryUnsafeCopy *rgMemoryUnsafeCopyFunction = OgNullptr;
    OgUnsignedIntegerSize uLength = 0;
    size_t uSize = 0;
    /* NOLINTBEGIN(cert-msc*) */
    std::mt19937_64 rgRandomGenerator(c_iSeed);
    /* NOLINTEND(cert-msc*) */
    OgUnsignedIntegerSize uTimeUsedStringLength = 0, uFunctionNameLength = 0;
    OgUnsignedIntegerSize uIsAlignedStringLength = 0, uAlignOffsetStringLength = 0;
    std::vector<std::string> rgszTimeUsed{}, rgszAlignOffset{};
    std::vector<std::string_view> rgszvFunctionName{}, rgszvIsAligned{};
    std::string szTemp{};
    std::string_view szvTemp{};
    std::span<OgUnsignedByte> spSourceSpan(spbSource.get(), c_uSourceBufferLength);
    std::span<OgUnsignedByte> spDestinationSpan(spbDestination.get(), c_uDestinationBufferLength);
    std::span<OgUnsignedByte> spDestinationSpanWithOffset;
    OgBsMoreMemoryUnsafeCopy(&rgMemoryUnsafeCopyFunction, &uLength);
    std::span<const struct OgBsMrMemoryUnsafeCopy> spMemoryUnsafeCopyFunction(
        rgMemoryUnsafeCopyFunction, uLength
    );
    memset(OgMacroReinterpretCast(OgPVoid, spSourceSpan.data()), 0, spSourceSpan.size());
    memset(OgMacroReinterpretCast(OgPVoid, spDestinationSpan.data()), 0, spDestinationSpan.size());

    for(auto &byte : spSourceSpan)
    {
        byte = OgMacroStaticCast(OgUnsignedByte, rgRandomGenerator());
    }

    rgszTimeUsed.push_back("TIME_USED");
    rgszAlignOffset.push_back("ALIGN_OFFSET");
    rgszvIsAligned.push_back("IS_ALIGNED");
    rgszvFunctionName.push_back("FUNCTION_NAME");
    uTimeUsedStringLength = std::strlen(rgszTimeUsed.at(0).c_str());
    uAlignOffsetStringLength = std::strlen(rgszAlignOffset.at(0).c_str());
    uIsAlignedStringLength = std::strlen(rgszvIsAligned.at(0).data());
    uFunctionNameLength = std::strlen(rgszvFunctionName.at(0).data());
    if(auto err = OgBsBenchmarkTimerCreate(
           &stBmTimer,
           OgMacroStaticCast(
               enum OgBsBenchmarkCreateOptions,
               OgBsBmCOptTimedTargetThread | OgBsBmCOptTimedSubjectOnlyRealTime
           ),
           OgNullptr
       );
        err != OgBsBmExcNone)
    {
        exitWithMessage(std::format("0x{:04x}:{}", (unsigned int)err, "Faild to create timer."));
    }
    if(OgBsBenchmarkTimerStart(&stBmTimer, OgBsBmOpOptSuspendAtStart))
    {
        exitWithMessage("Faild to start timer.");
    }

    for(const auto &stMemoryUnsafeCopy : spMemoryUnsafeCopyFunction)
    {
        for(OgUnsignedInteger8 uOffset = 0; uOffset < OgMacroAlignOf(OgUIntPtr); ++uOffset)
        {
            spDestinationSpanWithOffset = spDestinationSpan.subspan(uOffset);
            uSize = std::min(spDestinationSpanWithOffset.size(), spSourceSpan.size());
            if(auto err = OgBsBenchmarkTimerResume(&stBmTimer, OgBsBmOpOptNone);
                err != OgBsBmExcNone)
            {
                exitWithMessage(
                    std::format("0x{:04x}:{}", (unsigned int)err, "Faild to reset timer.")
                );
            }
            stMemoryUnsafeCopy.fn(
                OgMacroReinterpretCast(OgPVoid, spDestinationSpanWithOffset.data()),
                OgMacroReinterpretCast(OgPVoid, spSourceSpan.data()), uSize
            );
            if(auto err = OgBsBenchmarkTimerSuspend(&stBmTimer, OgBsBmOpOptNone);
                err != OgBsBmExcNone)
            {
                exitWithMessage(
                    std::format("0x{:04x}:{}", (unsigned int)err, "Faild to suspend timer.")
                );
            }

            if(auto err =
                    OgBsBenchmarkTimerGetTotalTime(&stBmTimer, &stBsTimespec, OgBsBmOpOptNone);
                err != OgBsBmExcNone)
            {
                exitWithMessage(
                    std::format("0x{:04x}:{}", (unsigned int)err, "Faild to get total time.")
                );
            }

            if(auto err = OgBsBenchmarkTimerReset(&stBmTimer, OgBsBmOpOptNone);
                err != OgBsBmExcNone)
            {
                exitWithMessage(
                    std::format("0x{:04x}:{}", (unsigned int)err, "Faild to reset timer.")
                );
            }
            if(memcmp(
                   OgMacroReinterpretCast(OgPVoid, spDestinationSpanWithOffset.data()),
                   OgMacroReinterpretCast(OgPVoid, spSourceSpan.data()), uSize
               ) == 0)
            {
                szTemp = std::format(
                    "{:}.{:03}", stBsTimespec.u64Seconds,
                    stBsTimespec.u64Nanoseconds / (1 * 1000 * 1000)
                );
                uTimeUsedStringLength = std::max(
                    uTimeUsedStringLength, OgMacroStaticCast(OgUnsignedIntegerSize, szTemp.size())
                );
                rgszTimeUsed.push_back(std::move(szTemp));

                szTemp = std::format("{:}", uOffset);
                uAlignOffsetStringLength = std::max(
                    uAlignOffsetStringLength,
                    OgMacroStaticCast(OgUnsignedIntegerSize, szTemp.size())
                );
                rgszAlignOffset.push_back(std::move(szTemp));

                szvTemp = stMemoryUnsafeCopy.szName;
                uFunctionNameLength = std::max(
                    uFunctionNameLength, OgMacroStaticCast(OgUnsignedIntegerSize, szvTemp.size())
                );
                rgszvFunctionName.push_back(szvTemp);

                szvTemp = OgMacroBooleanToString((uOffset) != 0);
                uIsAlignedStringLength = std::max(
                    uIsAlignedStringLength, OgMacroStaticCast(OgUnsignedIntegerSize, szvTemp.size())
                );
                rgszvIsAligned.push_back(szvTemp);
            }
            else
            {
                exitWithMessage(
                    std::format(
                        "Function {:} is invalid or benchmark program is invalid.",
                        stMemoryUnsafeCopy.szName
                    )
                );
            }
        }
    }
    if(OgBsBenchmarkTimerStop(&stBmTimer, OgBsBmOpOptNone))
    {
        exitWithMessage("Faild to start timer.");
    }
    if(OgBsBenchmarkTimerDestroy(&stBmTimer))
    {
        exitWithMessage("Faild to start timer.");
    }
    for(size_t uIndex = 0; uIndex < rgszvIsAligned.size(); uIndex++)
    {
        /* NOLINTBEGIN(cppcoreguidelines-*,cert-err33-c) */
        fprintf(
            stdout,
            std::format(
                "|%-{0:}s|%-{1:}s|%-{2:}s|%-{3:}s|\n", uFunctionNameLength, uIsAlignedStringLength,
                uAlignOffsetStringLength, uTimeUsedStringLength
            )
                .data(),
            rgszvFunctionName.at(uIndex).data(), rgszvIsAligned.at(uIndex).data(),
            rgszAlignOffset.at(uIndex).data(), rgszTimeUsed.at(uIndex).data()
        );
        /* NOLINTEND(cppcoreguidelines-*,cert-err33-c) */
    }
}
