/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/shims/access/string/time/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/shims/access/string/time.hpp`.
 *
 * Created: 9th August 2026
 * Updated: 31st December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/shims/access/string/time.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/conversion/integer_to_string/integer_to_decimal_string.hpp>
#include <stlsoft/stlsoft.h>
#include <winstl/error/conversion_error.hpp>
#include <winstl/shims/conversion/to_FILETIME.hpp>
#include <winstl/shims/conversion/to_SYSTEMTIME.hpp>
#include <winstl/time/elicitation_functions.h>

/* Standard C++ header files */
#include <sstream>
#include <string>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_SYSTEMTIME_TODAY();
    static void TEST_SYSTEMTIME_EARLIEST_VALID();
    static void TEST_SYSTEMTIME_LATEST_VALID();
    static void TEST_SYSTEMTIME_INVALID_YEAR();
    static void TEST_SYSTEMTIME_INVALID_MONTH();
    static void TEST_FILETIME_TODAY();
    static void TEST_FILETIME_EARLIEST_VALID();
    static void TEST_FILETIME_LATEST_VALID();
    static void TEST_FILETIME_NOW();
    static void TEST_FILETIME_INVALID_YEAR();
    static void TEST_FILETIME_INVALID_MONTH();
    static void TEST_STREAM_INSERTION();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_SYSTEMTIME_TODAY);
        XTESTS_RUN_CASE(TEST_SYSTEMTIME_EARLIEST_VALID);
        XTESTS_RUN_CASE(TEST_SYSTEMTIME_LATEST_VALID);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_SYSTEMTIME_INVALID_YEAR, winstl::conversion_error);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_SYSTEMTIME_INVALID_MONTH, winstl::conversion_error);
        XTESTS_RUN_CASE(TEST_FILETIME_TODAY);
        XTESTS_RUN_CASE(TEST_FILETIME_EARLIEST_VALID);
        XTESTS_RUN_CASE(TEST_FILETIME_LATEST_VALID);
        XTESTS_RUN_CASE(TEST_FILETIME_NOW);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_FILETIME_INVALID_YEAR, winstl::conversion_error);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_FILETIME_INVALID_MONTH, winstl::conversion_error);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef std::string     std_string_t;

    SYSTEMTIME
    make_SYSTEMTIME(
        WORD    year
    ,   WORD    month
    ,   WORD    day
    ,   WORD    hour
    ,   WORD    minute
    ,   WORD    second
    ,   WORD    milliseconds
    )
    {
        SYSTEMTIME  st;

        ::memset(&st, 0, sizeof(st));

        st.wYear            =   year;
        st.wMonth           =   month;
        st.wDay             =   day;
        st.wHour            =   hour;
        st.wMinute          =   minute;
        st.wSecond          =   second;
        st.wMilliseconds    =   milliseconds;

        return st;
    }

    std_string_t
    get_time_string_via_shim(
        SYSTEMTIME const&   st
    ,   bool                withMilliseconds
    )
    {
        return std_string_t(
            static_cast<char const*>(stlsoft::c_str_data_a(st, withMilliseconds ? ws_true_v : ws_false_v))
        ,   static_cast<size_t>(stlsoft::c_str_len_a(st, withMilliseconds ? ws_true_v : ws_false_v))
        );
    }

    std_string_t
    get_time_string_via_shim(
        FILETIME const& ft
    ,   bool            withMilliseconds
    )
    {
        return std_string_t(
            static_cast<char const*>(stlsoft::c_str_data_a(ft, withMilliseconds ? ws_true_v : ws_false_v))
        ,   static_cast<size_t>(stlsoft::c_str_len_a(ft, withMilliseconds ? ws_true_v : ws_false_v))
        );
    }

    std_string_t
    get_(
        SYSTEMTIME const&                                               st
    ,   int (WINAPI* pfn)(LCID, DWORD, CONST SYSTEMTIME*, LPCSTR, LPSTR, int)
    )
    {
        char        sz[1000];
        int const   n = (*pfn)(LOCALE_USER_DEFAULT, 0, &st, NULL, sz, static_cast<int>(STLSOFT_NUM_ELEMENTS(sz)));

        if (0 == n)
        {
            DWORD const e = ::GetLastError();

            STLSOFT_THROW_X(winstl::conversion_error("failed to convert date/time", e));
        }

        return std_string_t(sz);
    }

    std_string_t
    get_date(
        SYSTEMTIME const& st
    )
    {
        return get_(st, ::GetDateFormatA);
    }

    std_string_t
    get_time(
        SYSTEMTIME const& st
    )
    {
        return get_(st, ::GetTimeFormatA);
    }

    std_string_t
    get_time_ms(
        SYSTEMTIME const& st
    )
    {
        return get_(st, winstl::GetTimeFormat_msA);
    }

    std_string_t
    get_ms(
        SYSTEMTIME const& st
    )
    {
        char                sz[21];
        size_t              n;
        char const* const   s   =   stlsoft::integer_to_decimal_string(sz, STLSOFT_NUM_ELEMENTS(sz), st.wMilliseconds, &n);

        return std_string_t(s, n);
    }

    std_string_t
    get_date(
        FILETIME const& ft
    )
    {
        return get_date(winstl::to_SYSTEMTIME(ft));
    }

    std_string_t
    get_time(
        FILETIME const& ft
    )
    {
        return get_time(winstl::to_SYSTEMTIME(ft));
    }

    std_string_t
    get_time_ms(
        FILETIME const& ft
    )
    {
        return get_time_ms(winstl::to_SYSTEMTIME(ft));
    }

    std_string_t
    get_ms(
        FILETIME const& ft
    )
    {
        using stlsoft::uint64_t;

        uint64_t    us  =   0;

        us  +=  ft.dwHighDateTime;
        us  <<= 32;
        us  +=  ft.dwLowDateTime;
        us  /=  10;

        uint64_t    ms  =   us % 1000000;

        ms  /=  1000;

        char                sz[21];
        size_t              n;
        char const* const   s   =   stlsoft::integer_to_decimal_string(sz, STLSOFT_NUM_ELEMENTS(sz), ms, &n);

        return std_string_t(s, n);
    }

#define ASSERT_SYSTEMTIME_SHIM_CONTAINS_(st)                            \
                                                                        \
    do                                                                  \
    {                                                                   \
        SYSTEMTIME const        st_             =   (st);                   \
        std_string_t const      expectedDate    =   get_date(st_);          \
        std_string_t const      expectedTime    =   get_time(st_);          \
        std_string_t const      expectedTimeMs  =   get_time_ms(st_);       \
        std_string_t const      expectedMs      =   get_ms(st_);            \
        std_string_t const      actual          =   get_time_string_via_shim(st_, false); \
        std_string_t const      actualMs        =   get_time_string_via_shim(st_, true);  \
                                                                        \
        TEST_MS_CONTAIN(expectedDate.c_str(), actual.c_str());          \
        TEST_MS_CONTAIN(expectedTime.c_str(), actual.c_str());          \
        TEST_MS_CONTAIN(expectedDate.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_a(st_))); \
        TEST_MS_CONTAIN(expectedTime.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_a(st_))); \
        TEST_MS_CONTAIN(expectedDate.c_str(), actualMs.c_str());        \
        TEST_MS_CONTAIN(expectedTimeMs.c_str(), actualMs.c_str());      \
        TEST_MS_CONTAIN(expectedMs.c_str(), actualMs.c_str());          \
    } while (0)

#define ASSERT_FILETIME_SHIM_CONTAINS_(ft)                              \
                                                                        \
    do                                                                  \
    {                                                                   \
        FILETIME const          ft_             =   (ft);                   \
        std_string_t const      expectedDate    =   get_date(ft_);          \
        std_string_t const      expectedTime    =   get_time(ft_);          \
        std_string_t const      expectedTimeMs  =   get_time_ms(ft_);       \
        std_string_t const      expectedMs      =   get_ms(ft_);            \
        std_string_t const      actual          =   get_time_string_via_shim(ft_, false); \
        std_string_t const      actualMs        =   get_time_string_via_shim(ft_, true);  \
                                                                        \
        TEST_MS_CONTAIN(expectedDate.c_str(), actual.c_str());          \
        TEST_MS_CONTAIN(expectedTime.c_str(), actual.c_str());          \
        TEST_MS_CONTAIN(expectedDate.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_a(ft_))); \
        TEST_MS_CONTAIN(expectedTime.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_a(ft_))); \
        TEST_MS_CONTAIN(expectedDate.c_str(), actualMs.c_str());        \
        TEST_MS_CONTAIN(expectedTimeMs.c_str(), actualMs.c_str());      \
        TEST_MS_CONTAIN(expectedMs.c_str(), actualMs.c_str());          \
    } while (0)

static void TEST_SYSTEMTIME_TODAY()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(2014, 5, 28, 10, 46, 25, 0);

    ASSERT_SYSTEMTIME_SHIM_CONTAINS_(st);
}

static void TEST_SYSTEMTIME_EARLIEST_VALID()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(1601, 1, 1, 0, 0, 0, 0);

    ASSERT_SYSTEMTIME_SHIM_CONTAINS_(st);
}

static void TEST_SYSTEMTIME_LATEST_VALID()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(30827, 12, 31, 23, 59, 59, 999);

    ASSERT_SYSTEMTIME_SHIM_CONTAINS_(st);
}

static void TEST_SYSTEMTIME_INVALID_YEAR()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(0, 5, 28, 10, 46, 25, 0);

    (void)stlsoft::c_str_ptr_a(st);
}

static void TEST_SYSTEMTIME_INVALID_MONTH()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(2014, 13, 28, 10, 46, 25, 0);

    (void)stlsoft::c_str_ptr_a(st);
}

static void TEST_FILETIME_TODAY()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(2014, 5, 28, 10, 46, 25, 0);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    ASSERT_FILETIME_SHIM_CONTAINS_(ft);
}

static void TEST_FILETIME_EARLIEST_VALID()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(1601, 1, 1, 0, 0, 0, 0);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    ASSERT_FILETIME_SHIM_CONTAINS_(ft);
}

static void TEST_FILETIME_LATEST_VALID()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(30827, 12, 31, 23, 59, 59, 999);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    ASSERT_FILETIME_SHIM_CONTAINS_(ft);
}

static void TEST_FILETIME_NOW()
{
    SYSTEMTIME const    st  =   winstl::get_time(::GetLocalTime);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    ASSERT_FILETIME_SHIM_CONTAINS_(ft);
}

static void TEST_FILETIME_INVALID_YEAR()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(0, 5, 28, 10, 46, 25, 0);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    (void)stlsoft::c_str_ptr_a(ft);
}

static void TEST_FILETIME_INVALID_MONTH()
{
    SYSTEMTIME const    st  =   make_SYSTEMTIME(2014, 13, 28, 10, 46, 25, 0);
    FILETIME const      ft  =   winstl::to_FILETIME(st);

    (void)stlsoft::c_str_ptr_a(ft);
}

static void TEST_STREAM_INSERTION()
{
    SYSTEMTIME  st;

    ::memset(&st, 0, sizeof(st));
    st.wYear    =   2026;
    st.wMonth   =   12;
    st.wDay     =   6;

    std::ostringstream stm;

    stm << st;

    TEST_BOOLEAN_TRUE(!stm.str().empty());

    FILETIME ft;

    ::memset(&ft, 0, sizeof(ft));

    std::ostringstream fstm;

    fstm << ft;

    TEST_BOOLEAN_TRUE(!fstm.str().empty());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

