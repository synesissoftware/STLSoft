/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/platformstl/system/system_traits/entry.cpp
 *
 * Purpose: Unit-tests for `platformstl::system_traits`.
 *
 * Created: 29th January 2013
 * Updated: 31st December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <platformstl/system/system_traits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable.hpp>
#include <platformstl/system/environment_variable_scope.hpp>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_get_home_directory_INSUFFICIENT_SPACE_ARRAY();
    static void TEST_get_home_directory_INSUFFICIENT_SPACE_auto_buffer();
    static void TEST_get_environment_variable_CASE_SENSITIVITY();
    static void TEST_get_home_directory();
#ifdef PLATFORMSTL_OS_IS_WINDOWS

    static void TEST_get_home_directory_CASE_INSENSITIVITY();
#endif /* PLATFORMSTL_OS_IS_WINDOWS */
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.component.platformstl.system.system_traits", verbosity))
    {
        XTESTS_RUN_CASE(TEST_get_home_directory_INSUFFICIENT_SPACE_ARRAY);
        XTESTS_RUN_CASE(TEST_get_home_directory_INSUFFICIENT_SPACE_auto_buffer);
        XTESTS_RUN_CASE(TEST_get_environment_variable_CASE_SENSITIVITY);
        XTESTS_RUN_CASE(TEST_get_home_directory);
#ifdef PLATFORMSTL_OS_IS_WINDOWS

        XTESTS_RUN_CASE(TEST_get_home_directory_CASE_INSENSITIVITY);
#endif /* PLATFORMSTL_OS_IS_WINDOWS */

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_get_home_directory_INSUFFICIENT_SPACE_ARRAY()
{
    size_t const required = platformstl::system_traits<char>::get_home_directory(NULL, 0);

    stlsoft::auto_buffer<char>  buff(required);

    if (0 != required)
    {
        { for (size_t i = 1; i != required; ++i)
        {
            size_t const cch = platformstl::system_traits<char>::get_home_directory(&buff[0], i);

            // TODO: consider (strongly) making the UNIXSTL and WinSTL implementations consistent, and also consider
            // whether it's any use at all to get a partial result.
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

            TEST_INT_EQ(i - 1, cch);
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

            TEST_INT_EQ(required, cch);
#endif
        }}
    }

    size_t const actual = platformstl::system_traits<char>::get_home_directory(&buff[0], required);

    TEST_INT_EQ(required - 1, actual);
}

static void TEST_get_home_directory_INSUFFICIENT_SPACE_auto_buffer()
{
    size_t const required = platformstl::system_traits<char>::get_home_directory(NULL, 0);

    if (0 != required)
    {
        { for (size_t i = 1; i != required; ++i)
        {
            stlsoft::auto_buffer<char>  buff(i);

            size_t const cch = platformstl::system_traits<char>::get_home_directory(&buff[0], buff.size());

            // TODO: consider (strongly) making the UNIXSTL and WinSTL implementations consistent, and also consider
            // whether it's any use at all to get a partial result.
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

            TEST_INT_EQ(i - 1, cch);
#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

            TEST_INT_EQ(required, cch);
#endif
        }}
    }

    stlsoft::auto_buffer<char>  buff(required);
    size_t const                actual = platformstl::system_traits<char>::get_home_directory(&buff[0], buff.size());

    TEST_INT_EQ(required - 1, actual);
}

/* UNIX names are case-sensitive; Windows names are not.
 */
static void TEST_get_environment_variable_CASE_SENSITIVITY()
{
    platformstl::environment_variable_scope const scope_lower("stlsoft_test_platformstl_st", NULL);
    platformstl::environment_variable_scope const scope_upper("STLSOFT_TEST_PLATFORMSTL_ST", "Value-1");

    char            buff[64] = { '\0' };
    size_t const    cch = platformstl::system_traits<char>::get_environment_variable("stlsoft_test_platformstl_st", buff, STLSOFT_NUM_ELEMENTS(buff));

#ifdef _WIN32

    TEST_INT_EQ(7u, cch);
    TEST_MS_EQ("Value-1", buff);
#else

    TEST_INT_EQ(0u, cch);
#endif
}

static void TEST_get_home_directory()
{
#if 0
#elif defined(PLATFORMSTL_OS_IS_UNIX)

    /* Probe the library. Under UNIXem, HOME is often absent and the library
     * synthesises HOMEDRIVE+HOMEPATH. Sizing the buffer from getenv("HOME")
     * then yields a one-character buffer, a truncated copy that returns 0
     * without writing a NUL, and a string compare against uninitialised
     * storage.
     */
    size_t const                        required = platformstl::system_traits<char>::get_home_directory(NULL, 0);

    XTESTS_REQUIRE(TEST_INT_GT(0, required));

    stlsoft::auto_buffer<char>          buff(required);
    size_t const                        cch = platformstl::system_traits<char>::get_home_directory(&buff[0], buff.size());

    TEST_INT_EQ(required - 1, cch);

# ifdef _WIN32
    {
        platformstl::environment_variable_a HOME("HOME");

        if (HOME.empty())
        {
            platformstl::environment_variable_a HOMEDRIVE("HOMEDRIVE");
            platformstl::environment_variable_a HOMEPATH("HOMEPATH");

            TEST_MS_EQ(std::string(HOMEDRIVE) + std::string(HOMEPATH), buff.data());
        }
        else
        {
            TEST_MS_EQ(std::string(HOME), buff.data());
        }
    }
# else

    {
        platformstl::environment_variable_a HOME("HOME");

        TEST_INT_EQ(HOME.size(), cch);
        TEST_MS_EQ(std::string(HOME), buff.data());
    }
# endif /* _WIN32 */

#elif defined(PLATFORMSTL_OS_IS_WINDOWS)

    platformstl::environment_variable_a HOMEDRIVE("HOMEDRIVE");
    platformstl::environment_variable_a HOMEPATH("HOMEPATH");

    stlsoft::auto_buffer<char>          buff(1 + HOMEDRIVE.size() + HOMEPATH.size());
    size_t const                        cch = platformstl::system_traits<char>::get_home_directory(&buff[0], buff.size());

    TEST_INT_EQ(HOMEDRIVE.size() + HOMEPATH.size(), cch);
    TEST_MS_EQ(std::string(HOMEDRIVE) + std::string(HOMEPATH), buff.data());
#endif
}
#ifdef PLATFORMSTL_OS_IS_WINDOWS

/* The names the library uses are absent, so only a lookup that ignores case
 * can find "UserProfile".
 */
static void TEST_get_home_directory_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope_HOMEDRIVE("HOMEDRIVE", NULL);
    platformstl::environment_variable_scope const scope_HOMEPATH("HOMEPATH", NULL);
    platformstl::environment_variable_scope const scope_USERPROFILE("USERPROFILE", NULL);
    platformstl::environment_variable_scope const scope_UserProfile("UserProfile", "X:\\Users\\me");

    char            buff[64] = { '\0' };
    size_t const    cch = platformstl::system_traits<char>::get_home_directory(buff, STLSOFT_NUM_ELEMENTS(buff));

    TEST_INT_EQ(11u, cch);
    TEST_MS_EQ("X:\\Users\\me", buff);
}
#endif /* PLATFORMSTL_OS_IS_WINDOWS */
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

