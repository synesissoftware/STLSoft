/* /////////////////////////////////////////////////////////////////////////
 * File:    stlsoft/inserters/mjust.hpp
 *
 * Purpose: mjust inserter.
 *
 * Created: 15th November 2026
 * Updated: 15th November 2026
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


/** \file stlsoft/inserters/mjust.hpp
 *
 * \brief [C++] Definition of the stlsoft::mjust inserter
 *   (\ref group__library__Inserters "Inserters" Library).
 */

#ifndef STLSOFT_INCL_STLSOFT_INSERTERS_HPP_MJUST
#define STLSOFT_INCL_STLSOFT_INSERTERS_HPP_MJUST

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_MJUST_MAJOR      1
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_MJUST_MINOR      0
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_MJUST_REVISION   1
# define STLSOFT_VER_STLSOFT_INSERTERS_HPP_MJUST_EDIT       1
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
#ifndef STLSOFT_INCL_SSTREAM
# define STLSOFT_INCL_SSTREAM
# include <sstream>
#endif /* !STLSOFT_INCL_SSTREAM */
#ifndef STLSOFT_INCL_STRING
# define STLSOFT_INCL_STRING
# include <string>
#endif /* !STLSOFT_INCL_STRING */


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
class mjuster
{
public: // types

public: // construction
    mjuster(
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
,   mjuster<T_string> const mj
)
{
    typedef ss_typename_type_k T_stream::char_type          char_t;
    typedef ss_typename_type_k T_stream::traits_type        traits_t;
    typedef std::basic_ostringstream<
        char_t
    ,   traits_t
    >                                                       ostringstream_t;
    typedef std::basic_string<
        char_t
    ,   traits_t
    >                                                       string_t;

    ostringstream_t tmp;

    tmp.flags(stm.flags());
    tmp.precision(stm.precision());
    tmp.fill(stm.fill());
    tmp.imbue(stm.getloc());

    tmp << mj.Str;

    string_t const  text    =   tmp.str();
    size_t const    cch     =   text.size();

    std::ios_base::fmtflags const original_flags = stm.flags();

    if (mj.Width > 0 &&
        size_t(mj.Width) > cch)
    {
        size_t const    pad     =   size_t(mj.Width) - cch;
        size_t const    left    =   pad / 2;
        size_t const    right   =   pad - left;

        if (0 != left)
        {
            stm << std::right << std::setw(int(left)) << stm.fill();
        }

        stm.write(text.data(), std::streamsize(cch));

        if (0 != right)
        {
            stm << std::right << std::setw(int(right)) << stm.fill();
        }
    }
    else
    {
        stm.write(text.data(), std::streamsize(cch));
    }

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
mjuster<T_string>
mjust(
    int             width
,   T_string const& str
)
{
    return mjuster<T_string>(width, str);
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

#endif /* !STLSOFT_INCL_STLSOFT_INSERTERS_HPP_MJUST */

/* ///////////////////////////// end of file //////////////////////////// */

