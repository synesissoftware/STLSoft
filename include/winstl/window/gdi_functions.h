/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/window/gdi_functions.h (originally MWGdi.h / MWWinCmn, ::SynesisWin)
 *
 * Purpose: GDI functions.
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


/** \file winstl/window/gdi_functions.h
 *
 * \brief [C, C++] GDI functions
 *   (\ref group__library__Windows_Window "Windows Window" Library).
 */

#ifndef WINSTL_INCL_WINSTL_WINDOW_H_GDI_FUNCTIONS
#define WINSTL_INCL_WINSTL_WINDOW_H_GDI_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_WINDOW_H_GDI_FUNCTIONS_MAJOR     4
# define WINSTL_VER_WINSTL_WINDOW_H_GDI_FUNCTIONS_MINOR     0
# define WINSTL_VER_WINSTL_WINDOW_H_GDI_FUNCTIONS_REVISION  9
# define WINSTL_VER_WINSTL_WINDOW_H_GDI_FUNCTIONS_EDIT      153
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

#ifndef WINSTL_INCL_WINSTL_API_external_h_DeviceContext
# include <winstl/api/external/DeviceContext.h>
#endif /* !WINSTL_INCL_WINSTL_API_external_h_DeviceContext */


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

/** [C] Retrieves a \c BITMAP description of a bitmap object.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hbmp Handle to the bitmap;
 * \param pbmp Receives the \c BITMAP description;
 *
 * \return The number of bytes copied into \c *pbmp, or \c 0 if the
 *   query failed.
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_BITMAP().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_BITMAP(
    HBITMAP hbmp
,   BITMAP* pbmp
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hbmp, sizeof(BITMAP), pbmp));
}

/** [C] Retrieves a \c DIBSECTION description of a DIB section bitmap.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hbmp Handle to the DIB section bitmap;
 * \param pds Receives the \c DIBSECTION description;
 *
 * \return The number of bytes copied into \c *pds, or \c 0 if the query
 *   failed.
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_DIBSECTION().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_DIBSECTION(
    HBITMAP     hbmp
,   DIBSECTION* pds
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hbmp, sizeof(DIBSECTION), pds));
}

/** [C] Retrieves a \c LOGPEN description of a pen object.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hpen Handle to the pen;
 * \param plp Receives the \c LOGPEN description;
 *
 * \return The number of bytes copied into \c *plp, or \c 0 if the query
 *   failed.
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_LOGPEN().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_LOGPEN(
    HPEN    hpen
,   LOGPEN* plp
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hpen, sizeof(LOGPEN), plp));
}

/** [C] Retrieves an \c EXTLOGPEN description of an extended pen.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hpen Handle to the extended pen;
 * \param pxlp Receives the \c EXTLOGPEN description;
 *
 * \return The number of bytes copied into \c *pxlp, or \c 0 if the
 *   query failed.
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_EXTLOGPEN().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_EXTLOGPEN(
    HPEN        hpen
,   EXTLOGPEN*  pxlp
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hpen, sizeof(EXTLOGPEN), pxlp));
}

/** [C] Retrieves a \c LOGBRUSH description of a brush object.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hpal Handle to the brush;
 * \param pbr Receives the \c LOGBRUSH description;
 *
 * \return The number of bytes copied into \c *pbr, or \c 0 if the query
 *   failed.
 *
 * \note The parameter name \c hpal is historical (brush, not palette).
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_LOGBRUSH().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_LOGBRUSH(
    HBRUSH      hpal
,   LOGBRUSH*   pbr
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hpal, sizeof(LOGBRUSH), pbr));
}

/** [C] Retrieves a \c LOGFONT description of a font object.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param hpal Handle to the font;
 * \param pfnt Receives the \c LOGFONT description;
 *
 * \return The number of bytes copied into \c *pfnt, or \c 0 if the
 *   query failed.
 *
 * \note The parameter name \c hpal is historical (font, not palette).
 *
 * \note [C++] This function is wrapped by winstl::get_object() and
 *   winstl::get_LOGFONT().
 */
STLSOFT_INLINE
ws_size_t
winstl_C_get_LOGFONT(
    HFONT       hpal
,   LOGFONT*    pfnt
)
{
    return stlsoft_static_cast(ws_size_t, WINSTL_API_EXTERNAL_DeviceContext_GetObject(hpal, sizeof(LOGFONT), pfnt));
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

/** Fills a GDI object description from a handle.
 *
 * \ingroup group__library__Windows_Window
 *
 * \param h Handle to the GDI object;
 * \param desc Receives the object description;
 *
 * \return The number of bytes copied into \c desc, or \c 0 if the query
 *   failed.
 *
 * \note Overloads wrap the corresponding \c winstl_C_get_* functions.
 */
inline
ws_size_t
get_object(
    HBITMAP h
,   BITMAP& desc
)
{
    return winstl_C_get_BITMAP(h, &desc);
}

/** \copydoc get_object(HBITMAP, BITMAP&)
 */
inline
ws_size_t
get_object(
    HBITMAP     h
,   DIBSECTION& desc
)
{
    return winstl_C_get_DIBSECTION(h, &desc);
}

/** \copydoc get_object(HBITMAP, BITMAP&)
 */
inline
ws_size_t
get_object(
    HPEN        h
,   EXTLOGPEN&  desc
)
{
    return winstl_C_get_EXTLOGPEN(h, &desc);
}

/** \copydoc get_object(HBITMAP, BITMAP&)
 */
inline
ws_size_t
get_object(
    HPEN    h
,   LOGPEN& desc
)
{
    return winstl_C_get_LOGPEN(h, &desc);
}

/** \copydoc get_object(HBITMAP, BITMAP&)
 */
inline
ws_size_t
get_object(
    HBRUSH      h
,   LOGBRUSH&   desc
)
{
    return winstl_C_get_LOGBRUSH(h, &desc);
}

/** \copydoc get_object(HBITMAP, BITMAP&)
 */
inline
ws_size_t
get_object(
    HFONT       h
,   LOGFONT&    desc
)
{
    return winstl_C_get_LOGFONT(h, &desc);
}

/** Returns a GDI object description, or a value-initialised \c D on
 * failure.
 *
 * \ingroup group__library__Windows_Window
 *
 * \note When \c get_object() returns \c 0, this helper returns \c D(),
 *   so failure is indistinguishable from a zeroed description.
 */
template<   ss_typename_param_k D
        ,   ss_typename_param_k H
        >
inline
D
get_object_helper(H h)
{
    D   d;

    return get_object(h, d) ? d : D();
}

/** Returns a \c BITMAP for \c h, or a value-initialised \c BITMAP on
 * failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
BITMAP
get_BITMAP(HBITMAP h)
{
    return get_object_helper<BITMAP>(h);
}

/** Returns a \c DIBSECTION for \c h, or a value-initialised
 * \c DIBSECTION on failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
DIBSECTION
get_DIBSECTION(HBITMAP h)
{
    return get_object_helper<DIBSECTION>(h);
}

/** Returns an \c EXTLOGPEN for \c h, or a value-initialised
 * \c EXTLOGPEN on failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
EXTLOGPEN
get_EXTLOGPEN(HPEN h)
{
    return get_object_helper<EXTLOGPEN>(h);
}

/** Returns a \c LOGPEN for \c h, or a value-initialised \c LOGPEN on
 * failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
LOGPEN
get_LOGPEN(HPEN h)
{
    return get_object_helper<LOGPEN>(h);
}

/** Returns a \c LOGBRUSH for \c h, or a value-initialised \c LOGBRUSH
 * on failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
LOGBRUSH
get_LOGBRUSH(HBRUSH h)
{
    return get_object_helper<LOGBRUSH>(h);
}

/** Returns a \c LOGFONT for \c h, or a value-initialised \c LOGFONT on
 * failure.
 *
 * \ingroup group__library__Windows_Window
 */
inline
LOGFONT
get_LOGFONT(HFONT h)
{
    return get_object_helper<LOGFONT>(h);
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_get_BITMAP
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_BITMAP, winstl_C_get_BITMAP)
STLSOFT_INLINE
ws_size_t
winstl__get_BITMAP(
    HBITMAP hbmp
,   BITMAP* pbmp
)
{
    return winstl_C_get_BITMAP(hbmp, pbmp);
}

/** \deprecated Use winstl_C_get_DIBSECTION
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_DIBSECTION, winstl_C_get_DIBSECTION)
STLSOFT_INLINE
ws_size_t
winstl__get_DIBSECTION(
    HBITMAP     hbmp
,   DIBSECTION* pds
)
{
    return winstl_C_get_DIBSECTION(hbmp, pds);
}

/** \deprecated Use winstl_C_get_LOGPEN
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_LOGPEN, winstl_C_get_LOGPEN)
STLSOFT_INLINE
ws_size_t
winstl__get_LOGPEN(
    HPEN    hpen
,   LOGPEN* plp
)
{
    return winstl_C_get_LOGPEN(hpen, plp);
}

/** \deprecated Use winstl_C_get_EXTLOGPEN
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_EXTLOGPEN, winstl_C_get_EXTLOGPEN)
STLSOFT_INLINE
ws_size_t
winstl__get_EXTLOGPEN(
    HPEN        hpen
,   EXTLOGPEN*  pxlp
)
{
    return winstl_C_get_EXTLOGPEN(hpen, pxlp);
}

/** \deprecated Use winstl_C_get_LOGBRUSH
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_LOGBRUSH, winstl_C_get_LOGBRUSH)
STLSOFT_INLINE
ws_size_t
winstl__get_LOGBRUSH(
    HBRUSH      hpal
,   LOGBRUSH*   pbr
)
{
    return winstl_C_get_LOGBRUSH(hpal, pbr);
}

/** \deprecated Use winstl_C_get_LOGFONT
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__get_LOGFONT, winstl_C_get_LOGFONT)
STLSOFT_INLINE
ws_size_t
winstl__get_LOGFONT(
    HFONT       hpal
,   LOGFONT*    pfnt
)
{
    return winstl_C_get_LOGFONT(hpal, pfnt);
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

#endif /* !WINSTL_INCL_WINSTL_WINDOW_H_GDI_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

