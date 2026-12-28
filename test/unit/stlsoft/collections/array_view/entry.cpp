/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/collections/array_view/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/collections/array_view`.
 *
 * Created: 9th August 2026
 * Updated: 9th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/collections/array_view.hpp>
#include <vector>
#include <string>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_array_view();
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
        XTESTS_RUN_CASE(TEST_array_view);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_array_view()
{
    int arr[] = { 1, 2, 3 };
    stlsoft::array_view<int> view(arr, 3);
    TEST_INTEGER_EQUAL(3, static_cast<int>(view.size()));
    TEST_INTEGER_EQUAL(2, view[1]);

    stlsoft::array_view<int> const& cview = view;

    TEST_BOOLEAN_TRUE(cview.cbegin() == cview.begin());
    TEST_BOOLEAN_TRUE(cview.cend() == cview.end());
    TEST_INTEGER_EQUAL(1, *cview.cbegin());
    TEST_INTEGER_EQUAL(3, *(cview.cend() - 1));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_BOOLEAN_TRUE(cview.crbegin() == cview.rbegin());
    TEST_BOOLEAN_TRUE(cview.crend() == cview.rend());
    TEST_INTEGER_EQUAL(3, *cview.crbegin());
    TEST_INTEGER_EQUAL(1, *(cview.crend() - 1));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
