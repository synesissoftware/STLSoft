/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/creation_functions/entry.cpp
 *
 * Purpose: HWND lock-in tests for control-creation helpers
 *          (`winstl/controls/creation_functions.h`).
 *
 * Created: 11th December 2026
 * Updated: 11th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/controls/creation_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

#include <string>

#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CreateStatic_copies_parent_font();
    static void TEST_CreateEditA_preserves_high_word_styles();
    static void TEST_CreateCheckboxA_preserves_high_word_styles();
    static void TEST_CreateEdit_template_string();
    static void TEST_CreateStaticFrame_default_id_is_not_0xFFFF();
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
        XTESTS_RUN_CASE(TEST_CreateStatic_copies_parent_font);
        XTESTS_RUN_CASE(TEST_CreateEditA_preserves_high_word_styles);
        XTESTS_RUN_CASE(TEST_CreateCheckboxA_preserves_high_word_styles);
        XTESTS_RUN_CASE(TEST_CreateEdit_template_string);
        XTESTS_RUN_CASE(TEST_CreateStaticFrame_default_id_is_not_0xFFFF);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

namespace {

static HWND create_message_parent_()
{
    HWND const hwnd = ::CreateWindowExW(
        0
    ,   L"STATIC"
    ,   L""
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
        ::DestroyWindow(hwndChild);
    }
    if (NULL != hwndParent)
    {
        ::DestroyWindow(hwndParent);
    }
}

} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_CreateStatic_copies_parent_font()
{
    HWND const parent = create_message_parent_();
    HFONT const parentFont = stlsoft_reinterpret_cast(HFONT, ::GetStockObject(DEFAULT_GUI_FONT));
    HWND child;

    TEST_PTR_NE(NULL, parentFont);

    ::SendMessageW(parent, WM_SETFONT, stlsoft_reinterpret_cast(WPARAM, parentFont), FALSE);

    child = winstl_C_CreateStaticA(parent, "label", 0, 0, 40, 16, 1);
    TEST_PTR_NE(NULL, child);

    {
        HFONT const childFont = stlsoft_reinterpret_cast(
            HFONT
        ,   ::SendMessageW(child, WM_GETFONT, 0, 0L)
        );

        /* Desired: setchildfont_ applies the parent's font to the child. */
        TEST_PTR_EQ(parentFont, childFont);
    }

    destroy_pair_(child, parent);
}

static void TEST_CreateEditA_preserves_high_word_styles()
{
    HWND const parent = create_message_parent_();
    HWND const edit = winstl_C_CreateEditA(
        parent
    ,   ""
    ,   WS_BORDER | ES_LEFT
    ,   0
    ,   0
    ,   80
    ,   24
    ,   2
    );
    DWORD style;

    TEST_PTR_NE(NULL, edit);

    style = stlsoft_static_cast(DWORD, ::GetWindowLongPtrW(edit, GWL_STYLE));

    /* Desired: caller high-word styles such as WS_BORDER are retained. */
    TEST_INT_NE(0, (int)(style & WS_BORDER));

    destroy_pair_(edit, parent);
}

static void TEST_CreateCheckboxA_preserves_high_word_styles()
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

    style = stlsoft_static_cast(DWORD, ::GetWindowLongPtrW(checkbox, GWL_STYLE));

    TEST_INT_NE(0, (int)(style & WS_GROUP));

    destroy_pair_(checkbox, parent);
}

static void TEST_CreateEdit_template_string()
{
    HWND const parent = create_message_parent_();
    std::string const text("templated");
    HWND const edit = winstl::CreateEdit(
        parent
    ,   text
    ,   ES_LEFT
    ,   0
    ,   0
    ,   80
    ,   24
    ,   4
    );
    char buffer[64];

    TEST_PTR_NE(NULL, edit);

    ::memset(buffer, 0, sizeof(buffer));
    TEST_INT_EQ((int)text.size(), (int)::GetWindowTextA(edit, buffer, (int)sizeof(buffer)));
    TEST_MS_EQ(text.c_str(), buffer);

    destroy_pair_(edit, parent);
}

static void TEST_CreateStaticFrame_default_id_is_not_0xFFFF()
{
    HWND const parent = create_message_parent_();
    HWND const frame = winstl::CreateStaticFrame(
        parent
    ,   SS_BLACKFRAME
    ,   0
    ,   0
    ,   40
    ,   40
    );
    int id;

    TEST_PTR_NE(NULL, frame);

    id = ::GetDlgCtrlID(frame);

    /* Default id is 0 ("no id"), not the 0xFFFF from (HMENU)-1. */
    TEST_INT_EQ(0, id);
    TEST_INT_NE(0xFFFF, id);

    destroy_pair_(frame, parent);
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
