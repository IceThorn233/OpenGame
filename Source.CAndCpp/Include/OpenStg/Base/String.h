/**
 * \file OpenStg/Base/String.h
 * \brief String manipulation.
 * \date Beiging 2026-09-06 16:34:21
 * \date Beiging 2026-11-06 16:15:17
 * \anchor IceThorn,ZhengYi0119
 */
#if !defined(OgBaseMacroHeaderTagString)
#define OgBaseMacroHeaderTagString 1
#if !defined(OgBaseMacroHeaderTagBase)
#include <OpenStg/Base/Base.h>
#endif
/* NOLINTBEGIN(cppcoreguidelines-*) */

OgMacroCBlockBegin
/**
 * \enum OgBsStringException
 * Exception of the string manipulating.
 */
enum OgBsStringException
{
    /**
     * \var OgBsStringException OgBsStrExcNone
     * \brief No exception.
     */
    OgBsStrExcNone = 0,
    OgBsStrExcInsufficientBuffer = 0x00000001,
    /**
     * \var OgBsStringException OgBsStrExcInsufficientBuffer.
     * \brief Parameter is null
     */
    OgBsStrExcBufferOverflow = 0x00000001,
    /**
     * \var OgBsStringException OgBsStrExcInvalidParameter
     * \brief Parameter is null
     */
    OgBsStrExcInvalidParameter = 0x00000002,
    /**
     * \var OgBsStringException OgBsStrExcAyachiNene
     * \brief Ciallo～(∠・ω< )⌒★
     */
    OgBsStrExcAyachiNene = 0x0d000721,
    /**
     * \var OgBsStringException OgBsStrExcHomo
     * \brief 啊\~\~/-\\\~\~(恶臭的声音) --会员制餐厅
     */
    OgBsStrExcHomo = 0x00114514,
};

/**
 * \enum OgBsStringManipulationOptions
 * Options of the string manipulation.
 */
enum OgBsStringManipulationOptions
{
    OgBsStrManNone = 0, /**< Default.*/
    /**
     * \var OgBsStringManipulationOptions OgBsStrManFillNullOnFailure
     * if the function fails,the destination string is set to a empty string.(\0)
     */
    OgBsStrManFillNullOnFailure = 0x00000001,
    /**
     * \var OgBsStringManipulationOptions OgBsStrManRestoreOnFailure
     */
    OgBsStrManRestoreOnFailure = 0x00000002,
    /**
     * \var OgBsStringManipulationOptions OgBsStrManAyachiNene
     * \brief Ciallo～(∠・ω< )⌒★
     */
    OgBsStrManAyachiNene = 0x0d000721,
};
/**
 * \brief Returns the length of the given null-terminated byte string,the number of characters in a
 * character array whose first element is pointed to by 'pcsString' up to and not including the
 * first null character.
 *
 * CREDIT:https://en.cppreference.com/c/string/byte/strlen
 * CREDIT SIMD:https://github.com/shines77/strlen_fast.git
 * CREDIT MUSLC:https://git.musl-libc.org/cgit/musl/tree/src/string/strlen.c
 *
 * \anchor IceThorn
 * \param pcsString pointer to the null-terminated byte string to be examined
 * \return Return a value to indicate what went wrong.
 */
OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsStringException OgBsNullTerminatedStringGetLength(
    OgConstantString OgMacroTagRestrict pcsString,
    OgUnsignedIntegerSize *OgMacroTagRestrict const puLength
) OgMacroTagNoException;

/**
 * Appends a string.
 *
 * Appends a copy of the null-terminated byte string pointed to by 'pcsSource' to the end of the
 * null-terminated byte string pointed to by 'psDestination'.
 *
 * \brief Appends a string.
 * \param pcsSource Pointer to the null-terminated byte string to copy from.
 * \param uDestinationLength Maximum number of characters to write,
 * \param psDestination Pointer to the null-terminated byte string to append to.
 * \param ufStringManipulationOptions Options of the manipulation.
 * \return Return a value to indicate what went wrong.
OgMacroGnuAttribute(nothrow) OgMacroMsvcDeclspec(nothrow) OpenGameApi
enum OgBsStringException OgBsNullTerminatedStringAppend(
    OgString psDestination,
    OgUnsignedIntegerSize uDestinationLength,
    OgConstantString pcsSource,
    enum OgBsStringManipulationOptions ufStringManipulationOptions
) OgMacroTagNoException;
 */

/* extern enum OgBsStringException OgBsStringCopy(); */

/*
#if defined OgMacroOptionsEnableUnicode && OgMacroOptionsEnableUnicode
extern OgSignedIntegerSize OgBsUtf8StringGetLength(OgConstantUtf8String pcsStr);
extern OgSignedIntegerSize OgBsUtf8StringGetCharacterCount(OgConstantUtf8String pcsStr);

extern OgSignedIntegerSize OgBsUtf16StringGetLength(OgConstantUtf16String pcsStr);
extern OgSignedIntegerSize OgBsUtf16StringGetCharacterCount(OgConstantUtf16String pcsStr);

extern OgSignedIntegerSize OgBsUtf32StringGetLength(OgConstantUtf32String pcsStr);
extern OgSignedIntegerSize OgBsUtf32StringGetCharacterCount(OgConstantUtf32String pcsStr);
#endif
*/

OgMacroCBlockEnd
/* NOLINTEND(cppcoreguidelines-*) */
#endif
