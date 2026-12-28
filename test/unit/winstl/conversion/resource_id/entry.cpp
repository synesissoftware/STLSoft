/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/conversion/resource_id/entry.cpp
 *
 * Purpose: Unit-tests for `winstl/conversion/resource_id.hpp`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/conversion/resource_id.hpp>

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

    static void TEST_resource_id_a_CONSTRUCT_FROM_INT();
    static void TEST_resource_id_a_CONSTRUCT_FROM_MAKEINTRESOURCE();
    static void TEST_resource_id_a_CONSTRUCT_FROM_NAME();
    static void TEST_resource_id_a_COPY_FROM_INT();
    static void TEST_resource_id_a_COPY_FROM_NAME();
    static void TEST_resource_id_CONSTRUCT_FROM_MAKEINTRESOURCE();
    static void TEST_resource_id_w_CONSTRUCT_FROM_INT();
    static void TEST_resource_id_w_CONSTRUCT_FROM_MAKEINTRESOURCE();
    static void TEST_resource_id_w_CONSTRUCT_FROM_NAME();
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
        XTESTS_RUN_CASE(TEST_resource_id_a_CONSTRUCT_FROM_INT);
        XTESTS_RUN_CASE(TEST_resource_id_a_CONSTRUCT_FROM_MAKEINTRESOURCE);
        XTESTS_RUN_CASE(TEST_resource_id_a_CONSTRUCT_FROM_NAME);
        XTESTS_RUN_CASE(TEST_resource_id_a_COPY_FROM_INT);
        XTESTS_RUN_CASE(TEST_resource_id_a_COPY_FROM_NAME);
        XTESTS_RUN_CASE(TEST_resource_id_CONSTRUCT_FROM_MAKEINTRESOURCE);
        XTESTS_RUN_CASE(TEST_resource_id_w_CONSTRUCT_FROM_INT);
        XTESTS_RUN_CASE(TEST_resource_id_w_CONSTRUCT_FROM_MAKEINTRESOURCE);
        XTESTS_RUN_CASE(TEST_resource_id_w_CONSTRUCT_FROM_NAME);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_resource_id_a_CONSTRUCT_FROM_INT()
{
    winstl::resource_id_a const rid(33);

    TEST_INT_EQ(33, static_cast<int>(rid));
    TEST_PTR_EQ(MAKEINTRESOURCEA(33), static_cast<char const*>(rid));
}

static void TEST_resource_id_a_CONSTRUCT_FROM_MAKEINTRESOURCE()
{
    winstl::resource_id_a const rid(MAKEINTRESOURCEA(33));

    TEST_INT_EQ(33, static_cast<int>(rid));
    TEST_PTR_EQ(MAKEINTRESOURCEA(33), static_cast<char const*>(rid));
}

static void TEST_resource_id_a_CONSTRUCT_FROM_NAME()
{
    char const                  name[] = "MYRESOURCE";
    winstl::resource_id_a const rid(name);

    TEST_PTR_EQ(name, static_cast<char const*>(rid));
    TEST_MS_EQ("MYRESOURCE", static_cast<char const*>(rid));
}

static void TEST_resource_id_a_COPY_FROM_INT()
{
    winstl::resource_id_a const rid1(33);
    winstl::resource_id_a const rid2(rid1);

    TEST_INT_EQ(33, static_cast<int>(rid2));
    TEST_PTR_EQ(MAKEINTRESOURCEA(33), static_cast<char const*>(rid2));
}

static void TEST_resource_id_a_COPY_FROM_NAME()
{
    char const                  name[] = "MYRESOURCE";
    winstl::resource_id_a const rid1(name);
    winstl::resource_id_a const rid2(rid1);

    TEST_PTR_EQ(name, static_cast<char const*>(rid2));
    TEST_MS_EQ("MYRESOURCE", static_cast<char const*>(rid2));
}

static void TEST_resource_id_CONSTRUCT_FROM_MAKEINTRESOURCE()
{
    winstl::resource_id const rid(MAKEINTRESOURCE(1234));

    TEST_INT_EQ(1234, static_cast<int>(rid));
    TEST_PTR_EQ(MAKEINTRESOURCE(1234), static_cast<TCHAR const*>(rid));
}

static void TEST_resource_id_w_CONSTRUCT_FROM_INT()
{
    winstl::resource_id_w const rid(33);

    TEST_INT_EQ(33, static_cast<int>(rid));
    TEST_PTR_EQ(MAKEINTRESOURCEW(33), static_cast<wchar_t const*>(rid));
}

static void TEST_resource_id_w_CONSTRUCT_FROM_MAKEINTRESOURCE()
{
    winstl::resource_id_w const rid(MAKEINTRESOURCEW(33));

    TEST_INT_EQ(33, static_cast<int>(rid));
    TEST_PTR_EQ(MAKEINTRESOURCEW(33), static_cast<wchar_t const*>(rid));
}

static void TEST_resource_id_w_CONSTRUCT_FROM_NAME()
{
    wchar_t const               name[] = L"MYRESOURCE";
    winstl::resource_id_w const rid(name);

    TEST_PTR_EQ(name, static_cast<wchar_t const*>(rid));
    TEST_WS_EQ(L"MYRESOURCE", static_cast<wchar_t const*>(rid));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */
