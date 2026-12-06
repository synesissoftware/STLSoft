/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/unixstl/filesystem/file_path_buffer/entry.cpp
 *
 * Purpose: Unit-tests for UnixSTL `unixstl/filesystem/file_path_buffer.hpp`.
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

#include <unixstl/filesystem/file_path_buffer.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>

#include <stlsoft/internal/warnings/push/suppress_deprecation_.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_file_path_buffer(void);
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
        XTESTS_RUN_CASE(test_file_path_buffer);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_file_path_buffer()
{
#if defined(__GNUC__)
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
    unixstl::file_path_buffer_a buf;
#if defined(__GNUC__)
# pragma GCC diagnostic pop
#endif

    ::strcpy(buf.data(), "/tmp/example.txt");
    TEST_MS_EQ("/tmp/example.txt", buf.c_str());
    TEST_INT_GT(0, buf.size());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

