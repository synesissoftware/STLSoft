/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/creation_functions.C/entry.c
 *
 * Purpose: C HWND lock-in tests for control-creation helpers
 *          (`winstl/controls/creation_functions.h`).
 *
 * Created: 9th August 2026
 * Updated: 31st December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/controls/creation_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_CreateStaticA_COPIES_PARENT_FONT(void);
static void TEST_CreateEditA_PRESERVES_HIGH_WORD_STYLES(void);
static void TEST_CreateCheckboxA_PRESERVES_HIGH_WORD_STYLES(void);
static void TEST_CreateStaticFrame_EXPLICIT_ID(void);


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
        XTESTS_RUN_CASE(TEST_CreateStaticA_COPIES_PARENT_FONT);
        XTESTS_RUN_CASE(TEST_CreateEditA_PRESERVES_HIGH_WORD_STYLES);
        XTESTS_RUN_CASE(TEST_CreateCheckboxA_PRESERVES_HIGH_WORD_STYLES);
        XTESTS_RUN_CASE(TEST_CreateStaticFrame_EXPLICIT_ID);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

static HWND create_message_parent_(void)
{
    HWND const hwnd = CreateWindowExA(
        0
    ,   "STATIC"
    ,   ""
    ,   WS_POPUP
    ,   0
    ,   0
    ,   0
    ,   0
    ,   HWND_MESSAGE
    ,   NULL
    ,   NULL
    ,   NULL
    );

    TEST_PTR_NE(NULL, hwnd);

    return hwnd;
}

static void destroy_pair_(HWND hwndChild, HWND hwndParent)
{
    if (NULL != hwndChild)
    {
        DestroyWindow(hwndChild);
    }
    if (NULL != hwndParent)
    {
        DestroyWindow(hwndParent);
    }
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_CreateStaticA_COPIES_PARENT_FONT(void)
{
    HWND const parent = create_message_parent_();
    HFONT const parentFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
    HWND child;
    HFONT childFont;

    TEST_PTR_NE(NULL, parentFont);

    SendMessageA(parent, WM_SETFONT, (WPARAM)parentFont, FALSE);

    child = winstl_C_CreateStaticA(parent, "label", 0, 0, 40, 16, 1);
    TEST_PTR_NE(NULL, child);

    childFont = (HFONT)SendMessageA(child, WM_GETFONT, 0, 0L);

    /* Desired: setchildfont_ applies the parent's font to the child. */
    TEST_PTR_EQ(parentFont, childFont);

    destroy_pair_(child, parent);
}

static void TEST_CreateEditA_PRESERVES_HIGH_WORD_STYLES(void)
{
    HWND const parent = create_message_parent_();
    HWND const edit = winstl_C_CreateEditA(
        parent
    ,   ""
    ,   WS_GROUP | ES_LEFT
    ,   0
    ,   0
    ,   80
    ,   24
    ,   2
    );
    DWORD style;

    TEST_PTR_NE(NULL, edit);

    style = (DWORD)GetWindowLongPtrA(edit, GWL_STYLE);

    /* Desired: caller high-word styles such as WS_GROUP are retained.
     * GetWindowLong(GWL_STYLE) always reports WS_BORDER clear on an EDIT
     * control (Microsoft KB Q83366), so WS_BORDER cannot lock this in.
     */
    TEST_INT_NE(0, (int)(style & WS_GROUP));

    destroy_pair_(edit, parent);
}

static void TEST_CreateCheckboxA_PRESERVES_HIGH_WORD_STYLES(void)
{
    HWND const parent = create_message_parent_();
    HWND const checkbox = winstl_C_CreateCheckboxA(
        parent
    ,   "check"
    ,   WS_GROUP | BS_AUTOCHECKBOX
    ,   0
    ,   0
    ,   80
    ,   24
    ,   3
    );
    DWORD style;

    TEST_PTR_NE(NULL, checkbox);

    style = (DWORD)GetWindowLongPtrA(checkbox, GWL_STYLE);

    TEST_INT_NE(0, (int)(style & WS_GROUP));

    destroy_pair_(checkbox, parent);
}

static void TEST_CreateStaticFrame_EXPLICIT_ID(void)
{
    HWND const parent = create_message_parent_();
    HWND const frame = winstl_C_CreateStaticFrame(
        parent
    ,   SS_BLACKFRAME
    ,   0
    ,   0
    ,   40
    ,   40
    ,   42
    );

    TEST_PTR_NE(NULL, frame);
    TEST_INT_EQ(42, GetDlgCtrlID(frame));

    destroy_pair_(frame, parent);
}

/* ///////////////////////////// end of file //////////////////////////// */

