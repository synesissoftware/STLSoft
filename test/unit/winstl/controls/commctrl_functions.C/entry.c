/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/commctrl_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_treeview_*` helpers.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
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

static void TEST_treeview_helpers_null_hwnd(void);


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
        XTESTS_RUN_CASE(TEST_treeview_helpers_null_hwnd);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_treeview_helpers_null_hwnd(void)
{
    /* Null tree HWND: TVM_GETNEXTITEM yields NULL for each role helper. */
    TEST_PTR_EQ(NULL, winstl_C_treeview_getnextitem(NULL, NULL, TVGN_CHILD));
    TEST_PTR_EQ(NULL, winstl_C_treeview_getchilditem(NULL, NULL));
    TEST_PTR_EQ(NULL, winstl_C_treeview_getrootitem(NULL));
    TEST_PTR_EQ(NULL, winstl_C_treeview_getcaretitem(NULL));
}

/* ///////////////////////////// end of file //////////////////////////// */

