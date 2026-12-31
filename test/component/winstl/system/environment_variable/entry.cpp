/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/system/environment_variable/entry.cpp
 *
 * Purpose: Component-tests for `system/environment_variable`.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/system/environment_variable.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_PATH();
    static void TEST_environment_variable_a_CASE_INSENSITIVITY();
    static void TEST_environment_variable_w_CASE_INSENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_PATH);
        XTESTS_RUN_CASE(TEST_environment_variable_a_CASE_INSENSITIVITY);
        XTESTS_RUN_CASE(TEST_environment_variable_w_CASE_INSENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_PATH()
{
    winstl::environment_variable ev("PATH");
    TEST_INT_NE(0u, ev.length());
}

static void TEST_environment_variable_a_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_EV", "Value-1");

    winstl::environment_variable_a const lower("stlsoft_test_winstl_ev");
    winstl::environment_variable_a const mixed("StlSoft_Test_WinStl_Ev");
    winstl::environment_variable_a const upper("STLSOFT_TEST_WINSTL_EV");

    TEST_BOOLEAN_TRUE(lower.exists());
    TEST_BOOLEAN_TRUE(mixed.exists());
    TEST_BOOLEAN_TRUE(upper.exists());

    TEST_MS_EQ("Value-1", lower.c_str());
    TEST_MS_EQ("Value-1", mixed.c_str());
    TEST_MS_EQ("Value-1", upper.c_str());
}

static void TEST_environment_variable_w_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_EV", "Value-1");

    winstl::environment_variable_w const lower(L"stlsoft_test_winstl_ev");
    winstl::environment_variable_w const mixed(L"StlSoft_Test_WinStl_Ev");
    winstl::environment_variable_w const upper(L"STLSOFT_TEST_WINSTL_EV");

    TEST_BOOLEAN_TRUE(lower.exists());
    TEST_BOOLEAN_TRUE(mixed.exists());
    TEST_BOOLEAN_TRUE(upper.exists());

    TEST_WS_EQ(L"Value-1", lower.c_str());
    TEST_WS_EQ(L"Value-1", mixed.c_str());
    TEST_WS_EQ(L"Value-1", upper.c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

