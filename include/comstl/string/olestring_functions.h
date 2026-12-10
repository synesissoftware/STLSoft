/* /////////////////////////////////////////////////////////////////////////
 * File:    comstl/string/olestring_functions.h (originally MOOleStr.h, ::SynesisCom)
 *
 * Purpose: Contains classes and functions for dealing with OLE/COM strings.
 *
 * Created: 2nd March 1996
 * Updated: 10th December 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 1996-2019, Matthew Wilson and Synesis Software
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


/** \file comstl/string/olestring_functions.h
 *
 * \brief [C, C++] Functions for manipulating OLE/COM strings
 *   (\ref group__library__String "String" Library).
 */

#ifndef COMSTL_INCL_COMSTL_STRING_H_OLESTRING_FUNCTIONS
#define COMSTL_INCL_COMSTL_STRING_H_OLESTRING_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define COMSTL_VER_COMSTL_STRING_H_OLESTRING_FUNCTIONS_MAJOR       5
# define COMSTL_VER_COMSTL_STRING_H_OLESTRING_FUNCTIONS_MINOR       1
# define COMSTL_VER_COMSTL_STRING_H_OLESTRING_FUNCTIONS_REVISION    16
# define COMSTL_VER_COMSTL_STRING_H_OLESTRING_FUNCTIONS_EDIT        181
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#ifndef COMSTL_INCL_COMSTL_H_COMSTL
# include <comstl/comstl.h>
#endif /* !COMSTL_INCL_COMSTL_H_COMSTL */
#ifdef STLSOFT_TRACE_INCLUDE
# pragma message(__FILE__)
#endif /* STLSOFT_TRACE_INCLUDE */

#ifndef COMSTL_INCL_COMSTL_MEMORY_H_MEMORY_FUNCTIONS
# include <comstl/memory/functions.h>
#endif /* !COMSTL_INCL_COMSTL_MEMORY_H_MEMORY_FUNCTIONS */
#ifndef STLSOFT_INCL_STLSOFT_STRING_C_STRING_H_WCSCPY
# include <stlsoft/string/c_string/wcscpy.h>
#endif /* !STLSOFT_INCL_STLSOFT_STRING_C_STRING_H_WCSCPY */

#ifndef WINSTL_INCL_WINSTL_API_external_h_UnicodeAndCharacterSet
# include <winstl/api/external/UnicodeAndCharacterSet.h>
#endif /* !WINSTL_INCL_WINSTL_API_external_h_UnicodeAndCharacterSet */

#ifndef STLSOFT_INCL_STLSOFT_API_external_h_string
# include <stlsoft/api/external/string.h>
#endif /* !STLSOFT_INCL_STLSOFT_API_external_h_string */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#if !defined(COMSTL_NO_NAMESPACE) && \
    !defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
# if defined(STLSOFT_NO_NAMESPACE)
/* There is no stlsoft namespace, so must define ::comstl */
namespace comstl
{
# else
/* Define stlsoft::comstl_project */
namespace stlsoft
{
namespace comstl_project
{
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !COMSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * C functions
 */

/** [C] Creates an OLE string from an ANSI string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string, or \c NULL on failure (including a
 *   failed conversion). Allocation size matches
 *   <code>comstl_C_olestring_create_w()</code> for the same content
 *   (<code>MultiByteToWideChar</code> with \c cbMultiByte \c -1 already
 *   includes the terminating NUL in the character count).
 */
STLSOFT_INLINE
LPOLESTR
comstl_C_olestring_create_a(cs_char_a_t const* s)
{
    LPOLESTR posz;

    if (NULL == s)
    {
        posz = NULL;
    }
    else
    {
        /* NOTE: All this posz2 hoop jumping is needed because BC++ gets confused. Ahh, bless it ... */

        /* cch includes the terminating NUL (cbMultiByte == -1). */
        cs_size_t const cch = stlsoft_static_cast(cs_size_t, WINSTL_API_EXTERNAL_UnicodeAndCharacterSet_MultiByteToWideChar(0, 0, s, -1, NULL, 0));

        if (0 == cch)
        {
            posz = NULL;
        }
        else
        {
            const LPOLESTR posz2 = stlsoft_static_cast(LPOLESTR, STLSOFT_NS_GLOBAL(CoTaskMemAlloc)(sizeof(OLECHAR) * cch));

            posz = posz2;

            if (NULL != posz)
            {
                cs_size_t const n = stlsoft_static_cast(cs_size_t, WINSTL_API_EXTERNAL_UnicodeAndCharacterSet_MultiByteToWideChar(0, 0, s, -1, posz2, stlsoft_static_cast(int, cch)));

                if (n != cch)
                {
                    STLSOFT_NS_GLOBAL(CoTaskMemFree)(stlsoft_static_cast(LPVOID, posz));
                    posz = NULL;
                }
            }
        }
    }

    return posz;
}

/** [C] Creates an OLE string from a Unicode string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string
 */
STLSOFT_INLINE
LPOLESTR
comstl_C_olestring_create_w(cs_char_w_t const* s)
{
    LPOLESTR posz;

    if (NULL == s)
    {
        posz = NULL;
    }
    else
    {
        cs_size_t cch = STLSOFT_NS_GLOBAL(wcslen)(s);

        posz = stlsoft_static_cast(LPOLESTR, STLSOFT_NS_GLOBAL(CoTaskMemAlloc)(sizeof(OLECHAR) * (cch + 1)));

        if (NULL != posz)
        {
            stlsoft_C_wcscpy(posz, 1 + cch, s);
        }
    }

    return posz;
}

/** [C] Destroys an OLE string
 *
 * \ingroup group__library__String
 *
 * \param posz The OLE string to destroy; \c NULL is accepted (no-op),
 *   matching <code>CoTaskMemFree(NULL)</code>
 */
STLSOFT_INLINE
void
comstl_C_olestring_destroy(LPOLESTR posz)
{
    if (NULL == posz)
    {
        return;
    }

    /* Require DidAlloc == 1. A result of -1 ("cannot determine" / CoGetMalloc
     * failure) must not be treated as task ownership.
     */
    COMSTL_MESSAGE_ASSERT("Invalid request to destroy non-COM string", 1 == comstl_C_CoTaskMemDidAlloc(posz));

    STLSOFT_NS_GLOBAL(CoTaskMemFree)(stlsoft_static_cast(LPVOID, posz));
}

/** [C] Duplicates an OLE string
 *
 * \ingroup group__library__String
 *
 * \param posz The OLE string to duplicate
 * \return The copied OLE string
 */
STLSOFT_INLINE
LPOLESTR
comstl_C_olestring_dup(LPCOLESTR posz)
{
    return comstl_C_olestring_create_w(posz);
}


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifdef STLSOFT_DOCUMENTATION_SKIP_SECTION
namespace comstl
{
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#ifdef __cplusplus

/** Creates an OLE string from an ANSI string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string
 */
inline
LPOLESTR
olestring_create_a(cs_char_a_t const* s)
{
    return comstl_C_olestring_create_a(s);
}

/** Creates an OLE string from a Unicode string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string
 */
inline
LPOLESTR
olestring_create_w(cs_char_w_t const* s)
{
    return comstl_C_olestring_create_w(s);
}

/** Creates an OLE string from an ANSI string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string
 */
inline
LPOLESTR
olestring_create(cs_char_a_t const* s)
{
    return olestring_create_a(s);
}

/** Creates an OLE string from a Unicode string
 *
 * \ingroup group__library__String
 *
 * \param s The string from which to create the OLE string
 * \result The created OLE string
 */
inline
LPOLESTR
olestring_create(cs_char_w_t const* s)
{
    return olestring_create_w(s);
}

/** Destroys an OLE string
 *
 * \ingroup group__library__String
 *
 * \param posz The OLE string to destroy
 */
inline
void
olestring_destroy(LPOLESTR posz)
{
    comstl_C_olestring_destroy(posz);
}

/** Duplicates an OLE string
 *
 * \ingroup group__library__String
 *
 * \param posz The OLE string to duplicate
 * \return The copied OLE string
 */
inline
LPOLESTR
olestring_dup(LPCOLESTR posz)
{
    return olestring_create(posz);
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the comstl_C_olestring_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use comstl_C_olestring_create_a
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__olestring_create_a, comstl_C_olestring_create_a)
STLSOFT_INLINE
LPOLESTR
comstl__olestring_create_a(cs_char_a_t const* s)
{
    return comstl_C_olestring_create_a(s);
}

/** \deprecated Use comstl_C_olestring_create_w
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__olestring_create_w, comstl_C_olestring_create_w)
STLSOFT_INLINE
LPOLESTR
comstl__olestring_create_w(cs_char_w_t const* s)
{
    return comstl_C_olestring_create_w(s);
}

/** \deprecated Use comstl_C_olestring_destroy
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__olestring_destroy, comstl_C_olestring_destroy)
STLSOFT_INLINE
void
comstl__olestring_destroy(LPOLESTR posz)
{
    comstl_C_olestring_destroy(posz);
}

/** \deprecated Use comstl_C_olestring_dup
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__olestring_dup, comstl_C_olestring_dup)
STLSOFT_INLINE
LPOLESTR
comstl__olestring_dup(LPCOLESTR posz)
{
    return comstl_C_olestring_dup(posz);
}
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef COMSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
} /* namespace comstl */
# else
} /* namespace comstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !COMSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !COMSTL_INCL_COMSTL_STRING_H_OLESTRING_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

