/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/scale_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_calc_*` scale helpers.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/scale_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_calc_SIZE(void);
static void TEST_calc_RECT_normative(void);
static void TEST_calc_RECT_inverted_negative(void);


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
        XTESTS_RUN_CASE(TEST_calc_SIZE);
        XTESTS_RUN_CASE(TEST_calc_RECT_normative);
        XTESTS_RUN_CASE(TEST_calc_RECT_inverted_negative);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_calc_SIZE(void)
{
    SIZE sz = { 10, 20 };

    TEST_INT_EQ(10, winstl_C_calc_SIZE_width(&sz));
    TEST_INT_EQ(20, winstl_C_calc_SIZE_height(&sz));
}

static void TEST_calc_RECT_normative(void)
{
    RECT rc = { 1, 2, 11, 22 };

    TEST_INT_EQ(10, winstl_C_calc_RECT_width(&rc));
    TEST_INT_EQ(20, winstl_C_calc_RECT_height(&rc));
}

static void TEST_calc_RECT_inverted_negative(void)
{
    RECT rc = { 11, 22, 1, 2 };

    TEST_INT_EQ(-10, winstl_C_calc_RECT_width(&rc));
    TEST_INT_EQ(-20, winstl_C_calc_RECT_height(&rc));
}

/* ///////////////////////////// end of file //////////////////////////// */

