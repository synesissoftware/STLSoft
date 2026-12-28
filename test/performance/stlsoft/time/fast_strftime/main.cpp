/* /////////////////////////////////////////////////////////////////////////
 * File:    test/performance/stlsoft/time/fast_strftime/main.cpp
 *
 * Purpose: Perf-test comparing `stlsoft::fast_strftime()` with
 *          `strftime()`.
 *
 * Created: 22nd November 2026
 * Updated: 8th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/time/fast_strftime.hpp>

#if __cplusplus >= 201103L
# include <stlsoft/diagnostics/std_chrono_hrc_stopwatch.hpp>
#else
# include <platformstl/diagnostics/stopwatch.hpp>
#endif /* C++11+ */
#include <stlsoft/conversion/number/grouping_functions.hpp>

#include "perf_group_gaps.hpp"

#include <iomanip>
#include <iostream>
#include <string>

#include <stdlib.h>
#include <string.h>
#include <time.h>


/* /////////////////////////////////////////////////////////////////////////
 * types
 */

#if __cplusplus >= 201103L

typedef stlsoft::std_chrono_hrc_stopwatch                   stopwatch_t;
#else

typedef platformstl::stopwatch                              stopwatch_t;
#endif /* C++11+ */
typedef stopwatch_t::interval_type                          interval_t;

using stlsoft::ss_sint64_t;
using stlsoft::ss_size_t;


/* /////////////////////////////////////////////////////////////////////////
 * constants
 */

namespace {

    ss_size_t const NUM_ITERATIONS  = 200000;
    ss_size_t const DEST_N          = 128;
    int const       FN_COL          = 22;
    int const       SC_COL          = 28;
    int const       NS_COL          = 16;
    int const       AN_COL          = 16;

    /* 22 Nov 2026 15:12:00. Digits are two wide, so %# is not exercised. */
    struct tm       when_norm;

    /* 5 Jan 2026 09:05:05. Month, day, hour, minute, and second all have a
     * leading zero, so %# takes the one-digit append.
     */
    struct tm       when_small;

    /* Year 10000. %Y leaves the tens table and uses try_append_decimal_().
     * tm_year 8100 is inside the debug assert (tm_year < 9900).
     */
    struct tm       when_wide;

    /* UCRT strftime() treats tm_year outside [-1900, 8099] as an invalid
     * parameter, and the handler terminates the process. Year 10000 is
     * tm_year 8100, so MSVC does not time strftime().
     */
#if defined(STLSOFT_COMPILER_IS_MSVC)
    bool const      time_crt_wide_year = false;
#else /* ? STLSOFT_COMPILER_IS_MSVC */
    bool const      time_crt_wide_year = true;
#endif /* STLSOFT_COMPILER_IS_MSVC */

    /* No conversions. A format-length pre-pass is a second walk of these
     * 120 characters. 120 plus a NUL fits in DEST_N.
     */
    char const      LONG_LITERALS[] =
        "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
        "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
        "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * functions
 */

namespace {

    struct use_crt
    {
    };

    struct use_fast
    {
    };

    template <ss_typename_param_k T_tag>
    size_t
    format_once(
        char*           dest
    ,   size_t          cchDest
    ,   char const*     fmt
    ,   struct tm const* tm
    );

    template <>
    size_t
    format_once<use_crt>(
        char*           dest
    ,   size_t          cchDest
    ,   char const*     fmt
    ,   struct tm const* tm
    )
    {
        return ::strftime(dest, cchDest, fmt, tm);
    }

    template <>
    size_t
    format_once<use_fast>(
        char*           dest
    ,   size_t          cchDest
    ,   char const*     fmt
    ,   struct tm const* tm
    )
    {
        return stlsoft::fast_strftime(dest, cchDest, fmt, tm);
    }

    template <ss_typename_param_k T_integer>
    std::string
    thousands(
        T_integer const& v
    )
    {
        char    dest[41];
        size_t  n = stlsoft::format_thousands(dest, STLSOFT_NUM_ELEMENTS(dest), "3;0", v);

        /* format_thousands() counts the terminating NUL. */
        if (0 != n)
        {
            --n;
        }

        return std::string(dest, n);
    }

    void
    prepare_times()
    {
        ::memset(&when_norm, 0, sizeof(when_norm));

        when_norm.tm_year   =   2026 - 1900;
        when_norm.tm_mon    =   11 - 1;
        when_norm.tm_mday   =   22;
        when_norm.tm_hour   =   15;
        when_norm.tm_min    =   12;
        when_norm.tm_sec    =   0;
        when_norm.tm_wday   =   0;
        when_norm.tm_yday   =   325;
        when_norm.tm_isdst  =   0;

        ::memset(&when_small, 0, sizeof(when_small));

        when_small.tm_year  =   2026 - 1900;
        when_small.tm_mon   =   0;
        when_small.tm_mday  =   5;
        when_small.tm_hour  =   9;
        when_small.tm_min   =   5;
        when_small.tm_sec   =   5;
        when_small.tm_wday  =   1;
        when_small.tm_yday  =   4;
        when_small.tm_isdst =   0;

        ::memset(&when_wide, 0, sizeof(when_wide));

        when_wide.tm_year   =   10000 - 1900;
        when_wide.tm_mon    =   0;
        when_wide.tm_mday   =   1;
        when_wide.tm_wday   =   4;
        when_wide.tm_yday   =   0;
        when_wide.tm_isdst  =   0;
    }

    template <ss_typename_param_k T_tag>
    interval_t
    time_format(
        char const*         fmt
    ,   struct tm const*    when
    ,   ss_sint64_t&        anchor
    )
    {
        char            dest[DEST_N];
        stopwatch_t     sw;
        ss_sint64_t     local = 0;

        sw.start();

        for (ss_size_t i = 0; NUM_ITERATIONS != i; ++i)
        {
            size_t const n = format_once<T_tag>(dest, DEST_N, fmt, when);

            local += static_cast<ss_sint64_t>(n);
            local += dest[0];
        }

        sw.stop();

        anchor = local;

        return sw.get_nanoseconds();
    }

    void
    emit_header()
    {
        std::cout
            << '\t'
            << std::setw(FN_COL) << std::left << "function"
            << '\t'
            << std::setw(SC_COL) << std::left << "format"
            << '\t'
            << std::setw(NS_COL) << std::right << "nanoseconds"
            << '\t'
            << std::setw(NS_COL) << std::right << "ns/op"
            << '\t'
            << std::setw(AN_COL) << std::right << "anchor"
            << std::endl;
    }

    void
    emit_row(
        char const* function_name
    ,   char const* format
    ,   interval_t  nanoseconds
    ,   ss_sint64_t anchor
    )
    {
        double const per_op = double(nanoseconds) / double(NUM_ITERATIONS);

        std::cout
            << '\t'
            << std::setw(FN_COL) << std::left << function_name
            << '\t'
            << std::setw(SC_COL) << std::left << format
            << '\t'
            << std::setw(NS_COL) << std::right << thousands(nanoseconds)
            << '\t'
            << std::fixed
            << std::setprecision(3)
            << std::setw(NS_COL) << std::right << per_op
            << '\t'
            << std::setw(AN_COL) << std::right << thousands(anchor)
            << std::endl;
    }

    struct row_spec
    {
        char const*         label;
        char const*         format;
        struct tm const*    when;

        /* When false, strftime() is not timed. macOS/BSD strftime() treats
         * '#' as a literal, so a %# row is not the same work.
         */
        bool                time_crt;
    };

    template <ss_typename_param_k T_tag>
    void
    measure(
        char const*         function_name
    ,   row_spec const&     row
    )
    {
        interval_t  ns = 0;
        ss_sint64_t anchor = 0;

        perf_maybe_emit_group_gap(std::cout, row.label);

        for (int w = 2; 0 != w; --w)
        {
            ns = time_format<T_tag>(row.format, row.when, anchor);
        }

        emit_row(function_name, row.label, ns, anchor);
    }
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int /*argc*/, char* /*argv*/[])
{
    ::setlocale(LC_TIME, "C");
    prepare_times();

    row_spec const ROWS[] =
    {
        { "%Y-%m-%dT%H:%M:%S",          "%Y-%m-%dT%H:%M:%S",        &when_norm,  true, },
        { "%A, %d %B %Y",               "%A, %d %B %Y",             &when_norm,  true, },
        { "%F %T",                      "%F %T",                    &when_norm,  true, },
        { "%a %d %b %Y %H:%M:%S",       "%a %d %b %Y %H:%M:%S",     &when_norm,  true, },
        { "%m/%d %H:%M:%S (leading 0)", "%m/%d %H:%M:%S",           &when_small, true, },
        { "%#m/%#d %#H:%#M:%#S",        "%#m/%#d %#H:%#M:%#S",      &when_small, false, },
        { "%Y (year>=10000)",           "%Y",                       &when_wide,  time_crt_wide_year, },
        { "120 literals",               LONG_LITERALS,              &when_norm,  true, },
    };

    perf_maybe_emit_groupgaps_banner(std::cout);

    std::cout
        << "fast_strftime"
        << "\titerations=" << thousands(NUM_ITERATIONS)
        << "\tdest=" << DEST_N
        << std::endl;

    emit_header();

    for (ss_size_t i = 0; i != STLSOFT_NUM_ELEMENTS(ROWS); ++i)
    {
        if (ROWS[i].time_crt)
        {
            measure<use_crt>("strftime", ROWS[i]);
        }

        measure<use_fast>("fast_strftime", ROWS[i]);
    }

    return EXIT_SUCCESS;
}

/* ///////////////////////////// end of file //////////////////////////// */

