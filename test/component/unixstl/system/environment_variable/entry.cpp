/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/unixstl/system/environment_variable/entry.cpp
 *
 * Purpose: Unit-tests for `unixstl::environment_variable`.
 *
 * Created: 11th August 2010
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <unixstl/system/environment_variable.hpp>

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

    static void TEST_environment_variable_PATH_MATCHES_getenv();
    static void TEST_environment_variable_CASE_SENSITIVITY();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.component.unixstl.system.environment_variable", verbosity))
    {
        XTESTS_RUN_CASE(TEST_environment_variable_PATH_MATCHES_getenv);
        XTESTS_RUN_CASE(TEST_environment_variable_CASE_SENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_environment_variable_PATH_MATCHES_getenv()
{
    char const* const PATH = ::getenv("PATH");

    if (NULL != PATH)
    {
        unixstl::environment_variable ev_PATH("PATH");

        TEST_MS_EQ(PATH, ev_PATH);
    }
}

/* UNIX names are case-sensitive; the Windows CRT (UNIXem) folds case.
 */
static void TEST_environment_variable_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_lower("stlsoft_test_unixstl_ev", NULL);
    platformstl::environment_variable_scope const   scope_upper("STLSOFT_TEST_UNIXSTL_EV", "Value-1");

    unixstl::environment_variable const             lower("stlsoft_test_unixstl_ev");
    unixstl::environment_variable const             upper("STLSOFT_TEST_UNIXSTL_EV");

    TEST_MS_EQ("Value-1", upper);
#ifdef _WIN32

    TEST_MS_EQ("Value-1", lower);
#else

    TEST_INT_EQ(0u, lower.size());
#endif
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

