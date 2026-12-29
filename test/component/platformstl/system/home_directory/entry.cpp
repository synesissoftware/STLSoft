/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/platformstl/system/home_directory/entry.cpp
 *
 * Purpose: Component-tests for `platformstl::home_directory`.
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

#include <platformstl/system/home_directory.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable.hpp>
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

#ifdef PLATFORMSTL_OS_IS_WINDOWS

    static void TEST_CASE_INSENSITIVITY();
#endif /* PLATFORMSTL_OS_IS_WINDOWS */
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
#ifdef PLATFORMSTL_OS_IS_WINDOWS

        /* must be first: see its comment */
        XTESTS_RUN_CASE(TEST_CASE_INSENSITIVITY);
#endif /* PLATFORMSTL_OS_IS_WINDOWS */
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

#ifdef PLATFORMSTL_OS_IS_WINDOWS

/* The names the library uses are absent, so only a lookup that ignores case
 * can find "UserProfile".
 *
 * `home_directory` reads the environment once per process, on first use, so
 * this case must precede any other use. The real value is retained, where
 * there is one, so that later cases still see the real home directory.
 */
static void TEST_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_a const       USERPROFILE("USERPROFILE");
    char const* const                               home = (0u != USERPROFILE.size()) ? USERPROFILE.c_str() : "X:\\Users\\me";

    platformstl::environment_variable_scope const   scope_HOMEDRIVE("HOMEDRIVE", NULL);
    platformstl::environment_variable_scope const   scope_HOMEPATH("HOMEPATH", NULL);
    platformstl::environment_variable_scope const   scope_USERPROFILE("USERPROFILE", NULL);
    platformstl::environment_variable_scope const   scope_UserProfile("UserProfile", home);

    platformstl::home_directory const               dir;

    TEST_MS_EQ(home, dir);
}
#endif /* PLATFORMSTL_OS_IS_WINDOWS */

static void TEST_NON_EMPTY()
{
    platformstl::home_directory dir;
    TEST(0u != stlsoft::c_str_len(dir));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

