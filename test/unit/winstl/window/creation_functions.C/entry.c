/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/creation_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_CreateWindow*`.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/creation_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_winstl_C_CreateWindowEx_STATIC(void);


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
        XTESTS_RUN_CASE(TEST_winstl_C_CreateWindowEx_STATIC);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_winstl_C_CreateWindowEx_STATIC(void)
{
    HINSTANCE const hinst = GetModuleHandle(NULL);
    HWND            hwnd;

    hwnd = winstl_C_CreateWindowExA(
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
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));

    hwnd = winstl_C_CreateWindowExW(
        0
    ,   L"STATIC"
    ,   L""
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));

    hwnd = winstl_C_CreateWindowEx(
        0
    ,   TEXT("STATIC")
    ,   TEXT("")
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));

    hwnd = winstl_C_CreateWindowA(
        "STATIC"
    ,   ""
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));

    hwnd = winstl_C_CreateWindowW(
        L"STATIC"
    ,   L""
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));

    hwnd = winstl_C_CreateWindow(
        TEXT("STATIC")
    ,   TEXT("")
    ,   WS_POPUP
    ,   0
    ,   0
    ,   1
    ,   1
    ,   NULL
    ,   NULL
    ,   hinst
    ,   NULL
    );
    TEST_PTR_NE(NULL, hwnd);
    TEST_BOOLEAN_TRUE(DestroyWindow(hwnd));
}

/* ///////////////////////////// end of file //////////////////////////// */

