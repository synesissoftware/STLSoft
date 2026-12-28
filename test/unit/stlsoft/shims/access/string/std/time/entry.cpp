/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/shims/access/string/std/time/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/shims/access/string/std/time.hpp`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/shims/access/string/std/time.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>
#include <time.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CALLS_POSSIBLE();
    static void TEST_c_str_len();
    static void TEST_c_str_ptr();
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
        XTESTS_RUN_CASE(TEST_CALLS_POSSIBLE);
        XTESTS_RUN_CASE(TEST_c_str_len);
        XTESTS_RUN_CASE(TEST_c_str_ptr);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    struct tm
    get_fixed_date()
    {
        struct tm   tm;

        ::memset(&tm, 0, sizeof(tm));

        tm.tm_sec   =   2;
        tm.tm_min   =   3;
        tm.tm_hour  =   4;
        tm.tm_mday  =   1;
        tm.tm_mon   =   0;
        tm.tm_year  =   110;
        tm.tm_wday  =   5;
        tm.tm_yday  =   0;
        tm.tm_isdst =   0;

        return tm;
    }

    bool
    format_fixed_date(
        char*   dest
    ,   size_t  cchDest
    )
    {
        struct tm const tm  =   get_fixed_date();
        size_t const    n   =   ::strftime(dest, cchDest, "%a %b %d %H:%M:%S %Y", &tm);

        return 0 != n;
    }

static void TEST_CALLS_POSSIBLE()
{
    {
        struct tm   tm = get_fixed_date();

        (void)stlsoft::c_str_data_a(tm);
        (void)stlsoft::c_str_data(tm);

        (void)stlsoft::c_str_len_a(tm);
        (void)stlsoft::c_str_len(tm);

        (void)stlsoft::c_str_ptr_a(tm);
        (void)stlsoft::c_str_ptr(tm);

        (void)stlsoft::c_str_ptr_null_a(tm);
        (void)stlsoft::c_str_ptr_null(tm);

        TEST_BOOLEAN_TRUE(true);
    }

    {
        struct tm   tm_ = get_fixed_date();
        struct tm*  tm = &tm_;

        (void)stlsoft::c_str_data_a(tm);
        (void)stlsoft::c_str_data(tm);

        (void)stlsoft::c_str_len_a(tm);
        (void)stlsoft::c_str_len(tm);

        (void)stlsoft::c_str_ptr_a(tm);
        (void)stlsoft::c_str_ptr(tm);

        (void)stlsoft::c_str_ptr_null_a(tm);
        (void)stlsoft::c_str_ptr_null(tm);

        TEST_BOOLEAN_TRUE(true);
    }
}

static void TEST_c_str_len()
{
    char    expected[64];

    TEST_BOOLEAN_TRUE(format_fixed_date(expected, STLSOFT_NUM_ELEMENTS(expected)));

    {
        struct tm   tm = get_fixed_date();

        TEST_INT_EQ(::strlen(expected), stlsoft::c_str_len_a(tm));
        TEST_INT_EQ(::strlen(expected), stlsoft::c_str_len(tm));
    }

    {
        struct tm   tm_ = get_fixed_date();
        struct tm*  tm = &tm_;

        TEST_INT_EQ(::strlen(expected), stlsoft::c_str_len_a(tm));
        TEST_INT_EQ(::strlen(expected), stlsoft::c_str_len(tm));
    }
}

static void TEST_c_str_ptr()
{
    char    expected[64];

    TEST_BOOLEAN_TRUE(format_fixed_date(expected, STLSOFT_NUM_ELEMENTS(expected)));

    {
        struct tm   tm = get_fixed_date();

        TEST_MS_EQ(expected, static_cast<char const*>(stlsoft::c_str_ptr_a(tm)));
        TEST_MS_EQ(expected, static_cast<char const*>(stlsoft::c_str_ptr(tm)));
    }

    {
        struct tm   tm_ = get_fixed_date();
        struct tm*  tm = &tm_;

        TEST_MS_EQ(expected, static_cast<char const*>(stlsoft::c_str_ptr_a(tm)));
        TEST_MS_EQ(expected, static_cast<char const*>(stlsoft::c_str_ptr(tm)));
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

