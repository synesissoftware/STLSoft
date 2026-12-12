/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/util/refcount_functions.C/entry.c
 *
 * Purpose: Unit-tests for `comstl_C_addref` / `release` / `safe_*` (C API;
 *          headers also claim C++-only).
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/util/refcount_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_addref_release_ON_STREAM(void);
static void TEST_safe_addref_safe_release_NULL(void);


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
        XTESTS_RUN_CASE(TEST_addref_release_ON_STREAM);
        XTESTS_RUN_CASE(TEST_safe_addref_safe_release_NULL);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_addref_release_ON_STREAM(void)
{
    IStream* pstm = NULL;

    TEST_INT_EQ((int)S_OK, (int)CreateStreamOnHGlobal(NULL, TRUE, &pstm));
    TEST_PTR_NOT_NULL(pstm);

    comstl_C_addref((LPUNKNOWN)pstm);
    comstl_C_release((LPUNKNOWN)pstm);

    pstm->lpVtbl->Release(pstm);
}

static void TEST_safe_addref_safe_release_NULL(void)
{
    comstl_C_safe_addref(NULL);
    comstl_C_safe_release(NULL);
}


/* ///////////////////////////// end of file //////////////////////////// */
