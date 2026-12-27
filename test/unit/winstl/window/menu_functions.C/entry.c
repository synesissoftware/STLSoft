/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/window/menu_functions.C/entry.c
 *
 * Purpose: Unit-tests for `winstl_C_*` menu helpers.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/window/menu_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_IsMenuItemChecked_unchecked_and_checked(void);
static void TEST_IsMenuItemChecked_invalid_menu_returns_FALSE(void);
static void TEST_SetMenuItemStateById_and_Index(void);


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
        XTESTS_RUN_CASE(TEST_IsMenuItemChecked_unchecked_and_checked);
        XTESTS_RUN_CASE(TEST_IsMenuItemChecked_invalid_menu_returns_FALSE);
        XTESTS_RUN_CASE(TEST_SetMenuItemStateById_and_Index);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_IsMenuItemChecked_unchecked_and_checked(void)
{
    HMENU hmenu = CreatePopupMenu();

    TEST_PTR_NE(NULL, hmenu);
    TEST_BOOLEAN_TRUE(AppendMenu(hmenu, MF_STRING, 42, TEXT("item")));

    TEST_BOOLEAN_FALSE(winstl_C_IsMenuItemChecked(hmenu, 42));
    TEST_BOOLEAN_TRUE(CheckMenuItem(hmenu, 42, MF_BYCOMMAND | MF_CHECKED) != (DWORD)-1);
    TEST_BOOLEAN_TRUE(winstl_C_IsMenuItemChecked(hmenu, 42));

    DestroyMenu(hmenu);
}

static void TEST_IsMenuItemChecked_invalid_menu_returns_FALSE(void)
{
    SetLastError(0);
    TEST_BOOLEAN_FALSE(winstl_C_IsMenuItemChecked(NULL, 1));
}

static void TEST_SetMenuItemStateById_and_Index(void)
{
    HMENU hmenu = CreatePopupMenu();

    TEST_PTR_NE(NULL, hmenu);
    TEST_BOOLEAN_TRUE(AppendMenu(hmenu, MF_STRING, 7, TEXT("a")));
    TEST_BOOLEAN_TRUE(AppendMenu(hmenu, MF_STRING, 8, TEXT("b")));

    TEST_BOOLEAN_TRUE(winstl_C_SetMenuItemStateById(hmenu, 7, MFS_CHECKED));
    TEST_BOOLEAN_TRUE(winstl_C_IsMenuItemChecked(hmenu, 7));

    TEST_BOOLEAN_TRUE(winstl_C_SetMenuItemStateByIndex(hmenu, 1, MFS_CHECKED));
    TEST_BOOLEAN_TRUE(winstl_C_IsMenuItemChecked(hmenu, 8));

    DestroyMenu(hmenu);
}

/* ///////////////////////////// end of file //////////////////////////// */

