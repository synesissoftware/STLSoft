/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/path/entry.cpp
 *
 * Purpose: Component-tests for `filesystem/path`.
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

#include <winstl/filesystem/path.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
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

    static void test_join(void);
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
        XTESTS_RUN_CASE(test_join);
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

static void test_join(void)
{
    winstl::path p("C:/temp");
    p.push("file.txt");
    TEST_MS_EQ("C:/temp/file.txt", stlsoft::c_str_ptr_a(p));
}

static void TEST_STREAM_INSERTION()
{
    winstl::path_a const    p("C:/temp/file.txt");
    std::ostringstream      stm;

    stm << p;

    TEST_MS_EQ(stlsoft::c_str_ptr_a(p), stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

