/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/system/environment_sequence/entry.cpp
 *
 * Purpose: Component-tests for `system/environment_sequence`.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/system/environment_sequence.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ENUMERATION();
    static void TEST_find_CASE_INSENSITIVITY_BY_DEFAULT();
    static void TEST_find_CASE_INSENSITIVITY_BY_DEFAULT_W();
    static void TEST_find_CASE_SENSITIVITY_WITHOUT_ignoreCase();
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
        XTESTS_RUN_CASE(TEST_ENUMERATION);
        XTESTS_RUN_CASE(TEST_find_CASE_INSENSITIVITY_BY_DEFAULT);
        XTESTS_RUN_CASE(TEST_find_CASE_INSENSITIVITY_BY_DEFAULT_W);
        XTESTS_RUN_CASE(TEST_find_CASE_SENSITIVITY_WITHOUT_ignoreCase);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_ENUMERATION()
{
    winstl::environment_sequence seq;
    unsigned count = 0;
    for (winstl::environment_sequence::const_iterator i = seq.begin(); i != seq.end(); ++i)
    {
        ++count;
        if (count > 0) break;
    }
    TEST_INT_NE(0u, count);
}

static void TEST_find_CASE_INSENSITIVITY_BY_DEFAULT()
{
    typedef winstl::environment_sequence_a                  seq_t;

    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_ES", "Value-1");

    seq_t const seq;

    {
        seq_t::const_iterator const i = seq.find("stlsoft_test_winstl_es");

        REQUIRE(TEST_BOOLEAN_TRUE(seq.end() != i));
        TEST_MS_EQ("STLSOFT_TEST_WINSTL_ES", (*i).name);
        TEST_MS_EQ("Value-1", (*i).value);
    }

    TEST_BOOLEAN_TRUE(seq.end() != seq.find("STLSOFT_TEST_WINSTL_ES"));
    TEST_BOOLEAN_TRUE(seq.end() != seq.find("StlSoft_Test_WinStl_Es"));

    /* `ignoreCase` applies to the value as well as to the name */
    TEST_BOOLEAN_TRUE(seq.end() != seq.find("stlsoft_test_winstl_es", "Value-1"));
    TEST_BOOLEAN_TRUE(seq.end() != seq.find("stlsoft_test_winstl_es", "VALUE-1"));
    TEST_BOOLEAN_TRUE(seq.end() == seq.find("stlsoft_test_winstl_es", "Value-2"));
}

static void TEST_find_CASE_INSENSITIVITY_BY_DEFAULT_W()
{
    typedef winstl::environment_sequence_w                  seq_t;

    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_ES", "Value-1");

    seq_t const seq;

    {
        seq_t::const_iterator const i = seq.find(L"stlsoft_test_winstl_es");

        REQUIRE(TEST_BOOLEAN_TRUE(seq.end() != i));
        TEST_WS_EQ(L"STLSOFT_TEST_WINSTL_ES", (*i).name);
        TEST_WS_EQ(L"Value-1", (*i).value);
    }

    TEST_BOOLEAN_TRUE(seq.end() != seq.find(L"STLSOFT_TEST_WINSTL_ES"));
    TEST_BOOLEAN_TRUE(seq.end() != seq.find(L"StlSoft_Test_WinStl_Es"));

    TEST_BOOLEAN_TRUE(seq.end() != seq.find(L"stlsoft_test_winstl_es", L"Value-1"));
    TEST_BOOLEAN_TRUE(seq.end() != seq.find(L"stlsoft_test_winstl_es", L"VALUE-1"));
    TEST_BOOLEAN_TRUE(seq.end() == seq.find(L"stlsoft_test_winstl_es", L"Value-2"));
}

/* Absent the `ignoreCase` flag, the sequence matches only the exact name.
 */
static void TEST_find_CASE_SENSITIVITY_WITHOUT_ignoreCase()
{
    typedef winstl::environment_sequence_a                  seq_t;

    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_ES", "Value-1");

    seq_t const seq(0);

    TEST_BOOLEAN_TRUE(seq.end() != seq.find("STLSOFT_TEST_WINSTL_ES"));
    TEST_BOOLEAN_TRUE(seq.end() == seq.find("stlsoft_test_winstl_es"));

    TEST_BOOLEAN_TRUE(seq.end() != seq.find("STLSOFT_TEST_WINSTL_ES", "Value-1"));
    TEST_BOOLEAN_TRUE(seq.end() == seq.find("STLSOFT_TEST_WINSTL_ES", "VALUE-1"));
    TEST_BOOLEAN_TRUE(seq.end() == seq.find("stlsoft_test_winstl_es", "Value-1"));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

