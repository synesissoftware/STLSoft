/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/error/excepinfo_functions/entry.cpp
 *
 * Purpose: Unit-tests for EXCEPINFO helper functions.
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/error/excepinfo_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_EXCEPINFO_free();
    static void TEST_EXCEPINFO_free_NULL();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    OleInitialize(NULL);

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_EXCEPINFO_free);
        XTESTS_RUN_CASE(TEST_EXCEPINFO_free_NULL);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_EXCEPINFO_free()
{
    EXCEPINFO xi;

    memset(&xi, 0, sizeof(xi));
    xi.bstrSource = ::SysAllocString(L"src");
    xi.bstrDescription = ::SysAllocString(L"desc");
    xi.bstrHelpFile = ::SysAllocString(L"help");

    comstl::EXCEPINFO_free(&xi);

    TEST_PTR_EQ(NULL, xi.bstrSource);
    TEST_PTR_EQ(NULL, xi.bstrDescription);
    TEST_PTR_EQ(NULL, xi.bstrHelpFile);
}

static void TEST_EXCEPINFO_free_NULL()
{
    /* Desired: NULL is a no-op. Expect red until step 23. */
    comstl::EXCEPINFO_free(NULL);
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
