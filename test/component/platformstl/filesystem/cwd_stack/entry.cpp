#include <platformstl/filesystem/cwd_stack.hpp>
#include <xtests/terse-api.h>
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>

static void TEST_DEFAULT_EMPTY();
#ifdef PLATFORMSTL_OS_IS_WINDOWS
static void TEST_push_ENVIRONMENT_VARIABLE_CASE_INSENSITIVITY();
#endif /* PLATFORMSTL_OS_IS_WINDOWS */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;
    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);
    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_DEFAULT_EMPTY);
#ifdef PLATFORMSTL_OS_IS_WINDOWS
        XTESTS_RUN_CASE(TEST_push_ENVIRONMENT_VARIABLE_CASE_INSENSITIVITY);
#endif /* PLATFORMSTL_OS_IS_WINDOWS */
        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }
    return retCode;
}

static void TEST_DEFAULT_EMPTY()
{
    platformstl::cwd_stack stack;
    TEST_BOOLEAN_TRUE(stack.empty());
    TEST_INT_EQ(0, stack.size());
}

#ifdef PLATFORMSTL_OS_IS_WINDOWS
/* An unmatched "%name%" is left as is, and names no directory, so `push()`
 * succeeds only when the differently-cased name is matched.
 */
static void TEST_push_ENVIRONMENT_VARIABLE_CASE_INSENSITIVITY()
{
    char dir[1 + _MAX_PATH] = { '\0' };
    char cwd[1 + _MAX_PATH] = { '\0' };

    REQUIRE(TEST_INT_NE(0u, ::GetWindowsDirectoryA(dir, STLSOFT_NUM_ELEMENTS(dir))));

    platformstl::environment_variable_scope const   scope("STLSOFT_TEST_PLATFORMSTL_CS", dir);
    platformstl::cwd_stack_a                        stack;

    stack.push("%stlsoft_test_platformstl_cs%");

    TEST_INT_EQ(1u, stack.size());
    REQUIRE(TEST_INT_NE(0u, ::GetCurrentDirectoryA(STLSOFT_NUM_ELEMENTS(cwd), cwd)));
    TEST_MS_EQ_APPROX(dir, cwd);

    stack.pop();

    TEST_BOOLEAN_TRUE(stack.empty());
}
#endif /* PLATFORMSTL_OS_IS_WINDOWS */

/* ///////////////////////////// end of file //////////////////////////// */

