/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/font_functions.h (originally MWGdi.h / MWWinCmn, ::SynesisWin)
 *
 * Purpose: Window font functions.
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


/** \file winstl/window/font_functions.h
 *
 * \brief [C, C++] Window font functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_FONT_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_FONT_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_FONT_FUNCTIONS_MAJOR    4
# define WINSTL_VER_WINSTL_WINDOW_H_FONT_FUNCTIONS_MINOR    0
# define WINSTL_VER_WINSTL_WINDOW_H_FONT_FUNCTIONS_REVISION 7
# define WINSTL_VER_WINSTL_WINDOW_H_FONT_FUNCTIONS_EDIT     154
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

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_MESSAGE_FUNCTIONS
# include <winstl/window/message_functions.h>
#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_MESSAGE_FUNCTIONS */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#if !defined(WINSTL_NO_NAMESPACE) && \
    !defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
# if defined(STLSOFT_NO_NAMESPACE)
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
 * functions
 */

/** [C] Gets the font associated with the window.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 *
 * \return The window font handle, or \c nullptr if none is set.
 *
 * \note [C++] This function is wrapped by winstl::get_window_font().
 */
STLSOFT_INLINE
HFONT
winstl_C_get_window_font(HWND hwnd)
{
    return stlsoft_reinterpret_cast(HFONT, winstl_C_SendMessage(hwnd, WM_GETFONT, 0, 0L));
}

/** [C] Sets the window's font.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hwnd Handle to the window;
 * \param hfont Handle to the font, or \c nullptr for the default;
 * \param bRedraw Non-zero to redraw the window after the change;
 *
 * \note [C++] This function is wrapped by winstl::set_window_font().
 */
STLSOFT_INLINE
void
winstl_C_set_window_font(
    HWND        hwnd
,   HFONT       hfont
,   ws_int_t    bRedraw
)
{
    stlsoft_static_cast(void, winstl_C_SendMessage(hwnd, WM_SETFONT, stlsoft_reinterpret_cast(WPARAM, hfont), bRedraw));
}


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifdef STLSOFT_DOCUMENTATION_SKIP_SECTION
namespace winstl
{
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#if defined(__cplusplus)

/** Gets the font associated with the window.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_get_window_font().
 */
inline
HFONT
get_window_font(HWND hwnd)
{
    return winstl_C_get_window_font(hwnd);
}

/** Sets the window's font.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_set_window_font().
 */
inline
void
set_window_font(
    HWND        hwnd
,   HFONT       hfont
,   ws_bool_t   bRedraw = true
)
{
    winstl_C_set_window_font(hwnd, hfont, bRedraw);
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_get_window_font
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_window_font, winstl_C_get_window_font)
STLSOFT_INLINE
HFONT
winstl__get_window_font(HWND hwnd)
{
    return winstl_C_get_window_font(hwnd);
}

/** \deprecated Use winstl_C_set_window_font
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__set_window_font, winstl_C_set_window_font)
STLSOFT_INLINE
void
winstl__set_window_font(
    HWND        hwnd
,   HFONT       hfont
,   ws_int_t    bRedraw
)
{
    winstl_C_set_window_font(hwnd, hfont, bRedraw);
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

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_FONT_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

