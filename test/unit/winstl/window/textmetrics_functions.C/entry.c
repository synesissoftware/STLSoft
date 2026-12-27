/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/textmetrics_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_get_textmetrics*`.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/textmetrics_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_get_textmetrics_desktop_DC(void);
static void TEST_get_textmetrics_failure_returns_zero(void);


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
        XTESTS_RUN_CASE(TEST_get_textmetrics_desktop_DC);
        XTESTS_RUN_CASE(TEST_get_textmetrics_failure_returns_zero);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_get_textmetrics_desktop_DC(void)
{
    HDC hdc = GetDC(NULL);

    TEST_PTR_NE(NULL, hdc);
    {
        TEXTMETRICA tma = winstl_C_get_textmetrics_a(hdc);
        TEXTMETRICW tmw = winstl_C_get_textmetrics_w(hdc);
        TEXTMETRIC  tm = winstl_C_get_textmetrics(hdc);

        TEST_INT_NE(0, tma.tmHeight);
        TEST_INT_NE(0, tmw.tmHeight);
        TEST_INT_NE(0, tm.tmHeight);
    }
    ReleaseDC(NULL, hdc);
}

static void TEST_get_textmetrics_failure_returns_zero(void)
{
    TEXTMETRICA tma = winstl_C_get_textmetrics_a(NULL);
    TEXTMETRICW tmw = winstl_C_get_textmetrics_w(NULL);

    TEST_INT_EQ(0, tma.tmHeight);
    TEST_INT_EQ(0, tma.tmAscent);
    TEST_INT_EQ(0, tmw.tmHeight);
    TEST_INT_EQ(0, tmw.tmAscent);
}

/* ///////////////////////////// end of file //////////////////////////// */

