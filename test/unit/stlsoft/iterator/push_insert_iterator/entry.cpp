/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterator/push_insert_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::push_inserter()`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/iterator/push_insert_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>
#include <queue>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_queue_COPY();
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
        XTESTS_RUN_CASE(TEST_queue_COPY);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_queue_COPY()
{
    std::queue<int> q;

    int const ints[] =
    {
        -2,
        -1,
         0,
        +1,
        +2,
        +3,
    };

    std::copy(
        &ints[0]
    ,   &ints[0] + STLSOFT_NUM_ELEMENTS(ints)
    ,   stlsoft::push_inserter(q)
    );

    { for (size_t i = 0; STLSOFT_NUM_ELEMENTS(ints) != i; ++i)
    {
        TEST_BOOLEAN_FALSE(q.empty());
        TEST_INT_EQ(ints[i], q.front());

        q.pop();
    }}

    TEST_BOOLEAN_TRUE(q.empty());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

