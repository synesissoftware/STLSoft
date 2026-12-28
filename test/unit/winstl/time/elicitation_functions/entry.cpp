/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/time/elicitation_functions/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/time/elicitation_functions.h`.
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

#include <winstl/time/elicitation_functions.h>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <winstl/time/comparison_functions.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_get_local_time_as_FILETIME_OUT();
    static void TEST_get_local_time_as_FILETIME_RETURN();
    static void TEST_get_local_time_as_SYSTEMTIME_OUT();
    static void TEST_get_local_time_as_SYSTEMTIME_RETURN();
    static void TEST_get_time_GetLocalTime();
    static void TEST_get_time_GetSystemTime();
    static void TEST_get_time_GetSystemTimeAsFileTime();
    static void TEST_get_UTC_time_as_FILETIME_OUT();
    static void TEST_get_UTC_time_as_FILETIME_RETURN();
    static void TEST_get_UTC_time_as_SYSTEMTIME_OUT();
    static void TEST_get_UTC_time_as_SYSTEMTIME_RETURN();
    static void TEST_winstl_C_get_local_time_as_FILETIME();
    static void TEST_winstl_C_get_local_time_as_SYSTEMTIME();
    static void TEST_winstl_C_get_UTC_time_as_FILETIME();
    static void TEST_winstl_C_get_UTC_time_as_SYSTEMTIME();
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
        XTESTS_RUN_CASE(TEST_get_local_time_as_FILETIME_OUT);
        XTESTS_RUN_CASE(TEST_get_local_time_as_FILETIME_RETURN);
        XTESTS_RUN_CASE(TEST_get_local_time_as_SYSTEMTIME_OUT);
        XTESTS_RUN_CASE(TEST_get_local_time_as_SYSTEMTIME_RETURN);
        XTESTS_RUN_CASE(TEST_get_time_GetLocalTime);
        XTESTS_RUN_CASE(TEST_get_time_GetSystemTime);
        XTESTS_RUN_CASE(TEST_get_time_GetSystemTimeAsFileTime);
        XTESTS_RUN_CASE(TEST_get_UTC_time_as_FILETIME_OUT);
        XTESTS_RUN_CASE(TEST_get_UTC_time_as_FILETIME_RETURN);
        XTESTS_RUN_CASE(TEST_get_UTC_time_as_SYSTEMTIME_OUT);
        XTESTS_RUN_CASE(TEST_get_UTC_time_as_SYSTEMTIME_RETURN);
        XTESTS_RUN_CASE(TEST_winstl_C_get_local_time_as_FILETIME);
        XTESTS_RUN_CASE(TEST_winstl_C_get_local_time_as_SYSTEMTIME);
        XTESTS_RUN_CASE(TEST_winstl_C_get_UTC_time_as_FILETIME);
        XTESTS_RUN_CASE(TEST_winstl_C_get_UTC_time_as_SYSTEMTIME);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_get_local_time_as_FILETIME_OUT()
{
    SYSTEMTIME  expected_st;
    FILETIME    expected;
    FILETIME    actual;

    ::GetLocalTime(&expected_st);
    winstl::get_local_time_as_FILETIME(&actual);
    ::SystemTimeToFileTime(&expected_st, &expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_local_time_as_FILETIME_RETURN()
{
    SYSTEMTIME      expected_st;
    FILETIME        expected;
    FILETIME const  actual = winstl::get_local_time_as_FILETIME();

    ::GetLocalTime(&expected_st);
    ::SystemTimeToFileTime(&expected_st, &expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_local_time_as_SYSTEMTIME_OUT()
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    ::GetLocalTime(&expected);
    winstl::get_local_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_local_time_as_SYSTEMTIME_RETURN()
{
    SYSTEMTIME          expected;
    SYSTEMTIME const    actual = winstl::get_local_time_as_SYSTEMTIME();

    ::GetLocalTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_time_GetLocalTime()
{
    SYSTEMTIME          expected;
    SYSTEMTIME const    actual = winstl::get_time(::GetLocalTime);

    ::GetLocalTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_time_GetSystemTime()
{
    SYSTEMTIME          expected;
    SYSTEMTIME const    actual = winstl::get_time(::GetSystemTime);

    ::GetSystemTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_time_GetSystemTimeAsFileTime()
{
    FILETIME        expected;
    FILETIME const  actual = winstl::get_time(::GetSystemTimeAsFileTime);

    ::GetSystemTimeAsFileTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_UTC_time_as_FILETIME_OUT()
{
    FILETIME    expected;
    FILETIME    actual;

    ::GetSystemTimeAsFileTime(&expected);
    winstl::get_UTC_time_as_FILETIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_UTC_time_as_FILETIME_RETURN()
{
    FILETIME        expected;
    FILETIME const  actual = winstl::get_UTC_time_as_FILETIME();

    ::GetSystemTimeAsFileTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_UTC_time_as_SYSTEMTIME_OUT()
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    ::GetSystemTime(&expected);
    winstl::get_UTC_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_get_UTC_time_as_SYSTEMTIME_RETURN()
{
    SYSTEMTIME          expected;
    SYSTEMTIME const    actual = winstl::get_UTC_time_as_SYSTEMTIME();

    ::GetSystemTime(&expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_winstl_C_get_local_time_as_FILETIME()
{
    SYSTEMTIME  expected_st;
    FILETIME    expected;
    FILETIME    actual;

    ::GetLocalTime(&expected_st);
    TEST_BOOLEAN_TRUE(winstl::winstl_C_get_local_time_as_FILETIME(&actual));
    ::SystemTimeToFileTime(&expected_st, &expected);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_winstl_C_get_local_time_as_SYSTEMTIME()
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    ::GetLocalTime(&expected);
    winstl::winstl_C_get_local_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_winstl_C_get_UTC_time_as_FILETIME()
{
    FILETIME    expected;
    FILETIME    actual;

    ::GetSystemTimeAsFileTime(&expected);
    winstl::winstl_C_get_UTC_time_as_FILETIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}

static void TEST_winstl_C_get_UTC_time_as_SYSTEMTIME()
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    ::GetSystemTime(&expected);
    winstl::winstl_C_get_UTC_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl::absolute_difference_in_milliseconds(expected, actual));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

