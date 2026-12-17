include(CheckLinkerFlag)

if(${__IS_CLANG})
    set(CMAKE_C_CLANG_TIDY clang-tidy)
    set(CMAKE_CXX_CLANG_TIDY clang-tidy)
endif()

cmake_host_system_information(RESULT __parallel QUERY NUMBER_OF_LOGICAL_CORES)
set(CMAKE_BUILD_PARALLEL_LEVEL ${__parallel})
message(STATUS "parallel:${__parallel}")

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/$<IF:$<CONFIG:Release>,Release,Debug>"
)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/$<IF:$<CONFIG:Release>,Release,Debug>"
)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY
    "${CMAKE_BINARY_DIR}/$<IF:$<CONFIG:Release>,Release,Debug>"
)
set(CMAKE_COMPILE_PDB_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/Debug")

if(CMAKE_SYSTEM_NAME MATCHES [=[^(CYGWIN|MSYS|Windows|WindowsPhone)$]=])
    check_linker_flag(C "LINKER:--pdb,pdbtest.pdb" __support_pdb)
    check_linker_flag(C "LINKER:--output-def,deftest.def" __support_def)
    if(NOT __support_def AND EnableGenerateMicrosoftImplib)
        set(EnableGenerateMicrosoftImplib FALSE)
        message(WARNING "Linker donot support generating def file.")
    endif()
else()
    set(__support_def FALSE)
    set(__support_pdb FALSE)
endif()

if(CMAKE_SYSTEM_NAME MATCHES [=[^(CYGWIN|MSYS|Windows|WindowsPhone)$]=]
   AND CMAKE_SYSTEM_PROCESSOR MATCHES [=[^(i[3456]86|x86_64|AMD64|[Xx]86)$]=]
)
    check_linker_flag(C "LINKER:--add-stdcall-alias" __support_stdcall_alias)
    check_linker_flag(C "LINKER:--kill-at" __support_kill_at)
    check_linker_flag(C "LINKER:--enable-stdcall-fixup" __support_stdcall_fixup)

    if(NOT __support_pdb AND EnableMicrosoftProgramDatabase)
        set(EnableMicrosoftProgramDatabase FALSE)
        message(WARNING "Linker donot support pdb.")
    endif()

    if(NOT __support_kill_at OR NOT __support_stdcall_alias)
        message(
            WARNING
                [=[Functions that use the stdcall calling convention have the "@n" suffix.]=]
        )
    endif()
else()
    set(__support_stdcall_alias FALSE)
    set(__support_stdcall_fixup FALSE)
    set(__support_kill_at FALSE)
endif()

function(Generate_Microsoft_Pdb __target)
    set(__is_mingw FALSE)
    set(__pdb
        $<GENEX_EVAL:$<TARGET_PROPERTY:COMPILE_PDB_OUTPUT_DIRECTORY>>/$<TARGET_FILE_PREFIX:${__target}>$<TARGET_PROPERTY:NAME>.pdb
    )
    if(__support_pdb AND EnableMicrosoftProgramDatabase)
        target_compile_options(
            "${__target}" PRIVATE $<$<CONFIG:Debug>:-g;-gcodeview>
        )
        target_link_options(
            "${__target}" PRIVATE $<$<CONFIG:Debug>:-g;-Wl,--pdb=${__pdb}>
        )
        if(__support_stdcall_alias AND __support_stdcall_fixup)
            target_link_options(
                "${__target}"
                PRIVATE -Wl,--add-stdcall-alias,--enable-stdcall-fixup
            )
        elseif(__support_kill_at AND __support_stdcall_fixup)
            target_link_options(
                "${__target}" PRIVATE -Wl,--kill-at,--enable-stdcall-fixup
            )
        else()
        endif()
    endif()
endfunction()

function(Generate_Microsoft_ImportLib __target)
    if(__support_def AND EnableGenerateMicrosoftImplib)
        set(__def_output
            "$<GENEX_EVAL:$<TARGET_PROPERTY:LIBRARY_OUTPUT_DIRECTORY>>/$<TARGET_FILE_PREFIX:${__target}>$<TARGET_FILE_BASE_NAME:${__target}>.def"
        )
        target_link_options(
            "${__target}" PRIVATE "-Wl,--output-def=${__def_output}"
        )
        get_target_property(__type "${__target}" TYPE)

        if(__type MATCHES [=[^(SHARED_LIBRARY|MODULE_LIBRARY)$]=])
            if("${CMAKE_DLLTOOL}" STREQUAL "")
                set(CMAKE_DLLTOOL llvm-dlltool)
            endif()
            add_custom_command(
                TARGET "${__target}"
                POST_BUILD
                WORKING_DIRECTORY
                    $<GENEX_EVAL:$<TARGET_PROPERTY:RUNTIME_OUTPUT_DIRECTORY>>
                COMMAND
                    "${CMAKE_DLLTOOL}"
                    -d
                    "${__def_output}"
                    -D
                    $<TARGET_FILE_NAME:${__target}>
                    -l
                    $<TARGET_LINKER_FILE_PREFIX:${__target}>$<TARGET_LINKER_FILE_BASE_NAME:${__target}>.lib
                    -k
            )
        endif()
    endif()
endfunction()
