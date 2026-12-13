/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/gdi_functions/entry.cpp
 *
 * Purpose: Unit-tests for C++ GDI `get_object` / `get_object_helper`.
 *
 * Created: 12th December 2026
 * Updated: 13th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/gdi_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_get_LOGBRUSH_helper();
    static void TEST_get_object_helper_failure_value_initialises();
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
        XTESTS_RUN_CASE(TEST_get_LOGBRUSH_helper);
        XTESTS_RUN_CASE(TEST_get_object_helper_failure_value_initialises);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_get_LOGBRUSH_helper()
{
    HBRUSH const hbr = stlsoft_reinterpret_cast(HBRUSH, ::GetStockObject(WHITE_BRUSH));
    LOGBRUSH     lb = winstl::get_LOGBRUSH(hbr);

    TEST_INT_EQ(BS_SOLID, lb.lbStyle);
}

static void TEST_get_object_helper_failure_value_initialises()
{
    LOGBRUSH lb = winstl::get_LOGBRUSH(NULL);

    TEST_INT_EQ(0, lb.lbStyle);
    TEST_INT_EQ(0, lb.lbColor);
    TEST_INT_EQ(0, lb.lbHatch);
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
