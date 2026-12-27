/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/shell/memory/functions/entry.cpp
 *
 * Purpose: Unit-tests for shell memory helper functions.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <winstl/shell/memory/functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_SHMemGetSize();
    static void TEST_SHMemGetSize_ZERO_LENGTH();
    static void TEST_SHMemDidAlloc();
    static void TEST_SHMemDidAlloc_NULL();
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
        XTESTS_RUN_CASE(TEST_SHMemGetSize);
        XTESTS_RUN_CASE(TEST_SHMemGetSize_ZERO_LENGTH);
        XTESTS_RUN_CASE(TEST_SHMemDidAlloc);
        XTESTS_RUN_CASE(TEST_SHMemDidAlloc_NULL);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_SHMemGetSize()
{
    void* pv = winstl::SHMemAlloc(16);

    TEST_PTR_NE(NULL, pv);
    TEST_INT_EQ(16u, winstl::SHMemGetSize(pv));
    winstl::SHMemFree(pv);
}

static void TEST_SHMemGetSize_ZERO_LENGTH()
{
    /* A zero-length shell block reports size 0; SHGetMalloc failure returns
     * (ws_size_t)-1 with last-error set.
     */
    void* pv = winstl::SHMemAlloc(0);

    TEST_PTR_NE(NULL, pv);
    TEST_INT_EQ(0u, winstl::SHMemGetSize(pv));
    winstl::SHMemFree(pv);
}

static void TEST_SHMemDidAlloc()
{
    void* pv = winstl::SHMemAlloc(8);
    int   stack;

    TEST_PTR_NE(NULL, pv);
    TEST_INT_EQ(1, winstl::SHMemDidAlloc(pv));
    TEST_INT_EQ(0, winstl::SHMemDidAlloc(&stack));
    winstl::SHMemFree(pv);
}

static void TEST_SHMemDidAlloc_NULL()
{
    /* IMalloc::DidAlloc(NULL) is "cannot determine" (−1). SHGetMalloc
     * failure also yields −1 (with last-error set). Free paths should
     * require DidAlloc == 1.
     */
    TEST_INT_EQ(-1, winstl::SHMemDidAlloc(NULL));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

