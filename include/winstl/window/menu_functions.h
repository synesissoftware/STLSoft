/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/menu_functions.h (originally MWMenu.h, ::SynesisWin)
 *
 * Purpose: Menu functions.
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


/** \file winstl/window/menu_functions.h
 *
 * \brief [C, C++] Menu functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_MENU_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_MENU_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_MENU_FUNCTIONS_MAJOR    3
# define WINSTL_VER_WINSTL_WINDOW_H_MENU_FUNCTIONS_MINOR    0
# define WINSTL_VER_WINSTL_WINDOW_H_MENU_FUNCTIONS_REVISION 8
# define WINSTL_VER_WINSTL_WINDOW_H_MENU_FUNCTIONS_EDIT     143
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

/** [C] Determines whether a menu item is checked.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hmenu Handle to the menu;
 * \param wID Command identifier of the item;
 *
 * \return \c TRUE if the item is checked; \c FALSE if it is unchecked or
 *   if \c GetMenuItemInfo fails (in which case the Win32 last-error is
 *   set).
 *
 * \note The \c MENUITEMINFO used for the query is value-initialised before
 *   \c cbSize and \c fMask are set.
 *
 * \note [C++] This function is wrapped by winstl::IsMenuItemChecked().
 */
STLSOFT_INLINE
BOOL
winstl_C_IsMenuItemChecked(
    HMENU   hmenu
,   WORD    wID
)
{
    MENUITEMINFO    mii = { 0 };

    mii.cbSize  =   sizeof(mii);
    mii.fMask   =   MIIM_STATE;

    if (STLSOFT_NS_GLOBAL(GetMenuItemInfo)(hmenu, wID, FALSE, &mii))
    {
        if (MFS_CHECKED == (MFS_CHECKED & mii.fState))
        {
            return TRUE;
        }
    }

    return FALSE;
}

/** [C] Sets the state of a menu item identified by position.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hmenu Handle to the menu;
 * \param i Zero-based position of the item;
 * \param state New item state flags (for example \c MFS_CHECKED);
 *
 * \return Non-zero if the item state was set; \c FALSE otherwise.
 *
 * \note [C++] This function is wrapped by
 *   winstl::SetMenuItemStateByIndex().
 */
STLSOFT_INLINE
BOOL
winstl_C_SetMenuItemStateByIndex(
    HMENU   hmenu
,   int     i
,   UINT    state
)
{
    MENUITEMINFO    mii = { 0 };

    mii.cbSize  =   sizeof(mii);
    mii.fMask   =   MIIM_STATE;
    mii.fState  =   state;

    return STLSOFT_NS_GLOBAL(SetMenuItemInfo)(hmenu, stlsoft_static_cast(UINT, i), TRUE, &mii);
}

/** [C] Sets the state of a menu item identified by command id.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hmenu Handle to the menu;
 * \param id Command identifier of the item;
 * \param state New item state flags (for example \c MFS_CHECKED);
 *
 * \return Non-zero if the item state was set; \c FALSE otherwise.
 *
 * \note [C++] This function is wrapped by winstl::SetMenuItemStateById().
 */
STLSOFT_INLINE
BOOL
winstl_C_SetMenuItemStateById(
    HMENU   hmenu
,   UINT    id
,   UINT    state
)
{
    MENUITEMINFO    mii = { 0 };

    mii.cbSize  =   sizeof(mii);
    mii.fMask   =   MIIM_STATE;
    mii.fState  =   state;

    return STLSOFT_NS_GLOBAL(SetMenuItemInfo)(hmenu, id, FALSE, &mii);
}


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#ifdef __cplusplus

/** Determines whether a menu item is checked.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_IsMenuItemChecked().
 */
inline
BOOL
IsMenuItemChecked(
    HMENU   hmenu
,   WORD    wID
)
{
    return winstl_C_IsMenuItemChecked(hmenu, wID);
}

/** Sets the state of a menu item identified by position.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_SetMenuItemStateByIndex().
 */
inline
BOOL
SetMenuItemStateByIndex(
    HMENU   hmenu
,   int     i
,   UINT    state
)
{
    return winstl_C_SetMenuItemStateByIndex(hmenu, i, state);
}

/** Sets the state of a menu item identified by command id.
 *
 * \ingroup group__library__Windows_Window
 *
 * This function is a wrapper for winstl_C_SetMenuItemStateById().
 */
inline
BOOL
SetMenuItemStateById(
    HMENU   hmenu
,   UINT    id
,   UINT    state
)
{
    return winstl_C_SetMenuItemStateById(hmenu, id, state);
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_IsMenuItemChecked
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__IsMenuItemChecked, winstl_C_IsMenuItemChecked)
STLSOFT_INLINE
BOOL
winstl__IsMenuItemChecked(
    HMENU   hmenu
,   WORD    wID
)
{
    return winstl_C_IsMenuItemChecked(hmenu, wID);
}

/** \deprecated Use winstl_C_SetMenuItemStateByIndex
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SetMenuItemStateByIndex, winstl_C_SetMenuItemStateByIndex)
STLSOFT_INLINE
BOOL
winstl__SetMenuItemStateByIndex(
    HMENU   hmenu
,   int     i
,   UINT    state
)
{
    return winstl_C_SetMenuItemStateByIndex(hmenu, i, state);
}

/** \deprecated Use winstl_C_SetMenuItemStateById
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SetMenuItemStateById, winstl_C_SetMenuItemStateById)
STLSOFT_INLINE
BOOL
winstl__SetMenuItemStateById(
    HMENU   hmenu
,   UINT    id
,   UINT    state
)
{
    return winstl_C_SetMenuItemStateById(hmenu, id, state);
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

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_MENU_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

