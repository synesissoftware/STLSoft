/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/message_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_SendMessage*`.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/message_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_winstl_C_SendMessage_trio(void);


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
        XTESTS_RUN_CASE(TEST_winstl_C_SendMessage_trio);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_winstl_C_SendMessage_trio(void)
{
    HWND hwnd = GetDesktopWindow();

    TEST_INT_EQ(0, winstl_C_SendMessageA(hwnd, WM_NULL, 0, 0));
    TEST_INT_EQ(0, winstl_C_SendMessageW(hwnd, WM_NULL, 0, 0));
    TEST_INT_EQ(0, winstl_C_SendMessage(hwnd, WM_NULL, 0, 0));
}

/* ///////////////////////////// end of file //////////////////////////// */

