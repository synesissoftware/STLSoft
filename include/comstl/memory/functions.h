/* /////////////////////////////////////////////////////////////////////////
 * File:    comstl/memory/functions.h
 *
 * Purpose: COM memory functions.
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


/** \file comstl/memory/functions.h
 *
 * \brief [C, C++] COM memory functions
 *   (\ref group__library__Memory "Memory" Library).
 */

#ifndef COMSTL_INCL_COMSTL_MEMORY_H_FUNCTIONS
#define COMSTL_INCL_COMSTL_MEMORY_H_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define COMSTL_VER_COMSTL_MEMORY_H_FUNCTIONS_MAJOR     4
# define COMSTL_VER_COMSTL_MEMORY_H_FUNCTIONS_MINOR     2
# define COMSTL_VER_COMSTL_MEMORY_H_FUNCTIONS_REVISION  1
# define COMSTL_VER_COMSTL_MEMORY_H_FUNCTIONS_EDIT      67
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

#ifndef WINSTL_INCL_WINSTL_API_external_h_ErrorHandling
# include <winstl/api/external/ErrorHandling.h>
#endif /* !WINSTL_INCL_WINSTL_API_external_h_ErrorHandling */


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

/** [C] Gives the size of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function returns the size of a memory block relative to the COM task
 * allocator, as per <code>IMalloc::GetSize()</code>.
 *
 * \param pv Pointer to the memory block
 * \return The size of the memory block (in bytes). A zero-length block
 *   returns \c 0. If <code>CoGetMalloc</code> fails, returns
 *   <code>(cs_size_t)-1</code> and sets the last-error to the failure
 *   <code>HRESULT</code> (distinct from a zero-sized block).
 *
 * \note [C++] This function is wrapped by the comstl::CoTaskMemGetSize()
 *   function.
 */
STLSOFT_INLINE
cs_size_t
comstl_C_CoTaskMemGetSize(void* pv)
{
    LPMALLOC    lpmalloc;
    cs_size_t   ulRet;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(CoGetMalloc)(MEMCTX_TASK, &lpmalloc);

    if (SUCCEEDED(hr))
    {
        ulRet = COMSTL_ITF_CALL(lpmalloc)->GetSize(COMSTL_ITF_THIS(lpmalloc) pv);
        COMSTL_ITF_CALL(lpmalloc)->Release(COMSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        ulRet = stlsoft_static_cast(cs_size_t, -1);
    }

    return ulRet;
}

/** [C] Determines allocation ownership of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function returns a value indicating whether a memory block was
 * allocated by the COM task allocator, as per
 * <code>IMalloc::DidAlloc()</code>.
 *
 * \param pv Pointer to the memory block
 * \return Result indicating ownership
 * \retval 1 The memory block was allocated by the task allocator
 * \retval 0 The memory block was <i>not</i> allocated by the task allocator
 * \retval -1 Ownership cannot be determined (including when
 *   <code>CoGetMalloc</code> fails). On <code>CoGetMalloc</code> failure the
 *   last-error is set to the failure <code>HRESULT</code>; treat \c -1 as
 *   non-ownership for free/destroy decisions (require \c 1 before freeing).
 *
 * \note [C++] This function is wrapped by the comstl::CoTaskMemDidAlloc()
 *   function.
 */
STLSOFT_INLINE
cs_sint_t
comstl_C_CoTaskMemDidAlloc(void* pv)
{
    LPMALLOC    lpmalloc;
    cs_sint_t   iRet;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(CoGetMalloc)(MEMCTX_TASK, &lpmalloc);

    if (SUCCEEDED(hr))
    {
        iRet = COMSTL_ITF_CALL(lpmalloc)->DidAlloc(COMSTL_ITF_THIS(lpmalloc) pv);
        COMSTL_ITF_CALL(lpmalloc)->Release(COMSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        iRet = -1;
    }

    return iRet;
}

/** [C] Minimises the heap
 *
 * \ingroup group__library__Memory
 *
 * This function minimises the heap as much as possible by releasing unused
 * memory to the operating system, coalescing adjacent free blocks and
 * committing free pages, as as per <code>IMalloc::HeapMinimize()</code>.
 *
 * \note [C++] This function is wrapped by the comstl::CoTaskMemHeapMinimise()
 *   function.
 */
STLSOFT_INLINE
void
comstl_C_CoTaskMemHeapMinimise(void)
{
    LPMALLOC    lpmalloc;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(CoGetMalloc)(MEMCTX_TASK, &lpmalloc);

    if (SUCCEEDED(hr))
    {
        COMSTL_ITF_CALL(lpmalloc)->HeapMinimize(COMSTL_ITF_THIS0(lpmalloc));
        COMSTL_ITF_CALL(lpmalloc)->Release(COMSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
    }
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

/** Gives the size of a memory block
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for comstl_C_CoTaskMemGetSize().
 *
 * \param pv Pointer to the memory block
 * \return The size of the memory block (in bytes)
 */
inline
cs_size_t
CoTaskMemGetSize(void* pv)
{
    return comstl_C_CoTaskMemGetSize(pv);
}

/** Determines allocation ownership of a memory block
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for comstl_C_CoTaskMemDidAlloc().
 *
 * \param pv Pointer to the memory block
 * \return Result indicating ownership
 * \retval 1 The memory block was allocated by the task allocator
 * \retval 0 The memory block was <i>not</i> allocated by the task allocator
 * \retval -1 CoTaskMemDidAlloc() cannot determine whether the memory block was allocated by the task allocator
 */
inline
cs_sint_t
CoTaskMemDidAlloc(void* pv)
{
    return comstl_C_CoTaskMemDidAlloc(pv);
}

/** Minimises the heap
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for comstl_C_CoTaskMemHeapMinimise().
 */
inline
void
CoTaskMemHeapMinimise()
{
    comstl_C_CoTaskMemHeapMinimise();
}

/** Minimises the heap
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for comstl_C_CoTaskMemHeapMinimise().
 */
inline
void
CoTaskMemHeapMinimize()
{
    comstl_C_CoTaskMemHeapMinimise();
}
#endif /* __cplusplus */


/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the comstl_C_CoTaskMem* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use comstl_C_CoTaskMemGetSize
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__CoTaskMemGetSize, comstl_C_CoTaskMemGetSize)
STLSOFT_INLINE
cs_size_t
comstl__CoTaskMemGetSize(void* pv)
{
    return comstl_C_CoTaskMemGetSize(pv);
}

/** \deprecated Use comstl_C_CoTaskMemDidAlloc
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__CoTaskMemDidAlloc, comstl_C_CoTaskMemDidAlloc)
STLSOFT_INLINE
cs_sint_t
comstl__CoTaskMemDidAlloc(void* pv)
{
    return comstl_C_CoTaskMemDidAlloc(pv);
}

/** \deprecated Use comstl_C_CoTaskMemHeapMinimise
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(comstl__CoTaskMemHeapMinimise, comstl_C_CoTaskMemHeapMinimise)
STLSOFT_INLINE
void
comstl__CoTaskMemHeapMinimise(void)
{
    comstl_C_CoTaskMemHeapMinimise();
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
} /* namespace stlsoft::comstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !COMSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !COMSTL_INCL_COMSTL_MEMORY_H_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

