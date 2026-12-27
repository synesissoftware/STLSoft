/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/containers/unsorted_map/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/containers/unsorted_map`.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/containers/unsorted_map.hpp>
#include <vector>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_UNSORTED_MAP_push_back();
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
        XTESTS_RUN_CASE(TEST_UNSORTED_MAP_push_back);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_UNSORTED_MAP_push_back()
{
    stlsoft::unsorted_map<int, int> m;
    m.push_back(1, 10);
    m.push_back(2, 20);
    TEST_INTEGER_EQUAL(2, static_cast<int>(m.size()));
    TEST_INTEGER_EQUAL(10, m[0].second);
    TEST_INTEGER_EQUAL(20, m[1].second);

    stlsoft::unsorted_map<int, int> const& cm = m;

    TEST_BOOLEAN_TRUE(cm.cbegin() == cm.begin());
    TEST_BOOLEAN_TRUE(cm.cend() == cm.end());
    TEST_INTEGER_EQUAL(1, cm.cbegin()->first);
    TEST_INTEGER_EQUAL(10, cm.cbegin()->second);
    TEST_INTEGER_EQUAL(2, (cm.cend() - 1)->first);
    TEST_INTEGER_EQUAL(20, (cm.cend() - 1)->second);
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_BOOLEAN_TRUE(cm.crbegin() == cm.rbegin());
    TEST_BOOLEAN_TRUE(cm.crend() == cm.rend());
    TEST_INTEGER_EQUAL(2, cm.crbegin()->first);
    TEST_INTEGER_EQUAL(20, cm.crbegin()->second);
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

