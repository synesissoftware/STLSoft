/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/util/creation_functions/entry.cpp
 *
 * Purpose: Unit-tests for COM instance creation helpers.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/util/creation_functions.hpp>
#include <comstl/util/initialisers.hpp>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_co_create_instance_FILESYSTEM_OBJECT();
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
        XTESTS_RUN_CASE(TEST_co_create_instance_FILESYSTEM_OBJECT);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_co_create_instance_FILESYSTEM_OBJECT()
{
    /* CLSIDFromProgID() and CoCreateInstance() require COM on this
     * thread.
     */
    comstl::com_init_nothrow    coinit;

    XTESTS_REQUIRE(TEST_BOOLEAN_TRUE(coinit.is_initialised()));

    IDispatch*  pdisp = NULL;
    HRESULT     hr    = comstl::co_create_instance(L"Scripting.FileSystemObject", &pdisp);

    TEST_BOOLEAN_EQ(1, SUCCEEDED(hr));
    TEST_PTR_NE(NULL, pdisp);

    if (NULL != pdisp)
    {
        pdisp->Release();
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

