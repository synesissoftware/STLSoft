/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/containers/fixed_array/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/containers/fixed_array`.
 *
 * Created: 9th August 2026
 * Updated: 9th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/containers/fixed_array.hpp>
#include <vector>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_fixed_array_1d();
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
        XTESTS_RUN_CASE(TEST_fixed_array_1d);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_fixed_array_1d()
{
    stlsoft::fixed_array_1d<int> arr(4, 7);
    TEST_INTEGER_EQUAL(4, static_cast<int>(arr.size()));
    TEST_INTEGER_EQUAL(7, arr[0]);
    arr[2] = 42;
    TEST_INTEGER_EQUAL(42, arr[2]);

    stlsoft::fixed_array_1d<int> const& carr = arr;

    TEST_BOOLEAN_TRUE(carr.cbegin() == carr.begin());
    TEST_BOOLEAN_TRUE(carr.cend() == carr.end());
    TEST_INTEGER_EQUAL(7, *carr.cbegin());
    TEST_INTEGER_EQUAL(7, *(carr.cend() - 1));
    TEST_INTEGER_EQUAL(42, *(carr.cbegin() + 2));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_BOOLEAN_TRUE(carr.crbegin() == carr.rbegin());
    TEST_BOOLEAN_TRUE(carr.crend() == carr.rend());
    TEST_INTEGER_EQUAL(7, *carr.crbegin());
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
