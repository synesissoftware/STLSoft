/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/commctrl_functions/entry.cpp
 *
 * Purpose: Unit-tests for C++ `treeview_get*` wrappers.
 *
 * Created: 12th December 2026
 * Updated: 12th December 2026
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

    static void TEST_treeview_cpp_wrappers_null_hwnd();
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
        XTESTS_RUN_CASE(TEST_treeview_cpp_wrappers_null_hwnd);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_treeview_cpp_wrappers_null_hwnd()
{
    TEST_PTR_EQ(NULL, winstl::treeview_getnextitem(NULL, NULL, TVGN_CHILD));
    TEST_PTR_EQ(NULL, winstl::treeview_getchilditem(NULL, NULL));
    TEST_PTR_EQ(NULL, winstl::treeview_getrootitem(NULL));
    TEST_PTR_EQ(NULL, winstl::treeview_getcaretitem(NULL));
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
