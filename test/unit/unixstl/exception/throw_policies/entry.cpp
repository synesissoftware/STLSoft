/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/unixstl/exception/throw_policies/entry.cpp
 *
 * Purpose: Unit-tests for UnixSTL `unixstl/exception/throw_policies.hpp`.
 *
 * Created: 9th August 2026
 * Updated: 3rd December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <unixstl/exception/throw_policies.hpp>
#include <xtests/xtests.h>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_unix_exception_policy_throws(void);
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
        XTESTS_RUN_CASE(test_unix_exception_policy_throws);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_unix_exception_policy_throws()
{
#ifdef STLSOFT_CF_EXCEPTION_SUPPORT
    /* Do not place statements after the throwing call inside the try:
     * STLSOFT_THROW_X is noreturn on MSVC, so a following TEST_FAIL is
     * C4702 (unreachable) under /WX.
     */
    {
        bool threw = false;

        try
        {
            unixstl::unix_exception_policy()(ENOENT);
        }
        catch (unixstl::unixstl_exception const& x)
        {
            threw = true;

            TEST_INT_EQ(ENOENT, x.status_code());
        }

        TEST_BOOLEAN_TRUE(threw);
    }

    {
        bool threw = false;

        try
        {
            unixstl::unix_exception_policy()("reason", EACCES);
        }
        catch (unixstl::unixstl_exception const& x)
        {
            threw = true;

            TEST_INT_EQ(EACCES, x.status_code());
        }

        TEST_BOOLEAN_TRUE(threw);
    }
#endif
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
