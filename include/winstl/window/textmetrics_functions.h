/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/textmetrics_functions.h (originally MWGdi.h, ::SynesisWin)
 *
 * Purpose: TEXTMETRICS functions.
 *
 * Created: 20th October 1994
 * Updated: 12th December 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 1994-2019, Matthew Wilson and Synesis Software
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


/** \file winstl/window/textmetrics_functions.h
 *
 * \brief [C, C++] TEXTMETRICS functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS_MAJOR     3
# define WINSTL_VER_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS_MINOR     0
# define WINSTL_VER_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS_REVISION  7
# define WINSTL_VER_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS_EDIT      53
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#ifndef WINSTL_INCL_WINSTL_H_WINSTL
# include <winstl/winstl.h>
#endif /* !WINSTL_INCL_WINSTL_H_WINSTL */
#ifdef STLSOFT_TRACE_INCLUDE
# pragma message(__FILE__)
#endif /* STLSOFT_TRACE_INCLUDE */

#ifdef __cplusplus
# ifndef WINSTL_INCL_WINSTL_WINDOW_HPP_HDC_SCOPE
#  include <winstl/window/hdc_scope.hpp>
# endif /* !WINSTL_INCL_WINSTL_WINDOW_HPP_HDC_SCOPE */
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef WINSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
/* There is no stlsoft namespace, so must define ::winstl */
namespace winstl
{
# else
/* Define stlsoft::winstl_project */
namespace stlsoft
{
namespace winstl_project
{
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !WINSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * C functions
 */

/** [C] Retrieves ANSI text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hdc Handle to the device context;
 *
 * \return The \c TEXTMETRICA for \c hdc. If \c GetTextMetricsA fails,
 *   returns a zero-initialised \c TEXTMETRICA.
 *
 * \note [C++] This function is wrapped by winstl::get_textmetrics_a().
 */
STLSOFT_INLINE
TEXTMETRICA
winstl_C_get_textmetrics_a(HDC hdc)
{
    static TEXTMETRICA  s_tm;
    TEXTMETRICA         tm;

    return STLSOFT_NS_GLOBAL(GetTextMetricsA)(hdc, &tm) ? tm : s_tm;
}

/** [C] Retrieves Unicode text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hdc Handle to the device context;
 *
 * \return The \c TEXTMETRICW for \c hdc. If \c GetTextMetricsW fails,
 *   returns a zero-initialised \c TEXTMETRICW.
 *
 * \note [C++] This function is wrapped by winstl::get_textmetrics_w().
 */
STLSOFT_INLINE
TEXTMETRICW
winstl_C_get_textmetrics_w(HDC hdc)
{
    static TEXTMETRICW  s_tm;
    TEXTMETRICW         tm;

    return STLSOFT_NS_GLOBAL(GetTextMetricsW)(hdc, &tm) ? tm : s_tm;
}

/** [C] Retrieves ambient text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hdc Handle to the device context;
 *
 * \return The ambient \c TEXTMETRIC for \c hdc. On failure returns a
 *   zero-initialised \c TEXTMETRIC (see the \c _a / \c _w forms).
 *
 * \note [C++] This function is wrapped by winstl::get_textmetrics().
 */
STLSOFT_INLINE
TEXTMETRIC
winstl_C_get_textmetrics(HDC hdc)
{
# ifdef UNICODE
    return winstl_C_get_textmetrics_w(hdc);
# else /* ? UNICODE */
    return winstl_C_get_textmetrics_a(hdc);
# endif /* UNICODE */
}


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#ifdef __cplusplus

/** Retrieves text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_get_textmetrics_a().
 */
inline
TEXTMETRICA
get_textmetrics_a(HDC hdc)
{
    return winstl_C_get_textmetrics_a(hdc);
}

/** Retrieves text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_get_textmetrics_w().
 */
inline
TEXTMETRICW
get_textmetrics_w(HDC hdc)
{
    return winstl_C_get_textmetrics_w(hdc);
}

/** Retrieves text metrics for a device context.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_get_textmetrics().
 */
inline
TEXTMETRIC
get_textmetrics(HDC hdc)
{
    return winstl_C_get_textmetrics(hdc);
}

/** Retrieves text metrics from a window's window DC (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRICA
get_window_textmetrics_a(HWND hwnd)
{
    HDC_scope   hdc(::GetWindowDC(hwnd), hwnd);

    return winstl_C_get_textmetrics_a(hdc.get_hdc());
}

/** Retrieves text metrics from a window's window DC (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRICW
get_window_textmetrics_w(HWND hwnd)
{
    HDC_scope   hdc(::GetWindowDC(hwnd), hwnd);

    return winstl_C_get_textmetrics_w(hdc.get_hdc());
}

/** Retrieves text metrics from a window's window DC (ambient).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRIC
get_window_textmetrics(HWND hwnd)
{
# ifdef UNICODE
    return get_window_textmetrics_w(hwnd);
# else /* ? UNICODE */
    return get_window_textmetrics_a(hwnd);
# endif /* UNICODE */
}

/** Retrieves text metrics from a window's client DC (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRICA
get_client_textmetrics_a(HWND hwnd)
{
    HDC_scope   hdc(::GetDC(hwnd), hwnd);

    return winstl_C_get_textmetrics_a(hdc.get_hdc());
}

/** Retrieves text metrics from a window's client DC (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRICW
get_client_textmetrics_w(HWND hwnd)
{
    HDC_scope   hdc(::GetDC(hwnd), hwnd);

    return winstl_C_get_textmetrics_w(hdc.get_hdc());
}

/** Retrieves text metrics from a window's client DC (ambient).
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return Text metrics for the selected DC. On failure the underlying
 *   C helper returns a zero-initialised metric block.
 */
inline
TEXTMETRIC
get_client_textmetrics(HWND hwnd)
{
# ifdef UNICODE
    return get_client_textmetrics_w(hwnd);
# else /* ? UNICODE */
    return get_client_textmetrics_a(hwnd);
# endif /* UNICODE */
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_get_textmetrics_a
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_textmetrics_a, winstl_C_get_textmetrics_a)
STLSOFT_INLINE
TEXTMETRICA
winstl__get_textmetrics_a(HDC hdc)
{
    return winstl_C_get_textmetrics_a(hdc);
}

/** \deprecated Use winstl_C_get_textmetrics_w
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_textmetrics_w, winstl_C_get_textmetrics_w)
STLSOFT_INLINE
TEXTMETRICW
winstl__get_textmetrics_w(HDC hdc)
{
    return winstl_C_get_textmetrics_w(hdc);
}

/** \deprecated Use winstl_C_get_textmetrics
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_textmetrics, winstl_C_get_textmetrics)
STLSOFT_INLINE
TEXTMETRIC
winstl__get_textmetrics(HDC hdc)
{
    return winstl_C_get_textmetrics(hdc);
}

#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */

/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */


#ifndef WINSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
} /* namespace winstl */
# else
} /* namespace winstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !WINSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_TEXTMETRICS_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

