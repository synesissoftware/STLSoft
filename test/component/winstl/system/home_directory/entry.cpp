/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/system/home_directory/entry.cpp
 *
 * Purpose: Component-tests for `system/home_directory`.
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

#include <winstl/system/home_directory.hpp>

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

    static void TEST_home_directory_w_CASE_INSENSITIVITY();
    static void TEST_NON_EMPTY();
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
        /* must be first: see its comment */
        XTESTS_RUN_CASE(TEST_home_directory_w_CASE_INSENSITIVITY);
        XTESTS_RUN_CASE(TEST_NON_EMPTY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

/* The names the library uses are absent, so only a lookup that ignores case
 * can find "UserProfile".
 *
 * Each specialisation reads the environment once per process, on first use,
 * so this case must precede any other use of `home_directory_w` (which is
 * what `home_directory` is in a Unicode build).
 */
static void TEST_home_directory_w_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_HOMEDRIVE("HOMEDRIVE", NULL);
    platformstl::environment_variable_scope const   scope_HOMEPATH("HOMEPATH", NULL);
    platformstl::environment_variable_scope const   scope_USERPROFILE("USERPROFILE", NULL);
    platformstl::environment_variable_scope const   scope_UserProfile("UserProfile", "X:\\Users\\me");

    winstl::home_directory_w const                  dir;

    TEST_WS_EQ(L"X:\\Users\\me", dir.c_str());
}

static void TEST_NON_EMPTY()
{
    winstl::home_directory dir;
    TEST_INT_NE(0u, dir.length());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

