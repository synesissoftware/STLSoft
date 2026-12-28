/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/clipboard/clipboard_scope/entry.cpp
 *
 * Purpose: Component tests for `winstl::clipboard_scope`.
 *
 * Created: 28th December 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/clipboard/clipboard_scope.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_clipboard_scope_CLEAR();
    static void TEST_clipboard_scope_CONSTRUCT();
    static void TEST_clipboard_scope_IS_FMT_AVAILABLE();
    static void TEST_clipboard_scope_TEXT_COUNTED();
    static void TEST_clipboard_scope_TEXT_ROUND_TRIP();
    static void TEST_clipboard_scope_UNICODE_ROUND_TRIP();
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
        XTESTS_RUN_CASE(TEST_clipboard_scope_CLEAR);
        XTESTS_RUN_CASE(TEST_clipboard_scope_CONSTRUCT);
        XTESTS_RUN_CASE(TEST_clipboard_scope_IS_FMT_AVAILABLE);
        XTESTS_RUN_CASE(TEST_clipboard_scope_TEXT_COUNTED);
        XTESTS_RUN_CASE(TEST_clipboard_scope_TEXT_ROUND_TRIP);
        XTESTS_RUN_CASE(TEST_clipboard_scope_UNICODE_ROUND_TRIP);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_clipboard_scope_CLEAR()
{
    try
    {
        {
            winstl::clipboard_scope scope;

            scope.set_data("clipboard_scope clear");
        }

        {
            winstl::clipboard_scope scope;

            TEST_BOOLEAN_TRUE(scope.is_fmt_available(CF_TEXT));

            scope.clear();

            TEST_BOOLEAN_FALSE(scope.is_fmt_available(CF_TEXT));
        }
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during CLEAR");
    }
}

static void TEST_clipboard_scope_CONSTRUCT()
{
    try
    {
        winstl::clipboard_scope scope;

        (void)scope.owner();

        TEST_PASSED();
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during CONSTRUCT");
    }
}

static void TEST_clipboard_scope_IS_FMT_AVAILABLE()
{
    try
    {
        {
            winstl::clipboard_scope scope;

            scope.clear();
            scope.set_data("clipboard_scope format");
        }

        {
            winstl::clipboard_scope scope;

            TEST_BOOLEAN_TRUE(scope.is_fmt_available(CF_TEXT));
        }
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during IS_FMT_AVAILABLE");
    }
}

static void TEST_clipboard_scope_TEXT_COUNTED()
{
    try
    {
        {
            winstl::clipboard_scope scope;

            scope.set_data("abcdef", 3);
        }

        {
            winstl::clipboard_scope scope;
            char const*             cstr = NULL;

            scope.get_data(cstr);

            TEST_PTR_NOT_NULL(cstr);
            TEST_MS_EQ("abc", cstr);
        }
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during TEXT_COUNTED");
    }
}

static void TEST_clipboard_scope_TEXT_ROUND_TRIP()
{
    static char const TEXT_TO_SET[] = "Text from clipboard_scope demo.";

    try
    {
        {
            winstl::clipboard_scope scope;

            scope.set_data(TEXT_TO_SET);
        }

        {
            winstl::clipboard_scope scope;
            char const*             cstr = NULL;

            scope.get_data(cstr);

            TEST_PTR_NOT_NULL(cstr);
            TEST_MS_EQ(TEXT_TO_SET, cstr);
        }
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during TEXT_ROUND_TRIP");
    }
}

static void TEST_clipboard_scope_UNICODE_ROUND_TRIP()
{
    static wchar_t const TEXT_TO_SET[] = L"Text from clipboard_scope Unicode.";

    try
    {
        {
            winstl::clipboard_scope scope;

            scope.set_data(TEXT_TO_SET);
        }

        {
            winstl::clipboard_scope scope;
            wchar_t const*          cstr = NULL;

            scope.get_data(cstr);

            TEST_PTR_NOT_NULL(cstr);
            TEST_WS_EQ(TEXT_TO_SET, cstr);
        }
    }
    catch (winstl::clipboard_scope_exception const&)
    {
        TEST_FAIL("clipboard_scope threw during UNICODE_ROUND_TRIP");
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

