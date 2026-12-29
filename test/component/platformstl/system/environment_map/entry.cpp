/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/platformstl/system/environment_map/entry.cpp
 *
 * Purpose: Component-tests for `platformstl::environment_map`.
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

#include <platformstl/system/environment_map.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <stdexcept>
#include <string>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ENUMERATION();
    static void TEST_LOOKUP_PATH();
    static void TEST_lookup_CASE_SENSITIVITY();
    static void TEST_SUBSCRIPT_CASE_SENSITIVITY();
#ifdef PLATFORMSTL_ENVVAR_ERASE_SUPPORTED

    static void TEST_erase_CASE_SENSITIVITY();
#endif /* PLATFORMSTL_ENVVAR_ERASE_SUPPORTED */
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
        XTESTS_RUN_CASE(TEST_LOOKUP_PATH);
        XTESTS_RUN_CASE(TEST_lookup_CASE_SENSITIVITY);
        XTESTS_RUN_CASE(TEST_SUBSCRIPT_CASE_SENSITIVITY);
#ifdef PLATFORMSTL_ENVVAR_ERASE_SUPPORTED

        XTESTS_RUN_CASE(TEST_erase_CASE_SENSITIVITY);
#endif /* PLATFORMSTL_ENVVAR_ERASE_SUPPORTED */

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
#ifdef PLATFORMSTL_ENVVAR_HAS_ENVIRON
    platformstl::environment_map em;
    TEST_BOOLEAN_TRUE(em.begin() != em.end());
#endif
}

static void TEST_LOOKUP_PATH()
{
#ifdef PLATFORMSTL_ENVVAR_HAS_ENVIRON
#if defined(_MSC_VER)
# pragma warning(push)
# pragma warning(disable : 4996)
#endif
    char const* const path = ::getenv("PATH");
#if defined(_MSC_VER)
# pragma warning(pop)
#endif
    if (NULL != path)
    {
        platformstl::environment_map em;
        bool found = false;
        for (platformstl::environment_map::const_iterator i = em.begin(); em.end() != i; ++i)
        {
#ifdef _WIN32
            /* usually spelled "Path" on Windows */
            if (0 == ::_stricmp("PATH", (*i).first.c_str()))
#else
            if ((*i).first == "PATH")
#endif
            {
                TEST_MS_EQ(path, (*i).second);
                found = true;
                break;
            }
        }
        TEST_BOOLEAN_TRUE(found);
    }
#endif
}

/* UNIX names are case-sensitive; Windows names are not.
 */
static void TEST_lookup_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_lower("stlsoft_test_platformstl_em", NULL);
    platformstl::environment_variable_scope const   scope_upper("STLSOFT_TEST_PLATFORMSTL_EM", "Value-1");

    platformstl::environment_map const              em;
    std::string                                     value;

    TEST_BOOLEAN_TRUE(em.lookup("STLSOFT_TEST_PLATFORMSTL_EM", value));
    TEST_MS_EQ("Value-1", value);

    value = "unchanged";

#ifdef _WIN32

    TEST_BOOLEAN_TRUE(em.lookup("stlsoft_test_platformstl_em", value));
    TEST_MS_EQ("Value-1", value);

    value = "unchanged";

    TEST_BOOLEAN_TRUE(em.lookup(std::string("stlsoft_test_platformstl_em"), value));
    TEST_MS_EQ("Value-1", value);
#else

    TEST_BOOLEAN_FALSE(em.lookup("stlsoft_test_platformstl_em", value));
    TEST_MS_EQ("unchanged", value);

    TEST_BOOLEAN_FALSE(em.lookup(std::string("stlsoft_test_platformstl_em"), value));
    TEST_MS_EQ("unchanged", value);
#endif
}

static void TEST_SUBSCRIPT_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_lower("stlsoft_test_platformstl_em", NULL);
    platformstl::environment_variable_scope const   scope_upper("STLSOFT_TEST_PLATFORMSTL_EM", "Value-1");

    platformstl::environment_map const              em;

    TEST_MS_EQ("Value-1", em["STLSOFT_TEST_PLATFORMSTL_EM"]);
#ifdef _WIN32

    TEST_MS_EQ("Value-1", em["stlsoft_test_platformstl_em"]);
    TEST_MS_EQ("Value-1", em[std::string("stlsoft_test_platformstl_em")]);
#else

    try
    {
        std::string const value = em["stlsoft_test_platformstl_em"];

        TEST_FAIL("should not get here");
    }
    catch (std::out_of_range&)
    {
        TEST_PASSED();
    }
#endif
}
#ifdef PLATFORMSTL_ENVVAR_ERASE_SUPPORTED

static void TEST_erase_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const   scope_lower("stlsoft_test_platformstl_em", NULL);
    platformstl::environment_variable_scope const   scope_upper("STLSOFT_TEST_PLATFORMSTL_EM", "Value-1");

    platformstl::environment_map                    em;
    std::string                                     value;

    em.erase("stlsoft_test_platformstl_em");

#ifdef _WIN32

    TEST_BOOLEAN_FALSE(em.lookup("STLSOFT_TEST_PLATFORMSTL_EM", value));
#else

    TEST_BOOLEAN_TRUE(em.lookup("STLSOFT_TEST_PLATFORMSTL_EM", value));
    TEST_MS_EQ("Value-1", value);
#endif
}
#endif /* PLATFORMSTL_ENVVAR_ERASE_SUPPORTED */
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

