/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/security/security_initialisers/entry.cpp
 *
 * Purpose: Unit-tests for COM security initialiser helpers.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/security/security_initialisers.hpp>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <comstl/util/initialisers.hpp>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CoInitSecurity_APPID();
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
        XTESTS_RUN_CASE(TEST_CoInitSecurity_APPID);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_CoInitSecurity_APPID()
{
    /* COM must be initialised on the calling thread before
     * CoInitializeSecurity() is called.
     */
    comstl::com_init_nothrow    coinit;

    XTESTS_REQUIRE(TEST_BOOLEAN_TRUE(coinit.is_initialised()));

    GUID const  appid = GUID_NULL;
    HRESULT     hr    = comstl::CoInitSecurity(appid, -1, NULL, RPC_C_AUTHN_LEVEL_NONE, RPC_C_IMP_LEVEL_IDENTIFY, NULL, EOAC_NONE);

    /* RPC_E_TOO_LATE means that security has already been initialised for
     * the process, which is acceptable for this smoke test.
     */
    if (RPC_E_TOO_LATE != hr)
    {
        TEST_INT_EQ(S_OK, hr);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

