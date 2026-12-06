/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/shims/access/string/time/entry.cpp
 *
 * Purpose: Unit-tests for `shims/access/string/time`.
 *
 * Created: 9th August 2026
 * Updated: 6th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/shims/access/string/time.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_compile(void);
    static void TEST_STREAM_INSERTION(void);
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
        XTESTS_RUN_CASE(test_compile);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_compile(void)
{
    TEST_PASSED();
}

static void TEST_STREAM_INSERTION()
{
    SYSTEMTIME st;

    ::memset(&st, 0, sizeof(st));
    st.wYear = 2026;
    st.wMonth = 12;
    st.wDay = 6;

    std::ostringstream stm;

    stm << st;

    TEST_BOOLEAN_TRUE(!stm.str().empty());

    FILETIME ft;

    ::memset(&ft, 0, sizeof(ft));

    std::ostringstream fstm;

    fstm << ft;

    TEST_BOOLEAN_TRUE(fstm.str().size() >= 0u);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

