/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/platformstl/system/environment_variable/entry.cpp
 *
 * Purpose: Component-tests for `platformstl::environment_variable`.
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

#include <platformstl/system/environment_variable.hpp>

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

    static void TEST_PATH();
    static void TEST_environment_variable_a_CASE_SENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_environment_variable_a_CASE_SENSITIVITY);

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
#if defined(_MSC_VER)
# pragma warning(push)
# pragma warning(disable : 4996)
#endif
    char const* const path = ::getenv("PATH");
#if defined(_MSC_VER)
# pragma warning(pop)
#endif
    if (NULL != path)
    {
        platformstl::environment_variable_a ev_PATH("PATH");
        TEST_MS_EQ(path, ev_PATH);
    }
}

/* UNIX names are case-sensitive; Windows names are not.
 */
static void TEST_environment_variable_a_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_lower("stlsoft_test_platformstl_ev", NULL);
    platformstl::environment_variable_scope const   scope_upper("STLSOFT_TEST_PLATFORMSTL_EV", "Value-1");

    platformstl::environment_variable_a const       lower("stlsoft_test_platformstl_ev");
    platformstl::environment_variable_a const       upper("STLSOFT_TEST_PLATFORMSTL_EV");

    TEST_MS_EQ("Value-1", upper.c_str());
#ifdef _WIN32

    TEST_MS_EQ("Value-1", lower.c_str());
#else

    TEST_INT_EQ(0u, lower.size());
#endif
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

