/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/time/time_cast/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/time/time_cast.hpp`.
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

#include <winstl/time/time_cast.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <winstl/error/conversion_error.hpp>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_time_cast_FILETIME_TO_FILETIME();
    static void TEST_time_cast_FILETIME_TO_SYSTEMTIME();
    static void TEST_time_cast_FILETIME_TO_SYSTEMTIME_INVALID();
    static void TEST_time_cast_SYSTEMTIME_TO_FILETIME();
    static void TEST_time_cast_SYSTEMTIME_TO_FILETIME_INVALID();
    static void TEST_time_cast_SYSTEMTIME_TO_SYSTEMTIME();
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
        XTESTS_RUN_CASE(TEST_time_cast_FILETIME_TO_FILETIME);
        XTESTS_RUN_CASE(TEST_time_cast_FILETIME_TO_SYSTEMTIME);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_time_cast_FILETIME_TO_SYSTEMTIME_INVALID, winstl::conversion_error);
        XTESTS_RUN_CASE(TEST_time_cast_SYSTEMTIME_TO_FILETIME);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_time_cast_SYSTEMTIME_TO_FILETIME_INVALID, winstl::conversion_error);
        XTESTS_RUN_CASE(TEST_time_cast_SYSTEMTIME_TO_SYSTEMTIME);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static
SYSTEMTIME
make_SYSTEMTIME_()
{
    SYSTEMTIME st;

    st.wYear            =   2012;
    st.wMonth           =   7;
    st.wDayOfWeek       =   6;
    st.wDay             =   28;
    st.wHour            =   1;
    st.wMinute          =   2;
    st.wSecond          =   3;
    st.wMilliseconds    =   45;

    return st;
}

#define ASSERT_SYSTEMTIME_EQ_(expected, actual)                             \
                                                                            \
    do                                                                      \
    {                                                                       \
        TEST_INT_EQ((expected).wYear, (actual).wYear);                      \
        TEST_INT_EQ((expected).wMonth, (actual).wMonth);                    \
        TEST_INT_EQ((expected).wDayOfWeek, (actual).wDayOfWeek);            \
        TEST_INT_EQ((expected).wDay, (actual).wDay);                        \
        TEST_INT_EQ((expected).wHour, (actual).wHour);                      \
        TEST_INT_EQ((expected).wMinute, (actual).wMinute);                  \
        TEST_INT_EQ((expected).wSecond, (actual).wSecond);                  \
        TEST_INT_EQ((expected).wMilliseconds, (actual).wMilliseconds);      \
    } while (0)

static void TEST_time_cast_FILETIME_TO_FILETIME()
{
    FILETIME const  expected    =   winstl::time_cast<FILETIME>(make_SYSTEMTIME_());
    FILETIME const  actual      =   winstl::time_cast<FILETIME>(expected);

    TEST_INT_EQ(expected.dwLowDateTime, actual.dwLowDateTime);
    TEST_INT_EQ(expected.dwHighDateTime, actual.dwHighDateTime);
}

static void TEST_time_cast_FILETIME_TO_SYSTEMTIME()
{
    SYSTEMTIME const    expected    =   make_SYSTEMTIME_();
    FILETIME const      ft          =   winstl::time_cast<FILETIME>(expected);
    SYSTEMTIME const    actual      =   winstl::time_cast<SYSTEMTIME>(ft);

    ASSERT_SYSTEMTIME_EQ_(expected, actual);
}

static void TEST_time_cast_FILETIME_TO_SYSTEMTIME_INVALID()
{
    FILETIME ft;

    ft.dwLowDateTime    =   0xffffffff;
    ft.dwHighDateTime   =   0xffffffff;

    static_cast<void>(winstl::time_cast<SYSTEMTIME>(ft));
}

static void TEST_time_cast_SYSTEMTIME_TO_FILETIME()
{
    SYSTEMTIME const    st          =   make_SYSTEMTIME_();
    FILETIME            expected;
    FILETIME const      actual      =   winstl::time_cast<FILETIME>(st);

    TEST_BOOLEAN_TRUE(::SystemTimeToFileTime(&st, &expected));
    TEST_INT_EQ(expected.dwLowDateTime, actual.dwLowDateTime);
    TEST_INT_EQ(expected.dwHighDateTime, actual.dwHighDateTime);
}

static void TEST_time_cast_SYSTEMTIME_TO_FILETIME_INVALID()
{
    SYSTEMTIME st = make_SYSTEMTIME_();

    st.wMonth = 13;

    static_cast<void>(winstl::time_cast<FILETIME>(st));
}

static void TEST_time_cast_SYSTEMTIME_TO_SYSTEMTIME()
{
    SYSTEMTIME const    expected    =   make_SYSTEMTIME_();
    SYSTEMTIME const    actual      =   winstl::time_cast<SYSTEMTIME>(expected);

    ASSERT_SYSTEMTIME_EQ_(expected, actual);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */
