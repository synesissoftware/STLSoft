/* /////////////////////////////////////////////////////////////////////////
 * File:    stlsoft/inserters/ljust.hpp
 *
 * Purpose: ljust inserter.
 *
 * Created: 10th November 2026
 * Updated: 14th November 2026
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2026, Matthew Wilson and Synesis Information Systems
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


/** \file stlsoft/inserters/ljust.hpp
 *
 * \brief [C++] Definition of the stlsoft::ljust inserter
 *   (\ref group__library__Inserters "Inserters" Library).
 */

#ifndef STLSOFT_INCL_STLSOFT_INSERTERS_HPP_LJUST
#define STLSOFT_INCL_STLSOFT_INSERTERS_HPP_LJUST

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_LJUST_MAJOR      1
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_LJUST_MINOR      0
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_LJUST_REVISION   1
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_LJUST_EDIT       1
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#ifndef STLSOFT_INCL_STLSOFT_H_STLSOFT
# include <stlsoft/stlsoft.h>
#endif /* !STLSOFT_INCL_STLSOFT_H_STLSOFT */
#ifdef STLSOFT_TRACE_INCLUDE
# pragma message(__FILE__)
#endif /* STLSOFT_TRACE_INCLUDE */

#ifndef STLSOFT_INCL_IOMANIP
# define STLSOFT_INCL_IOMANIP
# include <iomanip>
#endif /* !STLSOFT_INCL_IOMANIP */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef STLSOFT_NO_NAMESPACE
namespace stlsoft {
#endif /* STLSOFT_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * types
 */

template <ss_typename_param_k T_string>
class ljuster
{
public: // types

public: // construction
    ljuster(
        int             width
    ,   T_string const& str
    )
        : Width(width)
        , Str(str)
    {}

public: // fields
    int const       Width;
    T_string const& Str;
};

template<
    ss_typename_param_k T_stream
,   ss_typename_param_k T_string
>
T_stream&
operator <<(
    T_stream&               stm
,   ljuster<T_string> const lj
)
{
    std::ios_base::fmtflags const original_flags = stm.flags();

    stm
        << std::left
        << std::setw(lj.Width)
        << lj.Str
        ;

    stm.flags(original_flags);

    return stm;
}

/* T.B.C.
 *
 * \param width T.B.C.;
 * \param str T.B.C.;
 */
template <ss_typename_param_k T_string>
inline
ljuster<T_string>
ljust(
    int             width
,   T_string const& str
)
{
    return ljuster<T_string>(width, str);
}


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef STLSOFT_NO_NAMESPACE
} // namespace stlsoft
#endif /* STLSOFT_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * inclusion control
 */

#ifdef STLSOFT_PPF_pragma_message_SUPPORT
# pragma once
#endif /* STLSOFT_PPF_pragma_message_SUPPORT */

#endif /* !STLSOFT_INCL_STLSOFT_INSERTERS_HPP_LJUST */

/* ///////////////////////////// end of file //////////////////////////// */

