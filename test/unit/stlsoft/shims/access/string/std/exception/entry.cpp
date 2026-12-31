/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/shims/access/string/std/exception/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/shims/access/string/std/exception.hpp`.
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

#include <stlsoft/shims/access/string/std/exception.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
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

    static void TEST_c_str_len();
    static void TEST_c_str_data();
    static void TEST_c_str_ptr();
    static void TEST_c_str_ptr_null();
    static void TEST_ALL_WITH_VARYING_LENGTHS();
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
        XTESTS_RUN_CASE(TEST_c_str_len);
        XTESTS_RUN_CASE(TEST_c_str_data);
        XTESTS_RUN_CASE(TEST_c_str_ptr);
        XTESTS_RUN_CASE(TEST_c_str_ptr_null);
        XTESTS_RUN_CASE(TEST_ALL_WITH_VARYING_LENGTHS);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    char const      X_MSG[]         =   "Something has happened";
    char const      X_ALPHABET_M[]  =   "abcdefghijklmnopqrstuvwxyz";
    wchar_t const   X_ALPHABET_W[]  =   L"abcdefghijklmnopqrstuvwxyz";

static void TEST_c_str_len()
{
    std::runtime_error x(X_MSG);

    TEST_INT_EQ(::strlen(X_MSG), stlsoft::c_str_len(x));
    TEST_INT_EQ(::strlen(X_MSG), stlsoft::c_str_len_a(x));
    TEST_INT_EQ(::strlen(X_MSG), stlsoft::c_str_len_w(x));
}

static void TEST_c_str_data()
{
    std::runtime_error x(X_MSG);

    TEST_MS_EQ(X_MSG, stlsoft::c_str_data_a(x));
    TEST_WS_EQ(L"Something has happened", static_cast<wchar_t const*>(stlsoft::c_str_data_w(x)));
}

static void TEST_c_str_ptr()
{
    std::runtime_error x(X_MSG);

    TEST_MS_EQ(X_MSG, stlsoft::c_str_ptr_a(x));
    TEST_WS_EQ(L"Something has happened", static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(x)));
}

static void TEST_c_str_ptr_null()
{
    std::runtime_error x(X_MSG);

    TEST_MS_EQ(X_MSG, stlsoft::c_str_ptr_null_a(x));
    TEST_WS_EQ(L"Something has happened", static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(x)));
}

static void TEST_ALL_WITH_VARYING_LENGTHS()
{
    STLSOFT_STATIC_ASSERT(STLSOFT_NUM_ELEMENTS(X_ALPHABET_M) == STLSOFT_NUM_ELEMENTS(X_ALPHABET_W));

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(X_ALPHABET_M); ++i)
    {
        std::runtime_error  x(std::string(X_ALPHABET_M, i));
        std::string const   expected_m(X_ALPHABET_M, i);
        std::wstring const  expected_w(X_ALPHABET_W, i);

        TEST_INT_EQ(i, stlsoft::c_str_len(x));
        TEST_INT_EQ(i, stlsoft::c_str_len_a(x));
        TEST_INT_EQ(i, stlsoft::c_str_len_w(x));

        TEST_MS_EQ(expected_m.c_str(), stlsoft::c_str_ptr_a(x));
        TEST_WS_EQ(expected_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(x)));

        TEST_MS_EQ(expected_m.c_str(), stlsoft::c_str_data_a(x));
        TEST_WS_EQ(expected_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_data_w(x)));

        TEST_MS_EQ(expected_m.c_str(), stlsoft::c_str_ptr_null_a(x));
        TEST_WS_EQ(expected_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(x)));
    }}
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

