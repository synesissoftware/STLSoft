/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/stlsoft/system/environment/functions/entry.cpp
 *
 * Purpose: Component-tests for `stlsoft/system/environment/functions`.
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

#include <stlsoft/system/environment/functions.h>
#include <stlsoft/system/environment/functions.hpp>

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

    static void TEST_environment_variable_exists();
    static void TEST_environment_variable_exists_CASE_SENSITIVITY();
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
        XTESTS_RUN_CASE(TEST_environment_variable_exists);
        XTESTS_RUN_CASE(TEST_environment_variable_exists_CASE_SENSITIVITY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_environment_variable_exists()
{
    TEST_BOOLEAN_TRUE(0 != stlsoft::stlsoft_C_environment_variable_exists_m("PATH"));
}

/* UNIX names are case-sensitive; the Windows CRT folds case.
 */
static void TEST_environment_variable_exists_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const lower("stlsoft_test_stlsoft_eve", NULL);
    platformstl::environment_variable_scope const upper("STLSOFT_TEST_STLSOFT_EVE", "1");

    TEST_BOOLEAN_TRUE(0 != stlsoft::stlsoft_C_environment_variable_exists_m("STLSOFT_TEST_STLSOFT_EVE"));
#ifdef _WIN32

    TEST_BOOLEAN_TRUE(0 != stlsoft::stlsoft_C_environment_variable_exists_m("stlsoft_test_stlsoft_eve"));
#else

    TEST_BOOLEAN_FALSE(0 != stlsoft::stlsoft_C_environment_variable_exists_m("stlsoft_test_stlsoft_eve"));
#endif
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

