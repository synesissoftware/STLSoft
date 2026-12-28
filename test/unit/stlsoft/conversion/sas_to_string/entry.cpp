/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/sas_to_string/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft/conversion/sas_to_string.hpp`.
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

#include <stlsoft/conversion/sas_to_string.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stdlib.h>
#include <time.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_sas_to_string_m_C_STRING_AND_std_string();
    static void TEST_sas_to_string_w_C_STRING_AND_std_wstring();
    static void TEST_sas_to_string_m_struct_tm();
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
        XTESTS_RUN_CASE(TEST_sas_to_string_m_C_STRING_AND_std_string);
        XTESTS_RUN_CASE(TEST_sas_to_string_w_C_STRING_AND_std_wstring);
        XTESTS_RUN_CASE(TEST_sas_to_string_m_struct_tm);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_sas_to_string_m_C_STRING_AND_std_string()
{
    TEST_MS_EQ("", stlsoft::sas_to_string_m("").c_str());
    TEST_MS_EQ("abc", stlsoft::sas_to_string_m("abc").c_str());

    TEST_MS_EQ("", stlsoft::sas_to_string_m(std::string("")).c_str());
    TEST_MS_EQ("abc", stlsoft::sas_to_string_m(std::string("abc")).c_str());
}

static void TEST_sas_to_string_w_C_STRING_AND_std_wstring()
{
    TEST_WS_EQ(L"", stlsoft::sas_to_string_w(L"").c_str());
    TEST_WS_EQ(L"abc", stlsoft::sas_to_string_w(L"abc").c_str());

    TEST_WS_EQ(L"", stlsoft::sas_to_string_w(std::wstring(L"")).c_str());
    TEST_WS_EQ(L"abc", stlsoft::sas_to_string_w(std::wstring(L"abc")).c_str());
}

static void TEST_sas_to_string_m_struct_tm()
{
    time_t const    t   =   0 + 24 * 60 * 60 + 3819;
    struct tm const tm  =   *::gmtime(&t);
    char            expected[64];

    TEST_BOOLEAN_TRUE(0 != ::strftime(expected, STLSOFT_NUM_ELEMENTS(expected), "%a %b %d %H:%M:%S %Y", &tm));
    TEST_MS_EQ(expected, stlsoft::sas_to_string_m(tm).c_str());
    TEST_MS_EQ("1970", stlsoft::sas_to_string_m(tm, "%Y").c_str());
    TEST_MS_EQ("1970-01", stlsoft::sas_to_string_m(tm, "%Y-%m").c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

