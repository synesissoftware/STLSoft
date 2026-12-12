/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/creation_functions.h (originally MWBase.h, ::SynesisWin)
 *
 * Purpose: Window creation functions.
 *
 * Created: 7th May 2000
 * Updated: 12th December 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 2000-2019, Matthew Wilson and Synesis Software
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


/** \file winstl/window/creation_functions.h
 *
 * \brief [C, C++] Window creation functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_CREATION_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_CREATION_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_CREATION_FUNCTIONS_MAJOR    2
# define WINSTL_VER_WINSTL_WINDOW_H_CREATION_FUNCTIONS_MINOR    0
# define WINSTL_VER_WINSTL_WINDOW_H_CREATION_FUNCTIONS_REVISION 9
# define WINSTL_VER_WINSTL_WINDOW_H_CREATION_FUNCTIONS_EDIT     33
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
# ifndef STLSOFT_INCL_STLSOFT_SHIMS_ACCESS_STRING_H_FWD
#  include <stlsoft/shims/access/string/fwd.h>
# endif /* !STLSOFT_INCL_STLSOFT_SHIMS_ACCESS_STRING_H_FWD */
#endif /* __cplusplus */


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
 * C functions
 */

/** [C] Creates a window (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindowA.
 *
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] Wrapped by winstl::CreateWindowA() when the winstl namespace
 *   is enabled.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindowA(
    LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindowA)(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** [C] Creates a window (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindowW.
 *
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] Wrapped by winstl::CreateWindowW() when the winstl namespace
 *   is enabled.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindowW(
    LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindowW)(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** [C] Creates a window (ambient character encoding).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindow (the
 * TCHAR form of \c CreateWindowA / \c CreateWindowW).
 *
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] No winstl::CreateWindow() wrapper exists: the Win32 TCHAR
 *   macro \c CreateWindow would rewrite that declarator. Call
 *   winstl::CreateWindowA(), winstl::CreateWindowW(), or this C function.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindow(
    LPCTSTR     lpClassName
,   LPCTSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindow)(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** [C] Creates a window with extended style (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindowExA.
 *
 * \param dwExStyle The extended window style;
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] Wrapped by winstl::CreateWindowExA() when the winstl
 *   namespace is enabled.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindowExA(
    DWORD       dwExStyle
,   LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindowExA)(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** [C] Creates a window with extended style (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindowExW.
 *
 * \param dwExStyle The extended window style;
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] Wrapped by winstl::CreateWindowExW() when the winstl
 *   namespace is enabled.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindowExW(
    DWORD       dwExStyle
,   LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindowExW)(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** [C] Creates a window with extended style (ambient character encoding).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a thin wrapper for the Win32 API \c CreateWindowEx
 * (the TCHAR form of \c CreateWindowExA / \c CreateWindowExW).
 *
 * \param dwExStyle The extended window style;
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 *
 * \note [C++] No winstl::CreateWindowEx() wrapper exists: the Win32 TCHAR
 *   macro \c CreateWindowEx would rewrite that declarator. Call
 *   winstl::CreateWindowExA(), winstl::CreateWindowExW(), or this C
 *   function.
 */
STLSOFT_INLINE
HWND
winstl_C_CreateWindowEx(
    DWORD       dwExStyle
,   LPCTSTR     lpClassName
,   LPCTSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return STLSOFT_NS_GLOBAL(CreateWindowEx)(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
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
 *
 * A/W wrappers only: unsuffixed CreateWindow / CreateWindowEx would be
 * rewritten by the Win32 TCHAR macros. Suppressed when WINSTL_NO_NAMESPACE
 * (would collide at global scope).
 */

#ifdef __cplusplus
# ifndef WINSTL_NO_NAMESPACE

/** Creates a window (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_CreateWindowA(). It is compiled
 * only when the winstl namespace is enabled.
 *
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 */
inline
HWND
CreateWindowA(
    LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowA(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** Creates a window (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_CreateWindowW(). It is compiled
 * only when the winstl namespace is enabled.
 *
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 */
inline
HWND
CreateWindowW(
    LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowW(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** Creates a window with extended style (ANSI).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_CreateWindowExA(). It is
 * compiled only when the winstl namespace is enabled.
 *
 * \param dwExStyle The extended window style;
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 */
inline
HWND
CreateWindowExA(
    DWORD       dwExStyle
,   LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowExA(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** Creates a window with extended style (Unicode).
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_CreateWindowExW(). It is
 * compiled only when the winstl namespace is enabled.
 *
 * \param dwExStyle The extended window style;
 * \param lpClassName Name of, or atom for, the window class;
 * \param lpWindowName The window name, or \c nullptr;
 * \param dwStyle The style of the window being created;
 * \param X The initial horizontal position of the window;
 * \param Y The initial vertical position of the window;
 * \param nWidth The width of the window, in device units;
 * \param nHeight The height of the window, in device units;
 * \param hWndParent Handle to the parent or owner window, or \c nullptr;
 * \param hMenu Handle to a menu, or a child-window identifier;
 * \param hInstance Module-instance handle associated with the window;
 * \param lpParam CREATESTRUCT data for \c WM_CREATE, or \c nullptr;
 *
 * \return Handle to the new window, or \c nullptr if the create failed.
 */
inline
HWND
CreateWindowExW(
    DWORD       dwExStyle
,   LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowExW(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

# endif /* !WINSTL_NO_NAMESPACE */
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_CreateWindow* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_CreateWindowA
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindowA, winstl_C_CreateWindowA)
STLSOFT_INLINE
HWND
winstl__CreateWindowA(
    LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowA(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** \deprecated Use winstl_C_CreateWindowW
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindowW, winstl_C_CreateWindowW)
STLSOFT_INLINE
HWND
winstl__CreateWindowW(
    LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowW(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** \deprecated Use winstl_C_CreateWindow
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindow, winstl_C_CreateWindow)
STLSOFT_INLINE
HWND
winstl__CreateWindow(
    LPCTSTR     lpClassName
,   LPCTSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindow(lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** \deprecated Use winstl_C_CreateWindowExA
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindowExA, winstl_C_CreateWindowExA)
STLSOFT_INLINE
HWND
winstl__CreateWindowExA(
    DWORD       dwExStyle
,   LPCSTR      lpClassName
,   LPCSTR      lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowExA(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** \deprecated Use winstl_C_CreateWindowExW
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindowExW, winstl_C_CreateWindowExW)
STLSOFT_INLINE
HWND
winstl__CreateWindowExW(
    DWORD       dwExStyle
,   LPCWSTR     lpClassName
,   LPCWSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowExW(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
}

/** \deprecated Use winstl_C_CreateWindowEx
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__CreateWindowEx, winstl_C_CreateWindowEx)
STLSOFT_INLINE
HWND
winstl__CreateWindowEx(
    DWORD       dwExStyle
,   LPCTSTR     lpClassName
,   LPCTSTR     lpWindowName
,   DWORD       dwStyle
,   int         X
,   int         Y
,   int         nWidth
,   int         nHeight
,   HWND        hWndParent
,   HMENU       hMenu
,   HINSTANCE   hInstance
,   LPVOID      lpParam
)
{
    return winstl_C_CreateWindowEx(dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam);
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

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_CREATION_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

