/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/functions/entry.cpp
 *
 * Purpose: HWND lock-in tests for combo-box, list-box, and edit helpers
 *          (`winstl/controls/functions.h`).
 *
 * Created: 11th December 2026
 * Updated: 12th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/controls/functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <string>

#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_combobox_gettext_writes_through_buffer();
    static void TEST_listbox_gettext_writes_through_buffer();
    static void TEST_combobox_insertstring_template_wide();
    static void TEST_listbox_insertstring_template_wide();
    static void TEST_edit_getline_EM_GETLINE_contract();
    static void TEST_combobox_getitemdata_CB_ERR_collision();
    static void TEST_listbox_getitemdata_LB_ERR_collision();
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
        XTESTS_RUN_CASE(TEST_combobox_gettext_writes_through_buffer);
        XTESTS_RUN_CASE(TEST_listbox_gettext_writes_through_buffer);
        XTESTS_RUN_CASE(TEST_combobox_insertstring_template_wide);
        XTESTS_RUN_CASE(TEST_listbox_insertstring_template_wide);
        XTESTS_RUN_CASE(TEST_edit_getline_EM_GETLINE_contract);
        XTESTS_RUN_CASE(TEST_combobox_getitemdata_CB_ERR_collision);
        XTESTS_RUN_CASE(TEST_listbox_getitemdata_LB_ERR_collision);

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

static HWND create_combo_(HWND hwndParent)
{
    HWND const hwnd = ::CreateWindowExW(
        0
    ,   L"COMBOBOX"
    ,   L""
    ,   WS_CHILD | CBS_DROPDOWNLIST
    ,   0
    ,   0
    ,   120
    ,   200
    ,   hwndParent
    ,   NULL
    ,   NULL
    ,   NULL
    );

    TEST_PTR_NE(NULL, hwnd);

    return hwnd;
}

static HWND create_listbox_(HWND hwndParent)
{
    HWND const hwnd = ::CreateWindowExW(
        0
    ,   L"LISTBOX"
    ,   L""
    ,   WS_CHILD | LBS_HASSTRINGS | LBS_NOTIFY
    ,   0
    ,   0
    ,   120
    ,   200
    ,   hwndParent
    ,   NULL
    ,   NULL
    ,   NULL
    );

    TEST_PTR_NE(NULL, hwnd);

    return hwnd;
}

static HWND create_edit_(HWND hwndParent, wchar_t const* text)
{
    HWND const hwnd = ::CreateWindowExW(
        0
    ,   L"EDIT"
    ,   text
    ,   WS_CHILD | ES_MULTILINE | ES_AUTOVSCROLL
    ,   0
    ,   0
    ,   200
    ,   80
    ,   hwndParent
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

static void TEST_combobox_gettext_writes_through_buffer()
{
    HWND const parent = create_message_parent_();
    HWND const combo = create_combo_(parent);

    TEST_INT_EQ(0, winstl::combobox_addstring_a(combo, "alpha"));

    {
        char buffer[64];

        ::memset(buffer, 'Z', sizeof(buffer));
        buffer[sizeof(buffer) - 1] = '\0';

        /* C ambient gettext is typed LPTSTR and must write through the pointer. */
        TEST_INT_EQ(5, winstl::winstl_C_combobox_gettext(combo, 0, buffer));
        buffer[5] = '\0';
        TEST_MS_EQ("alpha", buffer);
    }

    {
        char buffer[64];

        ::memset(buffer, 0, sizeof(buffer));

        TEST_INT_EQ(5, winstl::combobox_gettext_a(combo, 0, buffer));
        TEST_MS_EQ("alpha", buffer);
    }

    destroy_pair_(combo, parent);
}

static void TEST_listbox_gettext_writes_through_buffer()
{
    HWND const parent = create_message_parent_();
    HWND const listbox = create_listbox_(parent);

    TEST_INT_EQ(0, winstl::listbox_addstring_a(listbox, "beta"));

    {
        char buffer[64];

        ::memset(buffer, 'Z', sizeof(buffer));

        TEST_INT_EQ(4, winstl::winstl_C_listbox_gettext(listbox, 0, buffer));
        buffer[4] = '\0';
        TEST_MS_EQ("beta", buffer);
    }

    destroy_pair_(listbox, parent);
}

static void TEST_combobox_insertstring_template_wide()
{
    HWND const parent = create_message_parent_();
    HWND const combo = create_combo_(parent);

    std::wstring const item(L"wide-item");

    TEST_INT_EQ(0, winstl::combobox_insertstring(combo, item, 0));
    TEST_INT_EQ(1, winstl::combobox_getcount(combo));

    {
        wchar_t buffer[64];

        ::memset(buffer, 0, sizeof(buffer));

        TEST_INT_EQ((int)item.size(), winstl::combobox_gettext_w(combo, 0, buffer));
        TEST_WS_EQ(item.c_str(), buffer);
    }

    destroy_pair_(combo, parent);
}

static void TEST_listbox_insertstring_template_wide()
{
    HWND const parent = create_message_parent_();
    HWND const listbox = create_listbox_(parent);

    std::wstring const item(L"wide-list");

    TEST_INT_EQ(0, winstl::listbox_insertstring(listbox, item, 0));
    TEST_INT_EQ(1, winstl::listbox_getcount(listbox));

    {
        wchar_t buffer[64];

        ::memset(buffer, 0, sizeof(buffer));

        TEST_INT_EQ((int)item.size(), winstl::listbox_gettext_w(listbox, 0, buffer));
        TEST_WS_EQ(item.c_str(), buffer);
    }

    destroy_pair_(listbox, parent);
}

static void TEST_edit_getline_EM_GETLINE_contract()
{
    HWND const parent = create_message_parent_();
    HWND const edit = create_edit_(parent, L"first-line\r\nsecond-line");

    {
        char buffer[64];
        int n;

        ::memset(buffer, 'Z', sizeof(buffer));

        /* EM_GETLINE: first word of buffer carries cchBuffer; result is not
         * NUL-terminated by the control.
         */
        n = winstl::edit_getline(edit, 0, buffer, STLSOFT_NUM_ELEMENTS(buffer));

        TEST_INT_GE(0, n);
        TEST_INT_EQ(10, n);
        buffer[n] = '\0';
        TEST_MS_EQ("first-line", buffer);
    }

    {
        wchar_t buffer[64];
        int n;

        ::memset(buffer, 0, sizeof(buffer));

        n = winstl::edit_getline(edit, 1, buffer, STLSOFT_NUM_ELEMENTS(buffer));

        TEST_INT_EQ(11, n);
        buffer[n] = L'\0';
        TEST_WS_EQ(L"second-line", buffer);
    }

    destroy_pair_(edit, parent);
}

static void TEST_combobox_getitemdata_CB_ERR_collision()
{
    HWND const parent = create_message_parent_();
    HWND const combo = create_combo_(parent);

    TEST_INT_EQ(0, winstl::combobox_addstring_a(combo, "datum"));
    TEST_INT_NE((int)CB_ERR, (int)::SendMessageW(combo, CB_SETITEMDATA, 0, (LPARAM)0xFFFFFFFFu));

    {
        winstl::ws_dword_t const stored = winstl::combobox_getitemdata(combo, 0);
        winstl::ws_dword_t const missing = winstl::combobox_getitemdata(combo, 99);

        /* Stored 0xFFFFFFFF is indistinguishable from CB_ERR (-1) as DWORD. */
        TEST_INT_EQ((int)0xFFFFFFFFu, (int)stored);
        TEST_INT_EQ((int)stored, (int)missing);
        TEST_INT_EQ((int)CB_ERR, (int)missing);
    }

    destroy_pair_(combo, parent);
}

static void TEST_listbox_getitemdata_LB_ERR_collision()
{
    HWND const parent = create_message_parent_();
    HWND const listbox = create_listbox_(parent);

    TEST_INT_EQ(0, winstl::listbox_addstring_a(listbox, "datum"));
    TEST_INT_NE((int)LB_ERR, (int)::SendMessageW(listbox, LB_SETITEMDATA, 0, (LPARAM)0xFFFFFFFFu));

    {
        winstl::ws_dword_t const stored = winstl::listbox_getitemdata(listbox, 0);
        winstl::ws_dword_t const missing = winstl::listbox_getitemdata(listbox, 99);

        TEST_INT_EQ((int)0xFFFFFFFFu, (int)stored);
        TEST_INT_EQ((int)stored, (int)missing);
        TEST_INT_EQ((int)LB_ERR, (int)missing);
    }

    destroy_pair_(listbox, parent);
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
