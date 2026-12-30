/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/functionals/entry.cpp
 *
 * Purpose: Component-tests for `filesystem/functionals`.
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

#include <winstl/filesystem/functionals.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_path_compare_env_CASE_INSENSITIVITY();
    static void TEST_path_exists_env_CASE_INSENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_path_compare_env_CASE_INSENSITIVITY);
        XTESTS_RUN_CASE(TEST_path_exists_env_CASE_INSENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

/* An unmatched "%name%" is left as is, and names no file, so each predicate
 * succeeds only when the differently-cased name is matched.
 */
static void TEST_path_compare_env_CASE_INSENSITIVITY()
{
    char dir[1 + _MAX_PATH] = { '\0' };

    REQUIRE(TEST_INT_NE(0u, ::GetWindowsDirectoryA(dir, STLSOFT_NUM_ELEMENTS(dir))));

    platformstl::environment_variable_scope const   scope("STLSOFT_TEST_WINSTL_FF", dir);
    winstl::path_compare_env<char> const            compare;

    TEST_BOOLEAN_TRUE(compare("%STLSOFT_TEST_WINSTL_FF%", &dir[0]));
    TEST_BOOLEAN_TRUE(compare("%stlsoft_test_winstl_ff%", &dir[0]));
    TEST_BOOLEAN_TRUE(compare("%stlsoft_test_winstl_ff%", "%StlSoft_Test_WinStl_Ff%"));
    TEST_BOOLEAN_FALSE(compare("%stlsoft_test_winstl_ff_absent%", &dir[0]));
}

static void TEST_path_exists_env_CASE_INSENSITIVITY()
{
    char dir[1 + _MAX_PATH] = { '\0' };

    REQUIRE(TEST_INT_NE(0u, ::GetWindowsDirectoryA(dir, STLSOFT_NUM_ELEMENTS(dir))));

    platformstl::environment_variable_scope const   scope("STLSOFT_TEST_WINSTL_FF", dir);
    winstl::path_exists_env<char> const             exists;

    TEST_BOOLEAN_TRUE(exists("%STLSOFT_TEST_WINSTL_FF%"));
    TEST_BOOLEAN_TRUE(exists("%stlsoft_test_winstl_ff%"));
    TEST_BOOLEAN_TRUE(exists("%StlSoft_Test_WinStl_Ff%"));
    TEST_BOOLEAN_FALSE(exists("%stlsoft_test_winstl_ff_absent%"));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

