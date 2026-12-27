/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/scale_functions/entry.cpp
 *
 * Purpose: Unit-tests for C++ `calc_width` / `calc_height`.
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

namespace {

    static void TEST_calc_SIZE();
    static void TEST_calc_RECT_normative();
    static void TEST_calc_RECT_inverted_negative();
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

namespace {

static void TEST_calc_SIZE()
{
    SIZE sz = { 3, 4 };

    TEST_INT_EQ(3, winstl::calc_width(sz));
    TEST_INT_EQ(4, winstl::calc_height(sz));
}

static void TEST_calc_RECT_normative()
{
    RECT rc = { 0, 0, 5, 9 };

    TEST_INT_EQ(5, winstl::calc_width(rc));
    TEST_INT_EQ(9, winstl::calc_height(rc));
}

static void TEST_calc_RECT_inverted_negative()
{
    RECT rc = { 5, 9, 0, 0 };

    TEST_INT_EQ(-5, winstl::calc_width(rc));
    TEST_INT_EQ(-9, winstl::calc_height(rc));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

