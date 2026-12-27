/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/gdi_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_get_*` GDI helpers.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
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

static void TEST_get_LOGBRUSH_stock(void);
static void TEST_get_LOGFONT_stock(void);
static void TEST_get_BITMAP_stock(void);
static void TEST_get_LOGPEN_stock(void);
static void TEST_get_object_failure_returns_zero(void);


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
        XTESTS_RUN_CASE(TEST_get_LOGBRUSH_stock);
        XTESTS_RUN_CASE(TEST_get_LOGFONT_stock);
        XTESTS_RUN_CASE(TEST_get_BITMAP_stock);
        XTESTS_RUN_CASE(TEST_get_LOGPEN_stock);
        XTESTS_RUN_CASE(TEST_get_object_failure_returns_zero);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_get_LOGBRUSH_stock(void)
{
    LOGBRUSH lb;
    HBRUSH   hbr = GetStockObject(BLACK_BRUSH);

    memset(&lb, 0xCC, sizeof(lb));
    TEST_INT_EQ(sizeof(LOGBRUSH), winstl_C_get_LOGBRUSH(hbr, &lb));
    TEST_INT_EQ(BS_SOLID, lb.lbStyle);
}

static void TEST_get_LOGFONT_stock(void)
{
    LOGFONT lf;
    HFONT   hfont = GetStockObject(SYSTEM_FONT);

    memset(&lf, 0xCC, sizeof(lf));
    TEST_INT_EQ(sizeof(LOGFONT), winstl_C_get_LOGFONT(hfont, &lf));
}

static void TEST_get_BITMAP_stock(void)
{
    BITMAP  bm;
    HBITMAP hbmp = CreateBitmap(1, 1, 1, 1, NULL);

    TEST_PTR_NE(NULL, hbmp);
    memset(&bm, 0xCC, sizeof(bm));
    TEST_INT_EQ(sizeof(BITMAP), winstl_C_get_BITMAP(hbmp, &bm));
    TEST_INT_EQ(1, bm.bmWidth);
    TEST_INT_EQ(1, bm.bmHeight);
    DeleteObject(hbmp);
}

static void TEST_get_LOGPEN_stock(void)
{
    LOGPEN lp;
    HPEN   hpen = GetStockObject(BLACK_PEN);

    memset(&lp, 0xCC, sizeof(lp));
    TEST_INT_EQ(sizeof(LOGPEN), winstl_C_get_LOGPEN(hpen, &lp));
}

static void TEST_get_object_failure_returns_zero(void)
{
    LOGBRUSH lb;

    memset(&lb, 0xCC, sizeof(lb));
    TEST_INT_EQ(0u, winstl_C_get_LOGBRUSH(NULL, &lb));
}

/* ///////////////////////////// end of file //////////////////////////// */

