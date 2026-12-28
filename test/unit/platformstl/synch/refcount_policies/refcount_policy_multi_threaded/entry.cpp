#include <platformstl/synch/refcount_policies/refcount_policy_multi_threaded.hpp>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>
#include <stdlib.h>
#include <thread>

static void TEST_INCREMENT_DECREMENT();

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;
    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);
    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_INCREMENT_DECREMENT);
        XTESTS_PRINT_RESULTS();
        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }
    return retCode;
}

static void TEST_INCREMENT_DECREMENT()
{
    platformstl::refcount_policy_multi_threaded policy;
    platformstl::atomic_int_t rc = 0;
    policy.addref(rc);
    policy.addref(rc);
    TEST_INT_EQ(2, rc);
    policy.release(rc);
    TEST_INT_EQ(1, rc);
    policy.release(rc);
    TEST_INT_EQ(0, rc);
}

/* ///////////////////////////// end of file //////////////////////////// */

