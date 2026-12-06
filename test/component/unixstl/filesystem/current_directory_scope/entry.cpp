/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/unixstl/filesystem/current_directory_scope/entry.cpp
 *
 * Purpose: Component-tests for UnixSTL `unixstl/filesystem/current_directory_scope.hpp`.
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

#include <unixstl/filesystem/current_directory_scope.hpp>
#include <unixstl/filesystem/path.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <xtests/util/temp_directory.hpp>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* UNIX header files */
#include <unistd.h>

/* Standard C++ header files */
#include <sstream>
#include <string>

/* Standard C header files */
#include <stdlib.h>

#if !defined(PATH_MAX)
# define PATH_MAX                                           (4096)
#endif


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_scope_restores_directory(void);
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
        XTESTS_RUN_CASE(test_scope_restores_directory);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * names
 */

namespace {

using xtests::cpp::util::temp_directory;
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_scope_restores_directory()
{
    char original[PATH_MAX];
    XTESTS_REQUIRE(TEST(NULL != getcwd(original, sizeof(original))));

    std::string const saved(original);

    {
        temp_directory td(temp_directory::EmptyOnOpen | temp_directory::RemoveOnClose);
        unixstl::current_directory_scope_a scope(td.c_str());

        char now[PATH_MAX];
        XTESTS_REQUIRE(TEST(NULL != getcwd(now, sizeof(now))));

        {
            std::ostringstream stm;

            stm << scope;

            TEST_MS_EQ(scope.get_previous(), stm.str().c_str());
        }

        char resolved_td[PATH_MAX];
        char resolved_now[PATH_MAX];
        XTESTS_REQUIRE(TEST(NULL != realpath(td.c_str(), resolved_td)));
        XTESTS_REQUIRE(TEST(NULL != realpath(now, resolved_now)));
        TEST_MS_EQ(resolved_td, resolved_now);
    }

    char restored[PATH_MAX];
    XTESTS_REQUIRE(TEST(NULL != getcwd(restored, sizeof(restored))));
    TEST_MS_EQ(saved, restored);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

