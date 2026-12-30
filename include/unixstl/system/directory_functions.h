/* /////////////////////////////////////////////////////////////////////////
 * File:    unixstl/system/directory_functions.h
 *
 * Purpose: Directory functions.
 *
 * Created: 1st October 2016
 * Updated: 31st December 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 2016-2019, Matthew Wilson and Synesis Software
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * - Redistributions of source code must retain the above copyright notice,
 *   this list of conditions and the following disclaimer.
 * - Redistributions in binary form must reproduce the above copyright
 *   notice, this list of conditions and the following disclaimer in the
 *   documentation and/or other materials provided with the distribution.
 * - Neither the name(s) of Matthew Wilson and Synesis Information Systems
 *   nor the names of any contributors may be used to endorse or promote
 *   products derived from this software without specific prior written
 *   permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * ////////////////////////////////////////////////////////////////////// */


/** \file unixstl/system/directory_functions.h
 *
 * \brief [C++] Directory functions
 *   (\ref group__library__System "System" Library).
 */

#ifndef UNIXSTL_INCL_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS
#define UNIXSTL_INCL_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define UNIXSTL_VER_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS_MAJOR     1
# define UNIXSTL_VER_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS_MINOR     1
# define UNIXSTL_VER_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS_REVISION  4
# define UNIXSTL_VER_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS_EDIT      33
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#ifndef UNIXSTL_INCL_UNIXSTL_H_UNIXSTL
# include <unixstl/unixstl.h>
#endif /* !UNIXSTL_INCL_UNIXSTL_H_UNIXSTL */
#ifdef STLSOFT_TRACE_INCLUDE
# pragma message(__FILE__)
#endif /* STLSOFT_TRACE_INCLUDE */

#ifndef STLSOFT_INCL_STLSOFT_MEMORY_H_AUTO_BUFFER
# include <stlsoft/memory/auto_buffer.h>
#endif /* !STLSOFT_INCL_STLSOFT_MEMORY_H_AUTO_BUFFER */
#ifndef STLSOFT_INCL_STLSOFT_STRING_H_COPY_FUNCTIONS
# include <stlsoft/string/copy_functions.h>
#endif /* !STLSOFT_INCL_STLSOFT_STRING_H_COPY_FUNCTIONS */
#ifndef STLSOFT_INCL_STLSOFT_STRING_ENCODING_H_MBSTOWCS
# include <stlsoft/string/encoding/mbstowcs.h>
#endif /* !STLSOFT_INCL_STLSOFT_STRING_ENCODING_H_MBSTOWCS */

#ifndef STLSOFT_INCL_H_ERRNO
# define STLSOFT_INCL_H_ERRNO
# include <errno.h>
#endif /* !STLSOFT_INCL_H_ERRNO */
#ifndef STLSOFT_INCL_H_WCHAR
# define STLSOFT_INCL_H_WCHAR
# include <wchar.h>
#endif /* !STLSOFT_INCL_H_WCHAR */

#ifndef STLSOFT_INCL_STLSOFT_API_external_h_string
# include <stlsoft/api/external/string.h>
#endif /* !STLSOFT_INCL_STLSOFT_API_external_h_string */

#ifdef _WIN32
# include <windows.h>
#endif /* _WIN32 */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#if !defined(UNIXSTL_NO_NAMESPACE) && \
    !defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
# if defined(STLSOFT_NO_NAMESPACE)
/* There is no stlsoft namespace, so must define ::unixstl */
namespace unixstl
{
# else
/* Define stlsoft::unixstl_project */
namespace stlsoft
{
namespace unixstl_project
{
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !UNIXSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * helpers functions
 */

#ifdef _WIN32

# include <stlsoft/internal/warnings/push/suppress_deprecation_.h>

/** \pre NULL != ev
 */
STLSOFT_INLINE
char*
unixstl_C_get_home_directory_invoke_getenv_a_(
    char const* ev
)
{
    static char const s_szHomeUnique[] = "HOME_A4029A4F_7199_4181_8CC3_96ED2B319FE3";

    char* r = STLSOFT_NS_GLOBAL(getenv)(ev);

    STLSOFT_ASSERT(NULL != ev);

    if (NULL == r &&
        0 == STLSOFT_API_EXTERNAL_string_stricmp("HOME", ev))
    {
        /* See if the synthetic home is present */

        r = STLSOFT_NS_GLOBAL(getenv)(s_szHomeUnique);

        if (NULL != r)
        {
            return r;
        }
        else
        {
            /* (Attempt to) synthesise the HOME directory */

            char const* const   homeDrive   =   STLSOFT_NS_GLOBAL(getenv)("HOMEDRIVE");
            char const* const   homePath    =   STLSOFT_NS_GLOBAL(getenv)("HOMEPATH");

            if (NULL != homeDrive &&
                NULL != homePath)
            {
                us_size_t const cchHomeUnique   =   STLSOFT_NUM_ELEMENTS(s_szHomeUnique) - 1;
                us_size_t const cchHomeDrive    =   STLSOFT_NS_GLOBAL(strlen)(homeDrive);
                us_size_t const cchHomePath     =   STLSOFT_NS_GLOBAL(strlen)(homePath);
                us_size_t const cchTotal        =   cchHomeUnique + 1 + cchHomeDrive + cchHomePath;

                STLSOFT_C_AUTO_BUFFER_DECLARE(char, 100, buff);

                STLSOFT_C_AUTO_BUFFER_INITIALISE_FROM_INTERNAL(buff);

                if (0 != STLSOFT_C_AUTO_BUFFER_RESIZE(buff, 1 + cchTotal))
                {
                    errno = ENOMEM;

                    return 0;
                }
                else
                {
                    char*       p   =   buff.ptr;
                    us_size_t   s   =   buff.size;
                    us_size_t   n;

                    n = stlsoft_C_string_copy_a(p, s, s_szHomeUnique, cchHomeUnique);
                    p += n;
                    s -= n;

                    *p++ = '=';
                    --s;

                    n = stlsoft_C_string_copy_a(p, s, homeDrive, cchHomeDrive);
                    p += n;
                    s -= n;

                    n = stlsoft_C_string_copy_a(p, s, homePath, cchHomePath);
                    p += n;
                    s -= n;

                    STLSOFT_NS_GLOBAL(putenv)(buff.ptr);

                    STLSOFT_C_AUTO_BUFFER_FREE(buff);

                    r = STLSOFT_NS_GLOBAL(getenv)(s_szHomeUnique);
                }
            }
        }
    }

    return r;
}

# include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>
#else

# define unixstl_C_get_home_directory_invoke_getenv_a_      STLSOFT_NS_GLOBAL(getenv)
#endif


/* /////////////////////////////////////////////////////////////////////////
 * API functions
 */

/** \brief Obtains the current user's home directory (multibyte).
 *
 * \ingroup group__library__System
 *
 * \param buffer Destination buffer. May be \c NULL only when \c cchBuffer
 *   is 0;
 * \param cchBuffer Number of characters available in \c buffer, including
 *   space for a terminating NUL;
 *
 * \return If \c cchBuffer is 0, the number of characters required,
 *   including the terminating NUL. If \c cchBuffer is non-zero and
 *   \c buffer is large enough for the path and a terminating NUL, the
 *   length of the path excluding the NUL. If \c cchBuffer is non-zero but
 *   insufficient, a truncated result is written as described below. Returns
 *   0 if \c HOME cannot be obtained.
 *
 * \pre 0 == cchBuffer || NULL != buffer
 *
 * \note Reads \c HOME via \c getenv(). On Windows / UNIXem, if \c HOME is
 *   absent, synthesises it from \c HOMEDRIVE and \c HOMEPATH when both are
 *   present.
 *
 * \note When \c cchBuffer is non-zero but less than the required size, the
 *   copy does not return that required size. If \c cchBuffer is at least 2,
 *   at most \c cchBuffer - 1 path characters are written, a terminating NUL
 *   is placed in the last slot, and \c cchBuffer - 1 is returned. If
 *   \c cchBuffer is 1, nothing is written, \c buffer is left unchanged, and
 *   0 is returned, so the return value alone does not distinguish that case
 *   from failure to obtain \c HOME. Hence, the recommended use-cases are
 *   either:
 * - call with \c cchBuffer of 0, allocate the returned size, then call
 *   again with a sufficient buffer; or
 * - if calling once with a buffer that is likely to be sufficient, treat
 *   the write as complete only when the returned value is smaller than
 *   \c cchBuffer - 1. If the returned value is \c cchBuffer - 1, grow the
 *   allocation and call and check again.
 *
 * \sa unixstl_C_get_home_directory_w
 * \sa get_home_directory
 */
STLSOFT_INLINE
us_size_t
unixstl_C_get_home_directory_a(
    us_char_a_t buffer[]
,   us_size_t   cchBuffer
)
{
    UNIXSTL_ASSERT(0 == cchBuffer || NULL != buffer);

    us_char_a_t const* const home = unixstl_C_get_home_directory_invoke_getenv_a_("HOME");

    if (NULL == home)
    {
        return 0;
    }
    else
    {
        us_size_t const cchHome = STLSOFT_NS_GLOBAL(strlen)(home);

        if (0 == cchBuffer)
        {
            return cchHome + 1;
        }

        return stlsoft_C_string_copy_with_nul_a(buffer, cchBuffer, home, cchHome);
    }
}

/** \brief Obtains the current user's home directory (wide).
 *
 * \ingroup group__library__System
 *
 * \param buffer Destination buffer. May be \c NULL only when \c cchBuffer
 *   is 0;
 * \param cchBuffer Number of characters available in \c buffer, including
 *   space for a terminating NUL;
 *
 * \return If \c cchBuffer is 0, the number of characters required,
 *   including the terminating NUL. If \c cchBuffer is non-zero and
 *   \c buffer is large enough for the converted path and a terminating NUL,
 *   the length of the path excluding the NUL. If \c cchBuffer is non-zero
 *   but insufficient, a truncated result is written as described below.
 *   Returns 0 if \c HOME cannot be obtained or cannot be converted with the
 *   locale multibyte encoding.
 *
 * \pre 0 == cchBuffer || NULL != buffer
 *
 * \note Reads \c HOME via \c getenv() and converts with
 *   \c stlsoft_C_mbstowcs() using the locale multibyte encoding. On Windows
 *   / UNIXem, if \c HOME is absent, synthesises it from \c HOMEDRIVE and
 *   \c HOMEPATH when both are present.
 *
 * \note When \c cchBuffer is non-zero but less than or equal to the
 *   converted path length, as many converted characters as will fit are
 *   written, a terminating NUL is placed in the last slot, and
 *   \c cchBuffer - 1 is returned. That required size is not returned. The
 *   last-slot NUL is written even when \c cchBuffer is 1, in which case the
 *   return is 0. Hence, the recommended use-cases are either:
 * - call with \c cchBuffer of 0, allocate the returned size, then call
 *   again with a sufficient buffer; or
 * - if calling once with a buffer that is likely to be sufficient, treat
 *   the write as complete only when the returned value is smaller than
 *   \c cchBuffer - 1. If the returned value is \c cchBuffer - 1, grow the
 *   allocation and call and check again.
 *
 * \sa unixstl_C_get_home_directory_a
 * \sa get_home_directory
 */
STLSOFT_INLINE
us_size_t
unixstl_C_get_home_directory_w(
    us_char_w_t buffer[]
,   us_size_t   cchBuffer
)
{
    UNIXSTL_ASSERT(0 == cchBuffer || NULL != buffer);

    us_char_a_t const* const home = unixstl_C_get_home_directory_invoke_getenv_a_("HOME");

    if (NULL == home)
    {
        return 0;
    }
    else
    {
        size_t const cchHome = stlsoft_C_mbstowcs(NULL, 0, home, 0);

        if ((size_t)-1 == cchHome)
        {
            return 0;
        }

        if (0 == cchBuffer)
        {
            return cchHome + 1;
        }

        {
            size_t const n = stlsoft_C_mbstowcs(buffer, cchBuffer, home, cchHome + 1);

            if ((size_t)-1 == n)
            {
                return 0;
            }

            if (cchHome < cchBuffer)
            {
                return n;
            }

            /* Insufficient space: match narrow string_copy_with_nul —
             * leave a NUL in the last slot and return cchBuffer - 1.
             */
            buffer[cchBuffer - 1] = L'\0';

            return cchBuffer - 1;
        }
    }
}


/* /////////////////////////////////////////////////////////////////////////
 * API functions (C++)
 */

#if defined(__cplusplus)

/** \brief Obtains the current user's home directory (multibyte).
 *
 * \ingroup group__library__System
 *
 * \param buffer Destination buffer. May be \c NULL only when \c cchBuffer
 *   is 0;
 * \param cchBuffer Number of characters available in \c buffer, including
 *   space for a terminating NUL;
 *
 * \return If \c cchBuffer is 0, the number of characters required,
 *   including the terminating NUL. If \c cchBuffer is non-zero and
 *   \c buffer is large enough for the path and a terminating NUL, the
 *   length of the path excluding the NUL. If \c cchBuffer is non-zero but
 *   insufficient, a truncated result is written as described below. Returns
 *   0 if \c HOME cannot be obtained.
 *
 * \pre 0 == cchBuffer || NULL != buffer
 *
 * \note Reads \c HOME via \c getenv(). On Windows / UNIXem, if \c HOME is
 *   absent, synthesises it from \c HOMEDRIVE and \c HOMEPATH when both are
 *   present.
 *
 * \note When \c cchBuffer is non-zero but less than the required size, the
 *   copy does not return that required size. If \c cchBuffer is at least 2,
 *   at most \c cchBuffer - 1 path characters are written, a terminating NUL
 *   is placed in the last slot, and \c cchBuffer - 1 is returned. If
 *   \c cchBuffer is 1, nothing is written, \c buffer is left unchanged, and
 *   0 is returned, so the return value alone does not distinguish that case
 *   from failure to obtain \c HOME. Hence, the recommended use-cases are
 *   either:
 * - call with \c cchBuffer of 0, allocate the returned size, then call
 *   again with a sufficient buffer; or
 * - if calling once with a buffer that is likely to be sufficient, treat
 *   the write as complete only when the returned value is smaller than
 *   \c cchBuffer - 1. If the returned value is \c cchBuffer - 1, grow the
 *   allocation and call and check again.
 *
 * \sa unixstl_C_get_home_directory_a
 * \sa get_home_directory(us_char_w_t[], us_size_t)
 */
inline
us_size_t
get_home_directory(
    us_char_a_t buffer[]
,   us_size_t   cchBuffer
)
{
    return unixstl_C_get_home_directory_a(buffer, cchBuffer);
}

/** \brief Obtains the current user's home directory (wide).
 *
 * \ingroup group__library__System
 *
 * \param buffer Destination buffer. May be \c NULL only when \c cchBuffer
 *   is 0;
 * \param cchBuffer Number of characters available in \c buffer, including
 *   space for a terminating NUL;
 *
 * \return If \c cchBuffer is 0, the number of characters required,
 *   including the terminating NUL. If \c cchBuffer is non-zero and
 *   \c buffer is large enough for the converted path and a terminating NUL,
 *   the length of the path excluding the NUL. If \c cchBuffer is non-zero
 *   but insufficient, a truncated result is written as described below.
 *   Returns 0 if \c HOME cannot be obtained or cannot be converted with the
 *   locale multibyte encoding.
 *
 * \pre 0 == cchBuffer || NULL != buffer
 *
 * \note Reads \c HOME via \c getenv() and converts with
 *   \c stlsoft_C_mbstowcs() using the locale multibyte encoding. On Windows
 *   / UNIXem, if \c HOME is absent, synthesises it from \c HOMEDRIVE and
 *   \c HOMEPATH when both are present.
 *
 * \note When \c cchBuffer is non-zero but less than or equal to the
 *   converted path length, as many converted characters as will fit are
 *   written, a terminating NUL is placed in the last slot, and
 *   \c cchBuffer - 1 is returned. That required size is not returned. The
 *   last-slot NUL is written even when \c cchBuffer is 1, in which case the
 *   return is 0. Hence, the recommended use-cases are either:
 * - call with \c cchBuffer of 0, allocate the returned size, then call
 *   again with a sufficient buffer; or
 * - if calling once with a buffer that is likely to be sufficient, treat
 *   the write as complete only when the returned value is smaller than
 *   \c cchBuffer - 1. If the returned value is \c cchBuffer - 1, grow the
 *   allocation and call and check again.
 *
 * \sa unixstl_C_get_home_directory_w
 * \sa get_home_directory(us_char_a_t[], us_size_t)
 */
inline
us_size_t
get_home_directory(
    us_char_w_t buffer[]
,   us_size_t   cchBuffer
)
{
    return unixstl_C_get_home_directory_w(buffer, cchBuffer);
}
#endif /* __cplusplus */

/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef UNIXSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
} /* namespace unixstl */
# else
} /* namespace unixstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !UNIXSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !UNIXSTL_INCL_UNIXSTL_SYSTEM_H_DIRECTORY_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

