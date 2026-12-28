/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/platformstl/system/str_set/entry.cpp
 *
 * Purpose: Unit-tests for `platformstl::system_traits::str_set`.
 *
 * Created: 28th December 2026
 * Updated: 28th December 2026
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
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_system_traits_str_set_CHAR_N_0_NULL();
    static void TEST_system_traits_str_set_CHAR_N_1();
    static void TEST_system_traits_str_set_CHAR_N_10();
    static void TEST_system_traits_str_set_N_0_NO_WRITE();
    static void TEST_system_traits_str_set_WCHAR_N_1();
    static void TEST_system_traits_str_set_WCHAR_N_10();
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
        XTESTS_RUN_CASE(TEST_system_traits_str_set_CHAR_N_0_NULL);
        XTESTS_RUN_CASE(TEST_system_traits_str_set_CHAR_N_1);
        XTESTS_RUN_CASE(TEST_system_traits_str_set_CHAR_N_10);
        XTESTS_RUN_CASE(TEST_system_traits_str_set_N_0_NO_WRITE);
        XTESTS_RUN_CASE(TEST_system_traits_str_set_WCHAR_N_1);
        XTESTS_RUN_CASE(TEST_system_traits_str_set_WCHAR_N_10);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_system_traits_str_set_CHAR_N_0_NULL()
{
    TEST_PTR_NULL(platformstl::system_traits<char>::str_set(NULL, 0, '#'));
}

static void TEST_system_traits_str_set_CHAR_N_1()
{
    char buff[1];

    TEST_PTR_EQ(
        &buff[1]
    ,   platformstl::system_traits<char>::str_set(&buff[0], STLSOFT_NUM_ELEMENTS(buff), '#')
    );
    TEST_CHAR_EQ('#', buff[0]);
}

static void TEST_system_traits_str_set_CHAR_N_10()
{
    char buff[11];

    TEST_PTR_EQ(
        &buff[10]
    ,   platformstl::system_traits<char>::str_set(&buff[0], STLSOFT_NUM_ELEMENTS(buff) - 1, '#')
    );

    buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = '\0';

    TEST_MS_EQ("##########", buff);
}

static void TEST_system_traits_str_set_N_0_NO_WRITE()
{
    char    a[2] = { 'X', 'Y' };
    wchar_t w[2] = { L'X', L'Y' };

    TEST_PTR_EQ(&a[0], platformstl::system_traits<char>::str_set(&a[0], 0, '#'));
    TEST_CHAR_EQ('X', a[0]);
    TEST_CHAR_EQ('Y', a[1]);

    TEST_PTR_EQ(&w[0], platformstl::system_traits<wchar_t>::str_set(&w[0], 0, L'#'));
    TEST_CHAR_EQ(L'X', w[0]);
    TEST_CHAR_EQ(L'Y', w[1]);
}

static void TEST_system_traits_str_set_WCHAR_N_1()
{
    wchar_t buff[1];

    TEST_PTR_EQ(
        &buff[1]
    ,   platformstl::system_traits<wchar_t>::str_set(&buff[0], STLSOFT_NUM_ELEMENTS(buff), L'#')
    );
    TEST_CHAR_EQ(L'#', buff[0]);
}

static void TEST_system_traits_str_set_WCHAR_N_10()
{
    wchar_t buff[11];

    TEST_PTR_EQ(
        &buff[10]
    ,   platformstl::system_traits<wchar_t>::str_set(&buff[0], STLSOFT_NUM_ELEMENTS(buff) - 1, L'#')
    );

    buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = L'\0';

    TEST_WS_EQ(L"##########", buff);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

