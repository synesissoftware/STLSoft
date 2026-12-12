/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/scale_functions.h
 *
 * Purpose: Contains scale functions.
 *
 * Created: 7th February 2002
 * Updated: 12th December 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 2002-2019, Matthew Wilson and Synesis Software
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


/** \file winstl/window/scale_functions.h
 *
 * \brief [C, C++] Scale functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_SCALE_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_SCALE_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_SCALE_FUNCTIONS_MAJOR       4
# define WINSTL_VER_WINSTL_WINDOW_H_SCALE_FUNCTIONS_MINOR       0
# define WINSTL_VER_WINSTL_WINDOW_H_SCALE_FUNCTIONS_REVISION    8
# define WINSTL_VER_WINSTL_WINDOW_H_SCALE_FUNCTIONS_EDIT        60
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

/** [C] Returns the width component of a \c SIZE.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param size Pointer to the \c SIZE; must not be \c nullptr;
 *
 * \return The \c cx member of \c *size.
 *
 * \note [C++] This function is wrapped by winstl::calc_width().
 */
STLSOFT_INLINE
ws_sint_t
winstl_C_calc_SIZE_width(SIZE const* size)
{
    WINSTL_ASSERT(NULL != size);

    return size->cx;
}

/** [C] Returns the height component of a \c SIZE.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param size Pointer to the \c SIZE; must not be \c nullptr;
 *
 * \return The \c cy member of \c *size.
 *
 * \note [C++] This function is wrapped by winstl::calc_height().
 */
STLSOFT_INLINE
ws_sint_t
winstl_C_calc_SIZE_height(SIZE const* size)
{
    WINSTL_ASSERT(NULL != size);

    return size->cy;
}

/** [C] Returns the signed width of a \c RECT.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param rect Pointer to the \c RECT; must not be \c nullptr;
 *
 * \return \c right - \c left. The result is negative when the rectangle
 *   is inverted (\c right < \c left).
 *
 * \note [C++] This function is wrapped by winstl::calc_width().
 */
STLSOFT_INLINE
ws_sint_t
winstl_C_calc_RECT_width(RECT const* rect)
{
    WINSTL_ASSERT(NULL != rect);

    return rect->right - rect->left;
}

/** [C] Returns the signed height of a \c RECT.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param rect Pointer to the \c RECT; must not be \c nullptr;
 *
 * \return \c bottom - \c top. The result is negative when the rectangle
 *   is inverted (\c bottom < \c top).
 *
 * \note [C++] This function is wrapped by winstl::calc_height().
 */
STLSOFT_INLINE
ws_sint_t
winstl_C_calc_RECT_height(RECT const* rect)
{
    WINSTL_ASSERT(NULL != rect);

    return rect->bottom - rect->top;
}


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#ifdef __cplusplus

/* /////////////////////////////////////////////////////////////////////////
 * calc_width()
 *
 * This attribute shim calculates the width of an entity.
 */

/** Calculates the width of a \c SIZE instance.
 *
 * \ingroup group__library__Windows_Window
 */
inline
ws_sint_t
calc_width(SIZE const& size)
{
    return winstl_C_calc_SIZE_width(&size);
}

/** Calculates the width of a \c RECT instance.
 *
 * \ingroup group__library__Windows_Window
 *
 * \return \c right - \c left; negative when the rectangle is inverted.
 */
inline
ws_sint_t
calc_width(RECT const& rc)
{
    return winstl_C_calc_RECT_width(&rc);
}


/* /////////////////////////////////////////////////////////////////////////
 * calc_height()
 *
 * This attribute shim calculates the height of an entity.
 */

/** Calculates the height of a \c SIZE instance.
 *
 * \ingroup group__library__Windows_Window
 */
inline
ws_sint_t
calc_height(SIZE const& size)
{
    return winstl_C_calc_SIZE_height(&size);
}

/** Calculates the height of a \c RECT instance.
 *
 * \ingroup group__library__Windows_Window
 *
 * \return \c bottom - \c top; negative when the rectangle is inverted.
 */
inline
ws_sint_t
calc_height(RECT const& rc)
{
    return winstl_C_calc_RECT_height(&rc);
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_calc_SIZE_width
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__calc_SIZE_width, winstl_C_calc_SIZE_width)
STLSOFT_INLINE
ws_sint_t
winstl__calc_SIZE_width(SIZE const* size)
{
    return winstl_C_calc_SIZE_width(size);
}

/** \deprecated Use winstl_C_calc_SIZE_height
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__calc_SIZE_height, winstl_C_calc_SIZE_height)
STLSOFT_INLINE
ws_sint_t
winstl__calc_SIZE_height(SIZE const* size)
{
    return winstl_C_calc_SIZE_height(size);
}

/** \deprecated Use winstl_C_calc_RECT_width
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__calc_RECT_width, winstl_C_calc_RECT_width)
STLSOFT_INLINE
ws_sint_t
winstl__calc_RECT_width(RECT const* rect)
{
    return winstl_C_calc_RECT_width(rect);
}

/** \deprecated Use winstl_C_calc_RECT_height
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__calc_RECT_height, winstl_C_calc_RECT_height)
STLSOFT_INLINE
ws_sint_t
winstl__calc_RECT_height(RECT const* rect)
{
    return winstl_C_calc_RECT_height(rect);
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

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_SCALE_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

