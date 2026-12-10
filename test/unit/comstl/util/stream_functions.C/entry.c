/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/util/stream_functions.C/entry.c
 *
 * Purpose: Unit-tests for `comstl_C_get_stream_size` (C API; headers also
 *          claim C++-only).
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/util/stream_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_get_stream_size(void);
static void TEST_get_stream_size_NULL_PSTM(void);
static void TEST_get_stream_size_NULL_PSIZE(void);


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
        XTESTS_RUN_CASE(TEST_get_stream_size);
        XTESTS_RUN_CASE(TEST_get_stream_size_NULL_PSTM);
        XTESTS_RUN_CASE(TEST_get_stream_size_NULL_PSIZE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_get_stream_size(void)
{
    IStream*            pstm = NULL;
    ULARGE_INTEGER      size;
    unsigned char const data[] = { 1, 2, 3, 4, 5 };

    size.QuadPart = 0;

    TEST_INT_EQ((int)S_OK, (int)CreateStreamOnHGlobal(NULL, TRUE, &pstm));
    TEST_PTR_NOT_NULL(pstm);

    TEST_INT_EQ((int)S_OK, (int)pstm->lpVtbl->Write(pstm, data, sizeof(data), NULL));
    TEST_INT_EQ((int)S_OK, (int)comstl_C_get_stream_size(pstm, &size));
    TEST_INT_EQ((int)sizeof(data), (int)size.LowPart);

    pstm->lpVtbl->Release(pstm);
}

static void TEST_get_stream_size_NULL_PSTM(void)
{
    /* Desired (step 25): E_POINTER, *psize unchanged. */
    ULARGE_INTEGER size;

    size.QuadPart = 0xAABBCCDDEEFFULL;

    TEST_INT_EQ((int)E_POINTER, (int)comstl_C_get_stream_size(NULL, &size));
    TEST_INT_EQ(0xAABBCCDDEEFFULL, size.QuadPart);
}

static void TEST_get_stream_size_NULL_PSIZE(void)
{
    IStream* pstm = NULL;

    TEST_INT_EQ((int)S_OK, (int)CreateStreamOnHGlobal(NULL, TRUE, &pstm));
    TEST_PTR_NOT_NULL(pstm);

    TEST_INT_EQ((int)E_POINTER, (int)comstl_C_get_stream_size(pstm, NULL));

    pstm->lpVtbl->Release(pstm);
}


/* ///////////////////////////// end of file //////////////////////////// */
