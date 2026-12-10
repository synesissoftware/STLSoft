/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/error/excepinfo_functions.C/entry.c
 *
 * Purpose: Unit-tests for `comstl_C_EXCEPINFO_free` (populated instance and
 *          NULL no-op).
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

static void TEST_EXCEPINFO_free_POPULATED(void);
static void TEST_EXCEPINFO_free_NULL(void);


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
        XTESTS_RUN_CASE(TEST_EXCEPINFO_free_POPULATED);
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

static void TEST_EXCEPINFO_free_POPULATED(void)
{
    EXCEPINFO xi;

    memset(&xi, 0, sizeof(xi));
    xi.bstrSource = SysAllocString(L"src");
    xi.bstrDescription = SysAllocString(L"desc");
    xi.bstrHelpFile = SysAllocString(L"help");

    TEST_PTR_NOT_NULL(xi.bstrSource);
    TEST_PTR_NOT_NULL(xi.bstrDescription);
    TEST_PTR_NOT_NULL(xi.bstrHelpFile);

    comstl_C_EXCEPINFO_free(&xi);

    TEST_PTR_NULL(xi.bstrSource);
    TEST_PTR_NULL(xi.bstrDescription);
    TEST_PTR_NULL(xi.bstrHelpFile);
}

static void TEST_EXCEPINFO_free_NULL(void)
{
    /* Desired: NULL is a no-op (release-safe). Today COMSTL_ASSERT rejects
     * NULL and a release build would dereference — expect red until step 23.
     */
    comstl_C_EXCEPINFO_free(NULL);
}


/* ///////////////////////////// end of file //////////////////////////// */
