/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/error/error_desc/entry.cpp
 *
 * Purpose: Unit-tests for `error/error_desc`.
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

#include <winstl/error/error_desc.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_success(void);
    static void test_known_error(void);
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
        XTESTS_RUN_CASE(test_success);
        XTESTS_RUN_CASE(test_known_error);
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

static void test_success(void)
{
    winstl::error_desc ed(ERROR_SUCCESS);
    TEST_PTR_NE(NULL, ed.get_description());
    TEST_INT_NE(0u, stlsoft::c_str_len(ed));
}

static void test_known_error(void)
{
    winstl::error_desc ed(ERROR_FILE_NOT_FOUND);
    TEST_PTR_NE(NULL, ed.get_description());
    TEST_INT_NE(0u, stlsoft::c_str_len(ed));
}

static void TEST_STREAM_INSERTION()
{
    winstl::error_desc const    ed(ERROR_FILE_NOT_FOUND);
    std::ostringstream          stm;

    stm << ed;

    TEST_MS_EQ(ed.get_description(), stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

