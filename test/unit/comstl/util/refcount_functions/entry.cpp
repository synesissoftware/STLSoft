/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/util/refcount_functions/entry.cpp
 *
 * Purpose: Unit-tests for COM reference-count helpers.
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

#include "../../helpers/mock_unknown.hpp"

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_AddRef_Release();
    static void TEST_safe_addref_Release();
    static void TEST_release_set_null();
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
        XTESTS_RUN_CASE(TEST_AddRef_Release);
        XTESTS_RUN_CASE(TEST_safe_addref_Release);
        XTESTS_RUN_CASE(TEST_release_set_null);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * names
 */

namespace {

using test_comstl::mock_unknown;
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_AddRef_Release()
{
    mock_unknown* p = new mock_unknown();

    TEST_INT_EQ(2u, p->AddRef());
    comstl::comstl_C_release(p);
    TEST_INT_EQ(1u, p->m_ref);
    p->Release();
}

static void TEST_safe_addref_Release()
{
    mock_unknown* p = new mock_unknown();

    /* safe_* accept NULL; bare release(NULL) currently crashes in release
     * builds (no assert) — step 25 should add the same MESSAGE_ASSERT as
     * addref (still "cannot be null"; use safe_release for nullable).
     */
    comstl::comstl_C_safe_addref(NULL);
    comstl::comstl_C_safe_release(NULL);

    comstl::comstl_C_safe_addref(p);
    TEST_INT_EQ(2u, p->m_ref);
    comstl::comstl_C_safe_release(p);
    p->Release();
}

static void TEST_release_set_null()
{
    mock_unknown* p = new mock_unknown();

    comstl::release_set_null(p);
    TEST_PTR_EQ(NULL, p);

    comstl::release_set_null(p);
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
