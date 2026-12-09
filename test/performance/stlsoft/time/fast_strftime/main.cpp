/* /////////////////////////////////////////////////////////////////////////
 * File:    test/performance/stlsoft/time/fast_strftime/main.cpp
 *
 * Purpose: Perf-test comparing `stlsoft::fast_strftime()` with
 *          `strftime()`.
 *
 * Created: 22nd November 2026
 * Updated: 22nd November 2026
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

    struct tm       when;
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
    prepare_when()
    {
        ::memset(&when, 0, sizeof(when));

        when.tm_year    =   2026 - 1900;
        when.tm_mon     =   11 - 1;
        when.tm_mday    =   22;
        when.tm_hour    =   15;
        when.tm_min     =   12;
        when.tm_sec     =   0;
        when.tm_wday    =   0;
        when.tm_yday    =   325;
        when.tm_isdst   =   0;
    }

    template <ss_typename_param_k T_tag>
    interval_t
    time_format(
        char const*     fmt
    ,   ss_sint64_t&    anchor
    )
    {
        char            dest[DEST_N];
        stopwatch_t     sw;
        ss_sint64_t     local = 0;

        sw.start();

        for (ss_size_t i = 0; NUM_ITERATIONS != i; ++i)
        {
            size_t const n = format_once<T_tag>(dest, DEST_N, fmt, &when);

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

    template <ss_typename_param_k T_tag>
    void
    measure(
        char const* function_name
    ,   char const* format
    )
    {
        interval_t  ns = 0;
        ss_sint64_t anchor = 0;

        perf_maybe_emit_group_gap(std::cout, format);

        for (int w = 2; 0 != w; --w)
        {
            ns = time_format<T_tag>(format, anchor);
        }

        emit_row(function_name, format, ns, anchor);
    }
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int /*argc*/, char* /*argv*/[])
{
    char const* const FORMATS[] =
    {
        "%Y-%m-%dT%H:%M:%S",
        "%A, %d %B %Y",
        "%F %T",
        "%a %d %b %Y %H:%M:%S",
    };

    ::setlocale(LC_TIME, "C");
    prepare_when();

    perf_maybe_emit_groupgaps_banner(std::cout);

    std::cout
        << "fast_strftime"
        << "\titerations=" << thousands(NUM_ITERATIONS)
        << "\tdest=" << DEST_N
        << std::endl;

    emit_header();

    for (ss_size_t i = 0; i != STLSOFT_NUM_ELEMENTS(FORMATS); ++i)
    {
        measure<use_crt>("strftime", FORMATS[i]);
        measure<use_fast>("fast_strftime", FORMATS[i]);
    }

    return EXIT_SUCCESS;
}

/* ///////////////////////////// end of file //////////////////////////// */

