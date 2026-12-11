/* /////////////////////////////////////////////////////////////////////////
 * File:    stlsoft/conversion/byte_format_functions.hpp
 *
 * Purpose: Byte formatting functions.
 *
 * Created: 23rd July 2006
 * Updated: 10th December 2026}
 *
 * Home:    http://stlsoft.org/
 *
 * Copyright (c) 2019-2026, Matthew Wilson and Synesis Information Systems
 * Copyright (c) 2006-2019, Matthew Wilson and Synesis Software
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


/** \file stlsoft/conversion/byte_format_functions.hpp
 *
 * \brief [C++] Definition of the stlsoft::byte_format() function(s)
 *   (\ref group__library__Conversion "Conversion" Library).
 */

#ifndef STLSOFT_INCL_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS
#define STLSOFT_INCL_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS

#ifndef STLSOFT_DOCUMENTATION_SKIP_SECTION
# define STLSOFT_VER_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS_MAJOR     1
# define STLSOFT_VER_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS_MINOR     1
# define STLSOFT_VER_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS_REVISION  18
# define STLSOFT_VER_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS_EDIT      49
#endif /* !STLSOFT_DOCUMENTATION_SKIP_SECTION */


/* /////////////////////////////////////////////////////////////////////////
 * Auto-generation and compatibility
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#ifndef STLSOFT_INCL_STLSOFT_H_STLSOFT
# include <stlsoft/stlsoft.h>
#endif /* !STLSOFT_INCL_STLSOFT_H_STLSOFT */
#ifdef STLSOFT_TRACE_INCLUDE
# pragma message(__FILE__)
#endif /* STLSOFT_TRACE_INCLUDE */

#ifndef STLSOFT_INCL_STLSOFT_CONVERSION_HPP_SAP_CAST
# include <stlsoft/conversion/sap_cast.hpp>
#endif /* !STLSOFT_INCL_STLSOFT_CONVERSION_HPP_SAP_CAST */
#ifndef STLSOFT_INCL_STLSOFT_UTIL_STRING_H_SNPRINTF
# include <stlsoft/util/string/snprintf.h>
#endif /* !STLSOFT_INCL_STLSOFT_UTIL_STRING_H_SNPRINTF */

#ifndef STLSOFT_INCL_STLSOFT_API_internal_h_memfns
# include <stlsoft/api/internal/memfns.h>
#endif /* !STLSOFT_INCL_STLSOFT_API_internal_h_memfns */

#ifndef STLSOFT_INCL_STLSOFT_API_external_h_memfns
# include <stlsoft/api/external/memfns.h>
#endif /* !STLSOFT_INCL_STLSOFT_API_external_h_memfns */
#ifndef STLSOFT_INCL_STLSOFT_API_external_h_string
# include <stlsoft/api/external/string.h>
#endif /* !STLSOFT_INCL_STLSOFT_API_external_h_string */


/* /////////////////////////////////////////////////////////////////////////
 * namespace
 */

#ifndef STLSOFT_NO_NAMESPACE
namespace stlsoft
{
#endif /* STLSOFT_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * functions
 */

#ifndef STLSOFT_NO_NAMESPACE
namespace conversion
{
namespace format
{
namespace impl
{
#endif /* STLSOFT_NO_NAMESPACE */

# ifndef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF

inline char const* format_hex_chars(bool requestUppercaseAlpha)
{
    static const char   s_lower[] = "0123456789abcdef";
    static const char   s_upper[] = "0123456789ABCDEF";

    return requestUppercaseAlpha ? s_upper : s_lower;
}

/** Writes two hexadecimal characters for one byte.
 *
 * \param buff Array of two characters that receives the digits;
 * \param py Pointer to the byte. Must not be null;
 * \param requestUppercaseAlpha Selects A-F rather than a-f;
 *
 * \pre NULL != py
 */
inline void format_hex_uint8(char buff[2], ss_byte_t const* py, bool requestUppercaseAlpha)
{
    STLSOFT_ASSERT(NULL != py);

    const char*         bytes = format_hex_chars(requestUppercaseAlpha);
    const ss_uint8_t    byte0 = py[0];

    buff[1] = bytes[(byte0 >> 0) & 0x0f];
    buff[0] = bytes[(byte0 >> 4) & 0x0f];
}

inline void format_hex_uint16(char buff[4], ss_byte_t const* py, bool requestUppercaseAlpha, bool highByteFirst)
{
    const char*         bytes = format_hex_chars(requestUppercaseAlpha);
    const ss_uint8_t    byte0 = py[highByteFirst ? 1 : 0];
    const ss_uint8_t    byte1 = py[highByteFirst ? 0 : 1];

    buff[1] = bytes[(byte1 >> 0) & 0x0f];
    buff[0] = bytes[(byte1 >> 4) & 0x0f];

    buff[3] = bytes[(byte0 >> 0) & 0x0f];
    buff[2] = bytes[(byte0 >> 4) & 0x0f];
}

inline void format_hex_uint32(char buff[8], ss_byte_t const* py, bool requestUppercaseAlpha, bool highByteFirst)
{
    const char* bytes = format_hex_chars(requestUppercaseAlpha);
    const ss_uint8_t    byte0 = py[highByteFirst ? 3 : 0];
    const ss_uint8_t    byte1 = py[highByteFirst ? 2 : 1];
    const ss_uint8_t    byte2 = py[highByteFirst ? 1 : 2];
    const ss_uint8_t    byte3 = py[highByteFirst ? 0 : 3];

    buff[1] = bytes[(byte3 >> 0) & 0x0f];
    buff[0] = bytes[(byte3 >> 4) & 0x0f];

    buff[3] = bytes[(byte2 >> 0) & 0x0f];
    buff[2] = bytes[(byte2 >> 4) & 0x0f];

    buff[5] = bytes[(byte1 >> 0) & 0x0f];
    buff[4] = bytes[(byte1 >> 4) & 0x0f];

    buff[7] = bytes[(byte0 >> 0) & 0x0f];
    buff[6] = bytes[(byte0 >> 4) & 0x0f];
}

inline void format_hex_uint64(char buff[16], ss_byte_t const* py, bool requestUppercaseAlpha, bool highByteFirst)
{
#if 0
    format_hex_uint32(buff + (highByteFirst ? 8 : 0), py + (highByteFirst ? 0 : 4), requestUppercaseAlpha, highByteFirst);
    format_hex_uint32(buff + (highByteFirst ? 0 : 8), py + (highByteFirst ? 4 : 0), requestUppercaseAlpha, highByteFirst);
#else /* ? 0 */
    const char* bytes = format_hex_chars(requestUppercaseAlpha);
    const ss_uint8_t    byte0 = py[highByteFirst ? 7 : 0];
    const ss_uint8_t    byte1 = py[highByteFirst ? 6 : 1];
    const ss_uint8_t    byte2 = py[highByteFirst ? 5 : 2];
    const ss_uint8_t    byte3 = py[highByteFirst ? 4 : 3];
    const ss_uint8_t    byte4 = py[highByteFirst ? 3 : 4];
    const ss_uint8_t    byte5 = py[highByteFirst ? 2 : 5];
    const ss_uint8_t    byte6 = py[highByteFirst ? 1 : 6];
    const ss_uint8_t    byte7 = py[highByteFirst ? 0 : 7];

    buff[1] = bytes[(byte7 >> 0) & 0x0f];
    buff[0] = bytes[(byte7 >> 4) & 0x0f];

    buff[3] = bytes[(byte6 >> 0) & 0x0f];
    buff[2] = bytes[(byte6 >> 4) & 0x0f];

    buff[5] = bytes[(byte5 >> 0) & 0x0f];
    buff[4] = bytes[(byte5 >> 4) & 0x0f];

    buff[7] = bytes[(byte4 >> 0) & 0x0f];
    buff[6] = bytes[(byte4 >> 4) & 0x0f];

    buff[9] = bytes[(byte3 >> 0) & 0x0f];
    buff[8] = bytes[(byte3 >> 4) & 0x0f];

    buff[11] = bytes[(byte2 >> 0) & 0x0f];
    buff[10] = bytes[(byte2 >> 4) & 0x0f];

    buff[13] = bytes[(byte1 >> 0) & 0x0f];
    buff[12] = bytes[(byte1 >> 4) & 0x0f];

    buff[15] = bytes[(byte0 >> 0) & 0x0f];
    buff[14] = bytes[(byte0 >> 4) & 0x0f];
#endif /* 0 */
}

inline void format_hex_uint128(char buff[32], ss_byte_t const* py, bool requestUppercaseAlpha, bool highByteFirst)
{
    format_hex_uint64(buff + 0, py + (highByteFirst ? 0 : 8), requestUppercaseAlpha, highByteFirst);
    format_hex_uint64(buff + 16, py + (highByteFirst ? 8 : 0), requestUppercaseAlpha, highByteFirst);
}

inline void format_hex_uint256(char buff[64], ss_byte_t const* py, bool requestUppercaseAlpha, bool highByteFirst)
{
    format_hex_uint128(buff + 0, py + (highByteFirst ? 0 : 16), requestUppercaseAlpha, highByteFirst);
    format_hex_uint128(buff + 32, py + (highByteFirst ? 16 : 0), requestUppercaseAlpha, highByteFirst);
}
# endif /* !STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */


#ifndef STLSOFT_NO_NAMESPACE
} // namespace impl
} // namespace conversion
} // namespace format
#endif /* STLSOFT_NO_NAMESPACE */

/** Formats the contents of a contiguous block of memory into
 *    hexadecimal text, optionally aligning into groups and/or lines.
 *
 * \ingroup group__library__Conversion
 *
 * \param pv Pointer to the block
 * \param cb Number of bytes in the block
 * \param buff Pointer to the destination character buffer to receive the
 *   formatted contents
 * \param cchBuff Number of character spaces available in the buffer
 * \param byteGrouping Number of bytes in a group. Must be 0, 1, 2, 4, 8, 16
 *   or 32. If 0, is reevaluated to sizeof(int)
 * \param groupSeparator Group separator. If \c nullptr, defaults to ""
 * \param groupsPerLine Number of groups per line. Ignored when
 *   \c lineSeparator is \c nullptr or empty (there is then a single logical
 *   line and group separators are still written between groups);
 * \param lineSeparator Line separator. If \c nullptr or empty, no line
 *   separation is done — group separators continue between every pair of
 *   groups;
 *
 * \note If there is room for it (i.e. the result is shorter than
 *   \c cchBuff, which includes the case of an empty block, \c cb == 0), the
 *   result is terminated with a NUL character, which is not counted in the
 *   return value
 *
 * \return If sufficient space was available, then the number of characters
 *   written to the buffer. Otherwise, returns a size that is guaranteed to
 *   be large enough to write the result. If the required size cannot be
 *   represented in \c ss_size_t (arithmetic overflow), returns the maximum
 *   value of \c ss_size_t.
 */
inline
ss_size_t
format_bytes(
    void const* pv
,   ss_size_t   cb
,   char*       buff
,   ss_size_t   cchBuff
,   ss_size_t   byteGrouping
,   char const* groupSeparator
,   int         groupsPerLine   =   -1
,   char const* lineSeparator   =   "\n"
) STLSOFT_NOEXCEPT
/*
,   int         flags           =   format::lowercase | format::highByteFirst
 */
{
    STLSOFT_ASSERT( 0 == byteGrouping
                ||  1 == byteGrouping
                ||  2 == byteGrouping
                ||  4 == byteGrouping
                ||  8 == byteGrouping
                ||  16 == byteGrouping
                ||  32 == byteGrouping);

#ifdef STLSOFT_DEBUG
    STLSOFT_API_INTERNAL_memfns_memset(buff, '~', cchBuff);
#endif /* STLSOFT_DEBUG */

    if (0 == cb)
    {
        if (0 != cchBuff)
        {
            0[buff] = '\0';
        }

        return 0;
    }
    else
    {
        if (0 == byteGrouping)
        {
            byteGrouping = sizeof(int);
        }

        const ss_size_t cchSeparator        =   (NULL == groupSeparator) ? (groupSeparator = "", 0) : ::strlen(groupSeparator);
        const ss_size_t cchLineSeparator    =   (NULL == lineSeparator) ? 0 : ::strlen(lineSeparator);
        const ss_size_t size_max            =   ~static_cast<ss_size_t>(0);
        /* A null or empty lineSeparator means no line breaks. Do not wrap
         * (and therefore do not drop the group separator) at groupsPerLine
         * boundaries — otherwise the last group of a "line" runs into the
         * first of the next.
         *
         * groupsPerLine is an int. Values < 1 disable line separation. The
         * default -1, once converted to ss_size_t at the wrap check, is far
         * larger than any groupIndex, so it deliberately never matches.
         */
        const bool      doLineSeparation    =   groupsPerLine >= 1 && 0 != cchLineSeparator;
        ss_size_t       numGroups;
        ss_size_t       numLines;
        ss_size_t       size;

        if (cb > size_max - (byteGrouping - 1))
        {
            return size_max;
        }

        numGroups = (cb + (byteGrouping - 1)) / byteGrouping;

        if (!doLineSeparation)
        {
            numLines = 1;
        }
        else
        {
            ss_size_t const gpl = static_cast<ss_size_t>(groupsPerLine);

            if (numGroups > size_max - (gpl - 1))
            {
                return size_max;
            }

            numLines = (numGroups + (gpl - 1)) / gpl;
        }

        {
            ss_size_t const numLineSeparators = numLines - 1;
            ss_size_t const hexDigitsPerGroup = 2 * byteGrouping;

            if (cchSeparator > size_max - hexDigitsPerGroup)
            {
                return size_max;
            }

            {
                ss_size_t const charsPerGroup = cchSeparator + hexDigitsPerGroup;

                if (0 != numGroups && charsPerGroup > size_max / numGroups)
                {
                    return size_max;
                }

                size = numGroups * charsPerGroup;
            }

            if (0 != numLineSeparators)
            {
                if (0 != cchLineSeparator && cchLineSeparator > size_max / numLineSeparators)
                {
                    return size_max;
                }

                {
                    ss_size_t const lineSepTotal = numLineSeparators * cchLineSeparator;

                    if (lineSepTotal > size_max - size)
                    {
                        return size_max;
                    }

                    size += lineSepTotal;
                }
            }

            if (0 != cchSeparator && cchSeparator > size_max / numLines)
            {
                return size_max;
            }

            {
                ss_size_t const trimSeparators = numLines * cchSeparator;

                if (trimSeparators > size)
                {
                    return size_max;
                }

                size -= trimSeparators;
            }
        }

        if (size_max != size && size <= cchBuff)
        {
            byte_t          remaining[32];
            byte_t const*   py =   static_cast<byte_t const*>(pv);
            ss_size_t       lineIndex;
            ss_size_t       groupIndex;

            for (lineIndex = 0, groupIndex = 0; 0 != cb; py += byteGrouping)
            {
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                /* snprintf() writes a NUL. An exact-sized caller buffer has
                 * no room for it, so the digits are formatted here and then
                 * copied.
                 */
                int     cch;
                char    hex_[65];
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */

                if (cb < byteGrouping)
                {
                    STLSOFT_API_EXTERNAL_memfns_memcpy(&remaining[0], py, cb);
                    STLSOFT_API_EXTERNAL_memfns_memset(&remaining[0] + cb, 0x00, STLSOFT_NUM_ELEMENTS(remaining) - cb);

                    py = &remaining[0];
                    cb = byteGrouping;  // Cause iteration to complete cleanly after this round
                }


#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF

# if defined(STLSOFT_COMPILER_IS_GCC)

                typedef unsigned        int8x_t;
# else /* ? compiler */

                typedef uint32_t        int8x_t;
# endif /* compiler */
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */

# ifndef STLSOFT_NO_NAMESPACE
                using ::stlsoft::conversion::format::impl::format_hex_uint8;
                using ::stlsoft::conversion::format::impl::format_hex_uint16;
                using ::stlsoft::conversion::format::impl::format_hex_uint32;
                using ::stlsoft::conversion::format::impl::format_hex_uint64;
                using ::stlsoft::conversion::format::impl::format_hex_uint128;
                using ::stlsoft::conversion::format::impl::format_hex_uint256;
# endif /* STLSOFT_NO_NAMESPACE */

                bool const  requestUppercaseAlpha   =   false;
                bool const  highByteFirst           =   false;
#endif

                switch (byteGrouping)
                {
                    default:
                        STLSOFT_MESSAGE_ASSERT(0, "invalid byte grouping");
                        cb = 0;
                        break;
                    case    1:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%02x" /* : "%04X" */
                                        ,   *sap_cast<uint8_t const*>(py)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint8(buff, py, requestUppercaseAlpha);
                        buff    +=  2;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  1;
                        break;
                    case    2:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%04x" /* : "%04X" */
                                        ,   *sap_cast<uint16_t const*>(py)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint16(buff, py, requestUppercaseAlpha, highByteFirst);
                        buff    +=  4;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  2;
                        break;
                    case    4:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%08x" /* : "%08X" */
                                        ,   *(sap_cast<int8x_t const*>(py) + 0)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint32(buff, py, requestUppercaseAlpha, highByteFirst);
                        buff    +=  8;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  4;
                        break;
                    case    8:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%08x%08x" /* : "%08X%08X" */
                                        ,   *(sap_cast<int8x_t const*>(py) + 1)
                                        ,   *(sap_cast<int8x_t const*>(py) + 0)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint64(buff, py, requestUppercaseAlpha, highByteFirst);
                        buff    +=  16;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  8;
                        break;
                    case    16:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%08x%08x%08x%08x" /* : "%08X%08X%08X%08X" */
                                        ,   *(sap_cast<int8x_t const*>(py) + 3)
                                        ,   *(sap_cast<int8x_t const*>(py) + 2)
                                        ,   *(sap_cast<int8x_t const*>(py) + 1)
                                        ,   *(sap_cast<int8x_t const*>(py) + 0)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint128(buff, py, requestUppercaseAlpha, highByteFirst);
                        buff    +=  32;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  16;
                        break;
                    case    32:
#ifdef STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF
                        cch     =   stlsoft_C_snprintf(
                                            hex_, STLSOFT_NUM_ELEMENTS(hex_)
                                        ,   /* (0 == uppercaseHex) ? */ "%08x%08x%08x%08x%08x%08x%08x%08x" /* : "%08X%08X%08X%08X%08X%08X%08X%08X" */
                                        ,   *(sap_cast<int8x_t const*>(py) + 7)
                                        ,   *(sap_cast<int8x_t const*>(py) + 6)
                                        ,   *(sap_cast<int8x_t const*>(py) + 5)
                                        ,   *(sap_cast<int8x_t const*>(py) + 4)
                                        ,   *(sap_cast<int8x_t const*>(py) + 3)
                                        ,   *(sap_cast<int8x_t const*>(py) + 2)
                                        ,   *(sap_cast<int8x_t const*>(py) + 1)
                                        ,   *(sap_cast<int8x_t const*>(py) + 0)
                                        );
                        STLSOFT_API_EXTERNAL_memfns_memcpy(buff, hex_, static_cast<ss_size_t>(cch));
                        buff    +=  cch;
#else /* ? STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        format_hex_uint256(buff, py, requestUppercaseAlpha, highByteFirst);
                        buff    +=  64;
#endif /* STLSOFT_CONVERSION_BYTE_FORMAT_FUNCTIONS_USE_SPRINTF */
                        cb      -=  32;
                        break;
                }

                if (doLineSeparation && static_cast<ss_size_t>(groupsPerLine) == ++groupIndex)
                {
                    if (++lineIndex < numLines)
                    {
                        STLSOFT_API_INTERNAL_memfns_memcpy(buff, lineSeparator, cchLineSeparator * sizeof(char));

                        buff += cchLineSeparator;
                    }

                    groupIndex = 0;
                }
                else if (0 != cb)
                {
                    STLSOFT_API_EXTERNAL_memfns_memcpy(buff, groupSeparator, cchSeparator * sizeof(char));

                    buff += cchSeparator;
                }
            }

            if (size < cchBuff)
            {
                0[buff] = '\0';
            }
        }

        return size;
    }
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

#endif /* !STLSOFT_INCL_STLSOFT_CONVERSION_HPP_BYTE_FORMAT_FUNCTIONS */

/* ///////////////////////////// end of file //////////////////////////// */

