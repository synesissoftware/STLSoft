/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/unixstl/system/directory_functions/entry.cpp
 *
 * Purpose: Component-tests for UnixSTL `unixstl/system/directory_functions.h`.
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

#include <unixstl/system/directory_functions.h>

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

#if !defined(PATH_MAX)
# define PATH_MAX                                           (4096)
#endif


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_get_home_directory();
    static void TEST_get_home_directory_CASE_SENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_get_home_directory);
        XTESTS_RUN_CASE(TEST_get_home_directory_CASE_SENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_get_home_directory()
{
    char buf[PATH_MAX];

    size_t const n = unixstl::get_home_directory(buf, STLSOFT_NUM_ELEMENTS(buf));

    TEST_INT_GT(0u, n);
#ifdef _WIN32

    /* UNIXem synthesises HOMEDRIVE+HOMEPATH when HOME is absent, so the
     * path is drive-rooted (for example C:\Users\...).
     */
    TEST_BOOLEAN_TRUE('/' == buf[0] || '\\' == buf[0] || ':' == buf[1]);
#else

    TEST_CHAR_EQ('/', buf[0]);
#endif /* _WIN32 */
}

/* UNIX names are case-sensitive; the Windows CRT (UNIXem) folds case.
 *
 * "HOME" is absent, so only a lookup that ignores case can find "Home".
 */
static void TEST_get_home_directory_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const scope_HOME("HOME", NULL);
    platformstl::environment_variable_scope const scope_Home("Home", "/stlsoft/test/home");

    char            buf[PATH_MAX] = { '\0' };
    size_t const    n = unixstl::get_home_directory(buf, STLSOFT_NUM_ELEMENTS(buf));

#ifdef _WIN32

    TEST_INT_EQ(18u, n);
    TEST_MS_EQ("/stlsoft/test/home", buf);
#else

    TEST_INT_EQ(0u, n);
#endif
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

