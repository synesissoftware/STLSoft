/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/controls/functions.C/entry.c
 *
 * Purpose: C HWND lock-in tests for combo-box, list-box, and edit helpers
 *          (`winstl/controls/functions.h`).
 *
 * Created: 11th December 2026
 * Updated: 11th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/controls/functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_combobox_gettext_LPCSTR_writes(void);
static void TEST_listbox_gettext_LPCSTR_writes(void);
static void TEST_edit_getline_a_EM_GETLINE_contract(void);
static void TEST_combobox_getitemdata_CB_ERR_collision(void);
static void TEST_listbox_getitemdata_LB_ERR_collision(void);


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
        XTESTS_RUN_CASE(TEST_combobox_gettext_LPCSTR_writes);
        XTESTS_RUN_CASE(TEST_listbox_gettext_LPCSTR_writes);
        XTESTS_RUN_CASE(TEST_edit_getline_a_EM_GETLINE_contract);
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

static HWND create_combo_(HWND hwndParent)
{
    HWND const hwnd = CreateWindowExA(
        0
    ,   "COMBOBOX"
    ,   ""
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
    HWND const hwnd = CreateWindowExA(
        0
    ,   "LISTBOX"
    ,   ""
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

static HWND create_edit_(HWND hwndParent, char const* text)
{
    HWND const hwnd = CreateWindowExA(
        0
    ,   "EDIT"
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

static void TEST_combobox_gettext_LPCSTR_writes(void)
{
    HWND const parent = create_message_parent_();
    HWND const combo = create_combo_(parent);
    char buffer[64];

    TEST_INT_EQ(0, winstl_C_combobox_addstring_a(combo, "alpha"));

    memset(buffer, 'Z', sizeof(buffer));

    /* Typed LPCSTR; CB_GETLBTEXT still writes through the pointer. */
    TEST_INT_EQ(5, winstl_C_combobox_gettext(combo, 0, buffer));
    buffer[5] = '\0';
    TEST_MS_EQ("alpha", buffer);

    destroy_pair_(combo, parent);
}

static void TEST_listbox_gettext_LPCSTR_writes(void)
{
    HWND const parent = create_message_parent_();
    HWND const listbox = create_listbox_(parent);
    char buffer[64];

    TEST_INT_EQ(0, winstl_C_listbox_addstring_a(listbox, "beta"));

    memset(buffer, 'Z', sizeof(buffer));

    TEST_INT_EQ(4, winstl_C_listbox_gettext(listbox, 0, buffer));
    buffer[4] = '\0';
    TEST_MS_EQ("beta", buffer);

    destroy_pair_(listbox, parent);
}

static void TEST_edit_getline_a_EM_GETLINE_contract(void)
{
    HWND const parent = create_message_parent_();
    HWND const edit = create_edit_(parent, "first-line\r\nsecond-line");
    char buffer[64];
    int n;

    memset(buffer, 'Z', sizeof(buffer));

    n = winstl_C_edit_getline_a(edit, 0, buffer, STLSOFT_NUM_ELEMENTS(buffer));

    TEST_INT_EQ(10, n);
    buffer[n] = '\0';
    TEST_MS_EQ("first-line", buffer);

    destroy_pair_(edit, parent);
}

static void TEST_combobox_getitemdata_CB_ERR_collision(void)
{
    HWND const parent = create_message_parent_();
    HWND const combo = create_combo_(parent);
    ws_dword_t stored;
    ws_dword_t missing;

    TEST_INT_EQ(0, winstl_C_combobox_addstring_a(combo, "datum"));
    TEST_INT_NE((int)CB_ERR, (int)SendMessageA(combo, CB_SETITEMDATA, 0, (LPARAM)0xFFFFFFFFu));

    stored = winstl_C_combobox_getitemdata(combo, 0);
    missing = winstl_C_combobox_getitemdata(combo, 99);

    TEST_INT_EQ((int)0xFFFFFFFFu, (int)stored);
    TEST_INT_EQ((int)stored, (int)missing);
    TEST_INT_EQ((int)CB_ERR, (int)missing);

    destroy_pair_(combo, parent);
}

static void TEST_listbox_getitemdata_LB_ERR_collision(void)
{
    HWND const parent = create_message_parent_();
    HWND const listbox = create_listbox_(parent);
    ws_dword_t stored;
    ws_dword_t missing;

    TEST_INT_EQ(0, winstl_C_listbox_addstring_a(listbox, "datum"));
    TEST_INT_NE((int)LB_ERR, (int)SendMessageA(listbox, LB_SETITEMDATA, 0, (LPARAM)0xFFFFFFFFu));

    stored = winstl_C_listbox_getitemdata(listbox, 0);
    missing = winstl_C_listbox_getitemdata(listbox, 99);

    TEST_INT_EQ((int)0xFFFFFFFFu, (int)stored);
    TEST_INT_EQ((int)stored, (int)missing);
    TEST_INT_EQ((int)LB_ERR, (int)missing);

    destroy_pair_(listbox, parent);
}


/* ///////////////////////////// end of file //////////////////////////// */
