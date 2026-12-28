/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/time/elicitation_functions.C/entry.c
 *
 * Purpose: C unit-tests for `winstl/time/elicitation_functions.h`.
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

static void TEST_winstl_C_get_local_time_as_FILETIME(void);
static void TEST_winstl_C_get_local_time_as_SYSTEMTIME(void);
static void TEST_winstl_C_get_UTC_time_as_FILETIME(void);
static void TEST_winstl_C_get_UTC_time_as_SYSTEMTIME(void);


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

static void TEST_winstl_C_get_local_time_as_FILETIME(void)
{
    SYSTEMTIME  expected_st;
    FILETIME    expected;
    FILETIME    actual;

    GetLocalTime(&expected_st);
    TEST_BOOLEAN_TRUE(winstl_C_get_local_time_as_FILETIME(&actual));
    SystemTimeToFileTime(&expected_st, &expected);

    TEST_INT_LT(100, winstl_C_absolute_difference_in_milliseconds_FILETIMEs(&expected, &actual));
}

static void TEST_winstl_C_get_local_time_as_SYSTEMTIME(void)
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    GetLocalTime(&expected);
    winstl_C_get_local_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl_C_absolute_difference_in_milliseconds_SYSTEMTIMEs(&expected, &actual));
}

static void TEST_winstl_C_get_UTC_time_as_FILETIME(void)
{
    FILETIME    expected;
    FILETIME    actual;

    GetSystemTimeAsFileTime(&expected);
    winstl_C_get_UTC_time_as_FILETIME(&actual);

    TEST_INT_LT(100, winstl_C_absolute_difference_in_milliseconds_FILETIMEs(&expected, &actual));
}

static void TEST_winstl_C_get_UTC_time_as_SYSTEMTIME(void)
{
    SYSTEMTIME  expected;
    SYSTEMTIME  actual;

    GetSystemTime(&expected);
    winstl_C_get_UTC_time_as_SYSTEMTIME(&actual);

    TEST_INT_LT(100, winstl_C_absolute_difference_in_milliseconds_SYSTEMTIMEs(&expected, &actual));
}


/* ///////////////////////////// end of file //////////////////////////// */

