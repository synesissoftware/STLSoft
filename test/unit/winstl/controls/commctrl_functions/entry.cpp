/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/commctrl_functions/entry.cpp
 *
 * Purpose: Unit-tests for C++ `treeview_get*` wrappers.
 *
 * Created: 12th December 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/controls/commctrl_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_treeview_CPP_WRAPPERS_NULL_HWND();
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
        XTESTS_RUN_CASE(TEST_treeview_CPP_WRAPPERS_NULL_HWND);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_treeview_CPP_WRAPPERS_NULL_HWND()
{
    TEST_PTR_EQ(NULL, winstl::treeview_getnextitem(NULL, NULL, TVGN_CHILD));
    TEST_PTR_EQ(NULL, winstl::treeview_getchilditem(NULL, NULL));
    TEST_PTR_EQ(NULL, winstl::treeview_getrootitem(NULL));
    TEST_PTR_EQ(NULL, winstl::treeview_getcaretitem(NULL));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

