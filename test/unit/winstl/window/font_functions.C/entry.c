/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/font_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_get/set_window_font`.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/font_functions.h>
#include <winstl/window/creation_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_get_set_window_font(void);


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
        XTESTS_RUN_CASE(TEST_get_set_window_font);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_get_set_window_font(void)
{
    HWND hwnd = winstl_C_CreateWindowExA(
        0
    ,   "STATIC"
    ,   ""
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   GetModuleHandle(NULL)
    ,   NULL
    );
    HFONT hstock;
    HFONT hgot;

    TEST_PTR_NE(NULL, hwnd);

    hstock = GetStockObject(SYSTEM_FONT);
    winstl_C_set_window_font(hwnd, hstock, 0);
    hgot = winstl_C_get_window_font(hwnd);
    TEST_PTR_EQ(hstock, hgot);

    DestroyWindow(hwnd);
}

/* ///////////////////////////// end of file //////////////////////////// */

