/* /////////////////////////////////////////////////////////////////////////
 * File:    winstl/shell/memory/functions.h
 *
 * Purpose: Shell memory functions.
 *
 * Created: 2nd March 1996
 * Updated: 12th December 2026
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


/** \file winstl/shell/memory/functions.h
 *
 * \brief [C, C++] Shell memory functions
 *   (\ref group__library__Memory "Memory" Library).
 */

#ifndef WINSTL_INCL_WINSTL_SHELL_MEMORY_H_FUNCTIONS
#define WINSTL_INCL_WINSTL_SHELL_MEMORY_H_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define WINSTL_VER_WINSTL_SHELL_MEMORY_H_FUNCTIONS_MAJOR       6
# define WINSTL_VER_WINSTL_SHELL_MEMORY_H_FUNCTIONS_MINOR       0
# define WINSTL_VER_WINSTL_SHELL_MEMORY_H_FUNCTIONS_REVISION    13
# define WINSTL_VER_WINSTL_SHELL_MEMORY_H_FUNCTIONS_EDIT        77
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

#ifndef STLSOFT_INCL_H_SHLOBJ
# define STLSOFT_INCL_H_SHLOBJ
# include <shlobj.h>
#endif /* !STLSOFT_INCL_H_SHLOBJ */

#ifndef WINSTL_INCL_WINSTL_API_external_h_ErrorHandling
# include <winstl/api/external/ErrorHandling.h>
#endif /* !WINSTL_INCL_WINSTL_API_external_h_ErrorHandling */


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

/** [C] Allocates a block of shell memory.
 *
 * \ingroup group__library__Memory
 *
 * This function uses the shell allocator to allocate a memory block.
 *
 * \param cb The size, in bytes, of the memory block to be allocated;
 *
 * \return Pointer to the allocated memory block, or \c nullptr if the
 *   request failed.
 *
 * \note On failure, the function will set the thread error information,
 *   which may be retrieved by the Win32 API function
 *   <code>::GetLastError()</code>.
 *
 * \note [C++] This function is wrapped by the winstl::SHMemAlloc()
 *   function.
 */
STLSOFT_INLINE
void*
winstl_C_SHMemAlloc(ws_size_t cb)
{
    LPMALLOC    lpmalloc;
    void*       pv;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(&lpmalloc);

    if (SUCCEEDED(hr))
    {
        pv = WINSTL_ITF_CALL(lpmalloc)->Alloc(WINSTL_ITF_THIS(lpmalloc) cb);
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));

        if (NULL == pv)
        {
            WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        }
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        pv = NULL;
    }

    return pv;
}

/** [C] Deallocates a block of shell memory previously allocated by a call
 * to winstl_C_SHMemAlloc(), winstl_C_SHMemRealloc() or through the
 * <code>IMalloc::Alloc()</code> or <code>IMalloc::Realloc()</code> methods
 * on the shell allocator (obtained via <code>SHGetMalloc()</code>).
 *
 * \ingroup group__library__Memory
 *
 * This function uses the shell allocator to free a memory block.
 *
 * \param pv Pointer to the memory block to be deallocated;
 *
 * \note On failure, the function will set the thread error information,
 *   which may be retrieved by the Win32 API function
 *   <code>::GetLastError()</code>.
 *
 * \note [C++] This function is wrapped by the winstl::SHMemFree() function.
 */
STLSOFT_INLINE
void
winstl_C_SHMemFree(void* pv)
{
    LPMALLOC    lpmalloc;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(&lpmalloc);

    if (SUCCEEDED(hr))
    {
        WINSTL_ITF_CALL(lpmalloc)->Free(WINSTL_ITF_THIS(lpmalloc) pv);
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
    }
}

#if defined(STLSOFT_COMPILER_IS_GCC) && \
    __GNUC__ < 4 && \
    __GNUC_MINOR__ < 3

/* GCC pre 3.3 contains an invalid definition of IMalloc, where
 * the Realloc() method is called ReAlloc().
 *
 * We use a bit of casting to get round it here.
 */

# undef INTERFACE
# define INTERFACE                                          IMallocGcc32
DECLARE_INTERFACE_(IMallocGcc32,IUnknown)
{
    STDMETHOD(QueryInterface)(THIS_ REFIID,PVOID*) PURE;
    STDMETHOD_(ULONG,AddRef)(THIS) PURE;
    STDMETHOD_(ULONG,Release)(THIS) PURE;
    STDMETHOD_(void*,Alloc)(THIS_ ULONG) PURE;
    STDMETHOD_(void*,Realloc)(THIS_ void*,ULONG) PURE;
    STDMETHOD_(void,Free)(THIS_ void*) PURE;
    STDMETHOD_(ULONG,GetSize)(THIS_ void*) PURE;
    STDMETHOD_(int,DidAlloc)(THIS_ void*) PURE;
    STDMETHOD_(void,HeapMinimize)(THIS) PURE;
};
#endif /* compiler */



/** [C] Reallocates a block of shell memory.
 *
 * \ingroup group__library__Memory
 *
 * This function uses the shell allocator to reallocate a memory block.
 *
 * \param pv Pointer to the memory block to be reallocated. Can be
 *   \c nullptr, in which case the function acts like SHMemAlloc();
 * \param cb The size, in bytes, of the memory block to be reallocated. Can
 *   be 0, in which case the function acts like SHMemFree() (if pv is not
 *   \c nullptr), or like SHMemAlloc() (if pv is \c nullptr);
 *
 * \return Pointer to the allocated memory block, or \c nullptr if the
 *   request failed or cb is 0 and pv is not \c nullptr. If the request
 *   fails (including when <code>SHGetMalloc</code> fails) and pv was not
 *   \c nullptr, the original block remains allocated and valid. The
 *   caller must continue to use (and eventually free) pv.
 *
 * \note On a failed resize (\c nullptr return with non-null pv and non-zero
 *   cb), the original block is unchanged and still allocated. The function
 *   sets the thread error information, which may be retrieved by the Win32
 *   API function <code>::GetLastError()</code>.
 *
 * \note [C++] This function is wrapped by the winstl::SHMemRealloc()
 *   function.
 */

STLSOFT_INLINE
void*
winstl_C_SHMemRealloc(
    void*       pv
,   ws_size_t   cb
)
{
#if defined(STLSOFT_COMPILER_IS_GCC) && \
    __GNUC__ < 4 && \
    __GNUC_MINOR__ < 3

    IMallocGcc32    *lpmalloc;
#else /* ? compiler */
    LPMALLOC        lpmalloc;
#endif /* compiler */
    void            *pvNew;
    HRESULT         hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(stlsoft_reinterpret_cast(LPMALLOC*, &lpmalloc));

    if (SUCCEEDED(hr))
    {
        pvNew = WINSTL_ITF_CALL(lpmalloc)->Realloc(WINSTL_ITF_THIS(lpmalloc) pv, cb);
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));

        if (NULL == pvNew &&
            0 != cb &&
            NULL != pv)
        {
            WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(ERROR_NOT_ENOUGH_MEMORY);
        }
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        pvNew = NULL;
    }

    return pvNew;
}

/** [C] Gives the size of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function returns the size of a memory block relative to the shell
 * allocator, as per <code>IMalloc::GetSize()</code>.
 *
 * \param pv Pointer to the memory block;
 *
 * \return The size of the memory block (in bytes). A zero-length block
 *   returns \c 0. If <code>SHGetMalloc</code> fails, returns
 *   <code>(ws_size_t)-1</code> and sets the last-error to the failure
 *   <code>HRESULT</code> (distinct from a zero-sized block).
 *
 * \note [C++] This function is wrapped by the winstl::SHMemGetSize()
 *   function.
 */
STLSOFT_INLINE
ws_size_t
winstl_C_SHMemGetSize(void* pv)
{
    LPMALLOC    lpmalloc;
    ws_size_t   ulRet;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(&lpmalloc);

    if (SUCCEEDED(hr))
    {
        ulRet = WINSTL_ITF_CALL(lpmalloc)->GetSize(WINSTL_ITF_THIS(lpmalloc) pv);
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        ulRet = stlsoft_static_cast(ws_size_t, -1);
    }

    return ulRet;
}

/** [C] Determines allocation ownership of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function returns a value indicating whether a memory block was
 * allocated by the shell allocator, as per
 * <code>IMalloc::DidAlloc()</code>.
 *
 * \param pv Pointer to the memory block;
 *
 * \return Result indicating ownership.
 * \retval 1 The memory block was allocated by the shell allocator;
 * \retval 0 The memory block was <i>not</i> allocated by the shell
 *   allocator;
 * \retval -1 Ownership cannot be determined (including when
 *   <code>SHGetMalloc</code> fails). On <code>SHGetMalloc</code> failure
 *   the last-error is set to the failure <code>HRESULT</code>. Treat
 *   \c -1 as non-ownership for free decisions (require \c 1 before
 *   freeing);
 *
 * \note [C++] This function is wrapped by the winstl::SHMemDidAlloc()
 *   function.
 */
STLSOFT_INLINE
ws_sint_t
winstl_C_SHMemDidAlloc(void* pv)
{
    LPMALLOC    lpmalloc;
    ws_sint_t   iRet;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(&lpmalloc);

    if (SUCCEEDED(hr))
    {
        iRet = WINSTL_ITF_CALL(lpmalloc)->DidAlloc(WINSTL_ITF_THIS(lpmalloc) pv);
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));
    }
    else
    {
        WINSTL_API_EXTERNAL_ErrorHandling_SetLastError(stlsoft_static_cast(DWORD, hr));
        iRet = -1;
    }

    return iRet;
}

/** [C] Minimises the heap.
 *
 * \ingroup group__library__Memory
 *
 * This function uses the shell allocator (from <code>SHGetMalloc()</code>)
 * to minimise the heap as much as possible by releasing unused memory to
 * the operating system, coalescing adjacent free blocks and committing free
 * pages, as per <code>IMalloc::HeapMinimize()</code>.
 *
 * \note [C++] This function is wrapped by the winstl::SHMemHeapMinimise()
 *   function.
 */
STLSOFT_INLINE
void
winstl_C_SHMemHeapMinimise(void)
{
    LPMALLOC    lpmalloc;
    HRESULT     hr  =   STLSOFT_NS_GLOBAL(SHGetMalloc)(&lpmalloc);

    if (SUCCEEDED(hr))
    {
        WINSTL_ITF_CALL(lpmalloc)->HeapMinimize(WINSTL_ITF_THIS0(lpmalloc));
        WINSTL_ITF_CALL(lpmalloc)->Release(WINSTL_ITF_THIS0(lpmalloc));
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
namespace winstl
{
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * C++ functions
 */

#ifdef __cplusplus

/** Allocates a block of shell memory.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemAlloc().
 *
 * \param cb The size, in bytes, of the memory block to be allocated;
 *
 * \return Pointer to the allocated memory block, or \c nullptr if the
 *   request failed.
 */
inline
void*
SHMemAlloc(ws_size_t cb)
{
    return winstl_C_SHMemAlloc(cb);
}

/** Deallocates a block of shell memory.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemFree().
 *
 * \param pv Pointer to the memory block to be deallocated;
 */
inline
void
SHMemFree(void* pv)
{
    winstl_C_SHMemFree(pv);
}

/** Changes the size of a previously allocated block of shell memory.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemRealloc().
 *
 * \param pv Pointer to the memory block to be reallocated. Can be
 *   \c nullptr, in which case the function acts like SHMemAlloc();
 * \param cb The size, in bytes, of the memory block to be reallocated. Can
 *   be 0, in which case the function acts like SHMemFree() (if pv is not
 *   \c nullptr), or like SHMemAlloc() (if pv is \c nullptr);
 *
 * \return Pointer to the allocated memory block, or \c nullptr if the
 *   request failed or cb is 0 and pv is not \c nullptr. See
 *   winstl_C_SHMemRealloc() for the failed-resize original-block contract.
 */
inline
void*
SHMemRealloc(
    void*       pv
,   ws_size_t   cb
)
{
    return winstl_C_SHMemRealloc(pv, cb);
}

/** Gives the size of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemGetSize().
 *
 * \param pv Pointer to the memory block;
 *
 * \return The size of the memory block (in bytes). See
 *   winstl_C_SHMemGetSize() for the <code>SHGetMalloc</code>-failure
 *   sentinel.
 */
inline
ws_size_t
SHMemGetSize(void* pv)
{
    return winstl_C_SHMemGetSize(pv);
}

/** Determines allocation ownership of a memory block.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemDidAlloc().
 *
 * \param pv Pointer to the memory block;
 *
 * \return Result indicating ownership.
 * \retval 1 The memory block was allocated by the shell allocator;
 * \retval 0 The memory block was <i>not</i> allocated by the shell
 *   allocator;
 * \retval -1 Ownership cannot be determined (including when
 *   <code>SHGetMalloc</code> fails);
 */
inline
ws_sint_t
SHMemDidAlloc(void* pv)
{
    return winstl_C_SHMemDidAlloc(pv);
}

/** Minimises the heap.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemHeapMinimise().
 */
inline
void
SHMemHeapMinimise()
{
    winstl_C_SHMemHeapMinimise();
}

/** Minimises the heap.
 *
 * \ingroup group__library__Memory
 *
 * This function is a wrapper for winstl_C_SHMemHeapMinimise().
 */
inline
void
SHMemHeapMinimize()
{
    winstl_C_SHMemHeapMinimise();
}
#endif /* __cplusplus */

/* /////////////////////////////////////////////////////////////////////////
 * backwards compatibility
 *
 * Retained, deprecated, until at least STLSoft 1.13. The compiler message
 * names the winstl_C_SHMem* function that the wrapper calls.
 */

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION

/** \deprecated Use winstl_C_SHMemAlloc
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemAlloc, winstl_C_SHMemAlloc)
STLSOFT_INLINE
void*
winstl__SHMemAlloc(ws_size_t cb)
{
    return winstl_C_SHMemAlloc(cb);
}

/** \deprecated Use winstl_C_SHMemFree
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemFree, winstl_C_SHMemFree)
STLSOFT_INLINE
void
winstl__SHMemFree(void* pv)
{
    winstl_C_SHMemFree(pv);
}

/** \deprecated Use winstl_C_SHMemRealloc
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemRealloc, winstl_C_SHMemRealloc)
STLSOFT_INLINE
void*
winstl__SHMemRealloc(
    void*       pv
,   ws_size_t   cb
)
{
    return winstl_C_SHMemRealloc(pv, cb);
}

/** \deprecated Use winstl_C_SHMemGetSize
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemGetSize, winstl_C_SHMemGetSize)
STLSOFT_INLINE
ws_size_t
winstl__SHMemGetSize(void* pv)
{
    return winstl_C_SHMemGetSize(pv);
}

/** \deprecated Use winstl_C_SHMemDidAlloc
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemDidAlloc, winstl_C_SHMemDidAlloc)
STLSOFT_INLINE
ws_sint_t
winstl__SHMemDidAlloc(void* pv)
{
    return winstl_C_SHMemDidAlloc(pv);
}

/** \deprecated Use winstl_C_SHMemHeapMinimise
 */
STLSOFT_DECLARE_FUNCTION_DEPRECATION_IN_FAVOUR_OF(winstl__SHMemHeapMinimise, winstl_C_SHMemHeapMinimise)
STLSOFT_INLINE
void
winstl__SHMemHeapMinimise(void)
{
    winstl_C_SHMemHeapMinimise();
}

#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */

/* /////////////////////////////////////////////////////////////////////////
 * inline
 */

#ifndef WINSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
} /* namespace winstl */
# else
} /* namespace stlsoft::winstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !WINSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !WINSTL_INCL_WINSTL_SHELL_MEMORY_H_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

