cmake_minimum_required(VERSION 3.28)
include(CMakeDependentOption)
include(TestBigEndian)

if("${CMAKE_SOURCE_DIR}" STREQUAL "${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "请务必别在源代码构建捏，亲。")
endif()

project(OpenGame VERSION 0.1.0)
option(EnableLibdwarf "Use libdwarf to get debug information." TRUE)
option(EnableUnicode "支持UTF系列编码" TRUE)
option(EnableSseAndSse2 "支持 MMX、SSE 和 SSE2 内建函数及代码生成" TRUE)
option(EnableSse42 "支持 SSE4.2 内建函数及代码生成" TRUE)
option(EnableAvx "支持 AVX 内建函数及代码生成" FALSE)
option(EnablePrecompilationHeaders "启用预编译头文件" TRUE)
option(EnableClient "编译并生成客户端" FALSE)
option(
    EnableNonstandardFixedWidthIntegerTypes
    "<stdint.h> in C99 standard (ISO/IEC 9899:1999) is optional."
    FALSE
)
option(EnableUnitTest "启用单元测试。" TRUE)
option(EnableAnalyzer "启用静态检测" FALSE)
option(EnableCpp2xModules "启用标准C++模块" FALSE)
option(EnableBenchmark "启用测速" FALSE)
option(
    EnableGenerateMicrosoftProgramDatabase
    "Use pdb as debug database."
    FALSE
)
option(EnableGenerateMicrosoftImplib "Generate .lib file for msvc." TRUE)

find_package(PkgConfig QUIET)
if(EnableLibdwarf)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.1)
        cmake_pkg_config(IMPORT libdwarf REQUIRED NAME "Libdwarf")
    elseif(PkgConfig_FOUND)
        pkg_check_modules(Libdwarf QUIET REQUIRED IMPORTED_TARGET "libdwarf")
    else()
        message(FATAL_ERROR "Libdwarf not found.")
    endif()
endif()

if(EnableUnicode)
    if(WIN32)
        find_package(ICU REQUIRED COMPONENTS dt in io uc)
    else()
        find_package(ICU REQUIRED COMPONENTS data i18n io uc)
    endif()
endif()

if(LoaderArchitecture AND NOT (LoaderArchitecture STREQUAL "Auto"))
    if(NOT (LoaderArchitecture MATCHES [=[^(MicrokernelLike|OneProcess)$]=]))
        message(
            FATAL_ERROR
                "Invalid value '${LoaderArchitecture}' for 'LoaderArchitecture'."
        )
    endif()
else()
    if(CMAKE_SYSTEM_NAME MATCHES [=[^(CYGWIN|MSYS|Windows|WindowsPhone)$]=])
        set(LoaderArchitecture OneProcess)
    else()
        set(LoaderArchitecture MicrokernelLike)
    endif()
endif()
if(ThreadLibrary AND NOT (ThreadLibrary STREQUAL "Auto"))
    if(NOT (ThreadLibrary MATCHES [=[^(C11Threads|Pthread|McfGThread)$]=]))
        message(
            FATAL_ERROR "Invalid value '${ThreadLibrary}' for 'ThreadLibrary'"
        )
    endif()
    if(ThreadLibrary STREQUAL "McfGThread")
        if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.1)
            cmake_pkg_config(IMPORT mcfgthread REQUIRED NAME "McfGThread")
        elseif(PkgConfig_FOUND)
            pkg_check_modules(
                McfGThread
                REQUIRED
                QUIET
                IMPORTED_TARGET "mcfgthread"
            )
        endif()
    elseif(ThreadLibrary STREQUAL "Pthread")
        find_package(Threads REQUIRED)
    elseif(ThreadLibrary STREQUAL "C11Threads")
    else()
        message(
            FATAL_ERROR "Invalid value '${ThreadLibrary}' for 'ThreadLibrary'."
        )
    endif()
else()
    find_package(Threads)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.1)
        cmake_pkg_config(IMPORT mcfgthread QUIET NAME "McfGThread")
    elseif(PkgConfig_FOUND)
        pkg_check_modules(
            McfGThread
            QUIET
            REQUIRED
            IMPORTED_TARGET "mcfgthread"
        )
    endif()
    if(McfGThread_FOUND)
        set(ThreadLibrary McfGThread)
    elseif(Threads_FOUND)
        set(ThreadLibrary Pthread)
    else()
        set(ThreadLibrary C11Threads)
    endif()
endif()
if(CMAKE_SYSTEM_PROCESSOR MATCHES [=[^(i[3456]86|x86_64|X86|AMD64)$]=])
    if(EnableSseAndSse2)
        set(EnableSseAndSse2 TRUE)
    else()
        set(EnableSseAndSse2 FALSE)
    endif()
    if(EnableSse42)
        set(EnableSse42 TRUE)
    else()
        set(EnableSse42 FALSE)
    endif()
    if(EnableAvx)
        set(EnableAvx TRUE)
    else()
        set(EnableAvx FALSE)
    endif()
else()
    set(EnableSseAndSse2 FALSE)
    set(EnableSse42 FALSE)
    set(EnableAvx FALSE)
endif()

if(CMAKE_SYSTEM_NAME MATCHES [=[^(CYGWIN|MSYS|Windows|WindowsPhone)$]=])
    if(EnablePrecompilationHeaders)
        set(EnablePrecompilationHeaders TRUE)
    endif()
    if(EnableGenerateMicrosoftImplib)
        set(EnableGenerateMicrosoftImplib TRUE)
    endif()
else()
    set(EnablePrecompilationHeaders FALSE)
    set(EnableGenerateMicrosoftImplib FALSE)
endif()

set(IsBigEndian FALSE)
test_big_endian(IsBigEndian)

set(MSVCCompilerFrontendC
    "$<OR:$<C_COMPILER_ID:MSVC>,$<AND:$<C_COMPILER_ID:Clang>,$<STREQUAL:${CMAKE_C_COMPILER_FRONTEND_VARIANT},MSVC>>>"
)
set(MSVCCompilerFrontendCpp
    "$<OR:$<CXX_COMPILER_ID:MSVC>,$<AND:$<CXX_COMPILER_ID:Clang>,$<STREQUAL:${CMAKE_CXX_COMPILER_FRONTEND_VARIANT},MSVC>>>"
)
set(MSVCCompilerFrontend
    "$<OR:$<AND:${MSVCCompilerFrontendC},$<COMPILE_LANGUAGE:C>>,$<AND:${MSVCCompilerFrontendCpp},$<COMPILE_LANGUAGE:CXX>>>"
)
set(GnuAndClangGe
    [=[$<OR:$<AND:$<C_COMPILER_ID:GNU,Clnag>,$<COMPILE_LANGUAGE:C>>,$<AND:$<CXX_COMPILER_ID:GNU,Clang>,$<COMPILE_LANGUAGE:CXX>>>]=]
)
set(ClangGe
    [=[$<OR:$<AND:$<C_COMPILER_ID:Clnag>,$<COMPILE_LANGUAGE:C>>,$<AND:$<CXX_COMPILER_ID:Clang>,$<COMPILE_LANGUAGE:CXX>>>]=]
)
set(GnuGe
    [=[$<OR:$<AND:$<C_COMPILER_ID:GNU>,$<COMPILE_LANGUAGE:C>>,$<AND:$<CXX_COMPILER_ID:GNU>,$<COMPILE_LANGUAGE:CXX>>>]=]
)
include(Source.BuildScripts/CMake/SetGlobalProperties.cmake)

message(STATUS "Configuration option:")
message(STATUS "\tEnableLibdwarf=${EnableLibdwarf}")
message(STATUS "\tEnableUnicode=${EnableUnicode}")
message(STATUS "\tLoaderArchitecture=${LoaderArchitecture}")
message(STATUS "\tThreadLibrary=${ThreadLibrary}")
message(STATUS "\tEnableSseAndSse2=${EnableSseAndSse2}")
message(STATUS "\tEnableSse42=${EnableSse42}")
message(STATUS "\tEnableAvx=${EnableAvx}")
message(STATUS "\tIsBigEndian=${IsBigEndian}")
message(STATUS "\tEnableUnitTest=${EnableUnitTest}")
message(STATUS "\tEnableAnalyzer=${EnableAnalyzer}")
message(STATUS "\tEnableBenchmark=${EnableBenchmark}")
message(STATUS "\tEnableCpp2xModules=${EnableCpp2xModules}")
message(STATUS "\tEnablePrecompilationHeaders=${EnablePrecompilationHeaders}")
message(
    STATUS "\tEnableMicrosoftProgramDatabase=${EnableMicrosoftProgramDatabase}"
)
message(
    STATUS "\tEnableGenerateMicrosoftImplib=${EnableGenerateMicrosoftImplib}"
)

add_library(OpenStgBase SHARED)
target_sources(
    OpenStgBase
    PRIVATE
        Source.CAndCpp/OpenStgBase/String/NullTerminatedString/GetLength.c
        Source.CAndCpp/OpenStgBase/String/NullTerminatedString/GetLength.Simple.c
        Source.CAndCpp/OpenStgBase/String/NullTerminatedString/GetLength.MuslLibC.c
        Source.CAndCpp/OpenStgBase/String/NullTerminatedString/GetLength.SystemLibC.c
        Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.c
        Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.Simple.c
        Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.MuslLibC.c
        Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.SystemLibC.c
        # Source.CAndCpp/OpenStgBase/Benchmark/Timer.c
        Source.CAndCpp/OpenStgBase/Benchmark/Timer.c
        Source.CAndCpp/OpenStgBase/Benchmark/Timer.Posix.Clock.c
        # Source.CAndCpp/OpenStgBase/Benchmark/Timer.Posix.Times.c
        $<$<BOOL:${EnableSseAndSse2}>:Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.SIMD.X86_64.SseAndSse2.c>
        $<$<BOOL:${EnableAvx}>:Source.CAndCpp/OpenStgBase/Momery/MemoryCopy.SIMD.X86_64.Avx.c>
)
if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.23)
    target_sources(
        OpenStgBase
        PUBLIC
        FILE_SET HEADERS
            FILES
                Source.CAndCpp/Include/OpenStg/Base/Base.h
                Source.CAndCpp/Include/OpenStg/Base/String.h
                Source.CAndCpp/Include/OpenStg/Base/Memory.h
                Source.CAndCpp/Include/OpenStg/Base/More/Memory.h
    )
endif()
if(EnablePrecompilationHeaders)
    target_precompile_headers(
        OpenStgBase
        PRIVATE
            $<BUILD_INTERFACE:<OpenStg/Base/Base.h$<ANGLE-R>>
            $<BUILD_INTERFACE:<OpenStg/Base/Memory.h$<ANGLE-R>>
            $<BUILD_INTERFACE:<OpenStg/Base/String.h$<ANGLE-R>>
            $<BUILD_INTERFACE:<OpenStg/Base/Benchmark.h$<ANGLE-R>>
    )
endif()
target_include_directories(OpenStgBase SYSTEM PUBLIC Source.CAndCpp/Include)
target_compile_definitions(
    OpenStgBase
    PRIVATE
        "OgMacroOptionsEnablePrecompilationHeader=$<BOOL:${EnablePrecompilationHeaders}>"
        "OgMacroOptionsEnableSseAndSse2=$<BOOL:${EnableSseAndSse2}>"
        "OgMacroOptionsEnableSse42=$<BOOL:${EnableSse42}>"
        "OgMacroOptionsEnableAvx=$<BOOL:${EnableAvx}>"
        "OgMacroOptionsIsBigEndian=$<BOOL:${IsBigEndian}>"
        "OgMacroOptionsIsLittleEndian=$<NOT:$<BOOL:${IsBigEndian}>>"
        "OgMacroOptionsCompileSource=$<BOOL:TRUE>"
    PUBLIC
        "$<$<CONFIG:Debug>:_DEBUG=0;DEBUG=1>"
        "$<$<AND:$<PLATFORM_ID:Windows>>:_CRT_SECURE_DEPRECATE_MEMORY>"
        "$<$<AND:$<PLATFORM_ID:Windows>>:_CRT_SECURE_NO_WARNINGS>"
        "$<$<AND:$<PLATFORM_ID:Windows>>:_CRT_NONSTDC_NO_WARNINGS>"
        "OgMacroOptionsEnableLibdwarfComponent=$<BOOL:${EnableLibdwarf}>"
        "OgMacroOptionsEnableUnicode=$<BOOL:${EnableUnicode}>"
        "OgMacroOptionsLoaderArchitecture=\"${LoaderArchitecture}\""
        "OgMacroOptionsLoaderArchitectureIsMicrokernelLike=$<BOOL:$<STREQUAL:${LoaderArchitecture},MicrokernelLike>>"
        "OgMacroOptionsLoaderArchitectureIsOneProcess=$<BOOL:$<STREQUAL:${LoaderArchitecture},OneProcess>>"
        "OgMacroOptionsThreadLibrary=\"${ThreadLibrary}\""
        "OgMacroOptionsThreadLibraryIsC11Threads=$<BOOL:$<STREQUAL:${ThreadLibrary},C11Threads>>"
        "OgMacroOptionsThreadLibraryIsPthread=$<BOOL:$<STREQUAL:${ThreadLibrary},Pthread>>"
        "OgMacroOptionsThreadLibraryIsMcfGThread=$<BOOL:$<STREQUAL:${ThreadLibrary},McfGThread>>"
        "OgMacroOptionsEnableNonstandardFixedWidthIntegerTypes=$<BOOL:${EnableNonstandardFixedWidthIntegerTypes}>"
)
target_compile_options(
    OpenStgBase
    PRIVATE
        "$<$<AND:${MSVCCompilerFrontend},$<BOOL:${EnableSseAndSse2}>>:/ARCH:SSE;/ARCH:SSE2>"
        "$<$<AND:${MSVCCompilerFrontend},$<BOOL:${EnableSse42}>>:/ARCH:SSE4.2>"
        "$<$<AND:${MSVCCompilerFrontend},$<BOOL:${EnableAvx}>>:/ARCH:AVX>"
        "$<$<AND:${MSVCCompilerFrontendCpp},$<COMPILE_LANGUAGE:CXX>>:/Zc:__cplusplus>"
        "$<$<AND:${MSVCCompilerFrontendC},$<COMPILE_LANGUAGE:C>>:/Zc:__STDC__>"
        "$<$<AND:${MSVCCompilerFrontend}>:/SOURCE-CHARSET:utf-8;/EXECUTION-CHARSET:utf-8>"
        "$<$<AND:${MSVCCompilerFrontend}>:/W4>"
        "$<$<AND:${GnuAndClangGe},$<BOOL:${EnableSseAndSse2}>>:-msse;-msse2>"
        "$<$<AND:${GnuAndClangGe},$<BOOL:${EnableSse42}>>:-msse4.2>"
        "$<$<AND:${GnuAndClangGe},$<BOOL:${EnableAvx}>>:-mavx>"
        "$<$<AND:${GnuAndClangGe}>:-fstrict-aliasing;-Wall;-Wextra;-Wfloat-equal;-Wformat>"
        #[[ GNU COMPILER COLLECTION ]]
        "$<${GnuGe}:
            -fexec-charset=UTF-8;
            -finput-charset=UTF-8;
            -fms-extensions;
            -Wpedantic;
            -Wcast-align;
            -Wno-unused-parameter;
            -Wstring-compare;
            -Wconversion;
            -Waddress;
            -Wstrict-overflow>"
        #[=[ CPP COMPILING OPTIONS ]=]
        "$<$<AND:$<CXX_COMPILER_ID:GNU>,$<COMPILE_LANGUAGE:CXX>>:
            -Wregister;
            -fmodules;
            -fmodule-header;
            --compile-std-module>"
        #[=[ ANALYZER ]=]
        "$<$<AND:${GnuGe},$<BOOL:${EnableAnalyzer}>>:
            -fanalyzer;
            -Wanalyzer-allocation-size;
            -Wanalyzer-use-after-free;
            -Wanalyzer-null-dereference>"
        #[[ LLVM COMPILER ]]
        "$<${ClangGe}:
            -fms-extensions;
            -Wregister;
            -Wpedantic;
            -Wconversion;
            -Wcast-align;
            -Wno-unused-parameter;
            -Wno-unused-function;
            -Wtautological-pointer-compare;
            -Wlifetime-safety-all>"
        #[=[ CPP COMPILING OPTIONS ]=]
        "$<$<AND:$<CXX_COMPILER_ID:Clang>,$<COMPILE_LANGUAGE:CXX>>:
            -Wno-reserved-identifier;
            -Wno-reserved-module-identifier;
            -fmodules;
            -fcxx-modules;
            -fmodules-driver;
            -fbuiltin-module-map;
            -fparse-all-comments>"
        #[=[ ANALYZER ]=]
        "$<$<AND:${ClangGe},$<BOOL:${EnableAnalyzer}>>:
            -fanalyzer>"
)
set_target_properties(
    OpenStgBase
    PROPERTIES
        C_STANDARD
        11
        C_STANDARD_REQUIRED
        TRUE
        C_EXTENSIONS
        TRUE
        POSITION_INDEPENDENT_CODE
        TRUE
)
target_link_libraries(
    OpenStgBase
    PUBLIC
        $<TARGET_NAME_IF_EXISTS:PkgConfig::Libdwarf>
        $<$<STREQUAL:${ThreadLibrary},McfGThread>:PkgConfig::McfGThread>
        $<$<STREQUAL:${ThreadLibrary},Pthread>:Threads::Threads>
        $<TARGET_NAME_IF_EXISTS:ICU::data>
        $<TARGET_NAME_IF_EXISTS:ICU::dt>
        $<TARGET_NAME_IF_EXISTS:ICU::i18n>
        $<TARGET_NAME_IF_EXISTS:ICU::in>
        $<TARGET_NAME_IF_EXISTS:ICU::io>
        $<TARGET_NAME_IF_EXISTS:ICU::uc>
        # $<$<PLATFORM_ID:Windows,MSYS,WindowsPhone,WindowsStore>:winmm>
)
target_link_options(
    OpenStgBase
    BEFORE
    PRIVATE
        $<$<AND:$<C_COMPILER_ID:Clang,GNU>,$<NOT:$<PLATFORM_ID:Windows,MSYS,WindowsPhone,WindowsStore>>>:-rdynamic>
)
Generate_Microsoft_Pdb(OpenStgBase)
Generate_Microsoft_ImportLib(OpenStgBase)

if(EnableClient OR EnableBenchmark)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.1)
        cmake_pkg_config(IMPORT popt REQUIRED QUIET NAME "LibPopt")
    else()
        pkg_check_modules(LibPopt REQUIRED IMPORTED_TARGET "popt")
    endif()
endif()

if(EnableUnitTest)
    find_package(Catch2 3 REQUIRED)
    include(CTest)
    include(Catch)
    add_executable(UnitTest)
    target_link_libraries(UnitTest PRIVATE OpenStgBase Catch2::Catch2WithMain)
    set_target_properties(
        UnitTest
        PROPERTIES
            CXX_STANDARD
            20
            CXX_STANDARD_REQUIRED
            TRUE
            CXX_EXTENSIONS
            TRUE
    )
    target_sources(
        UnitTest
        PRIVATE
            Source.CAndCpp/OpenStgBase/UnitTest/Memory/MemoryCopy.UnitTest.cpp
            Source.CAndCpp/OpenStgBase/UnitTest/NullTerminatedString/GetLength.UnitTest.cpp
    )
    catch_discover_tests(UnitTest)
endif()
if(EnableBenchmark)
    add_executable(Benchmark)
    target_link_libraries(Benchmark PRIVATE OpenStgBase PkgConfig::LibPopt)
    set_target_properties(
        Benchmark
        PROPERTIES
            C_STANDARD
            11
            C_STANDARD_REQUIRED
            TRUE
            CXX_STANDARD
            23
            CXX_STANDARD_REQUIRED
            TRUE
            CXX_EXTENSIONS
            TRUE
    )
    target_sources(
        Benchmark
        PRIVATE
            Source.CAndCpp/Benchmark/Main.cpp
            Source.CAndCpp/OpenStgBase/UnitTest/Memory/MemoryCopy.Benchmark.cpp
    )
endif()
if(EnableClient)
    add_executable(OpenStgClient)
    target_link_libraries(OpenStgClient PRIVATE OpenStgBase PkgConfig::LibPopt)
endif()
# 定义资源文件路径
set(RESOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Rsesources")
