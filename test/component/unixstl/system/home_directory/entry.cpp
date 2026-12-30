/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/unixstl/system/home_directory/entry.cpp
 *
 * Purpose: Component-tests for UnixSTL `unixstl/system/home_directory.hpp`.
 *
 * Created: 9th August 2026
 * Updated: 31st December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <unixstl/system/home_directory.hpp>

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

    static void TEST_HOME_DIRECTORY_NON_EMPTY();
#ifdef _WIN32

    static void TEST_home_directory_w_CASE_INSENSITIVITY();
#endif /* _WIN32 */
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
        XTESTS_RUN_CASE(TEST_HOME_DIRECTORY_NON_EMPTY);
#ifdef _WIN32

        XTESTS_RUN_CASE(TEST_home_directory_w_CASE_INSENSITIVITY);
#endif /* _WIN32 */

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_HOME_DIRECTORY_NON_EMPTY()
{
    unixstl::home_directory_a home;

    TEST_INT_GT(0, home.length());
#ifdef _WIN32

    /* UNIXem synthesises HOMEDRIVE+HOMEPATH when HOME is absent, so the
     * path is drive-rooted (for example C:\Users\...).
     */
    TEST_BOOLEAN_TRUE(
        '/' == home.c_str()[0] ||
        '\\' == home.c_str()[0] ||
        ':' == home.c_str()[1]
    );
#else

    TEST_CHAR_EQ('/', home.c_str()[0]);
#endif /* _WIN32 */
}
#ifdef _WIN32

/* The Windows CRT (UNIXem) folds case. "HOME" is absent, so only a lookup
 * that ignores case can find "Home".
 *
 * Each specialisation reads the environment once per process, on first use,
 * so this case must be the only user of `home_directory_w`.
 */
static void TEST_home_directory_w_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_HOME("HOME", NULL);
    platformstl::environment_variable_scope const   scope_Home("Home", "/stlsoft/test/home");

    unixstl::home_directory_w const                 home;

    TEST_WS_EQ(L"/stlsoft/test/home", home.c_str());
}
#endif /* _WIN32 */
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

