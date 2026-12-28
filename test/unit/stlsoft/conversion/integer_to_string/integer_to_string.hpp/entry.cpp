/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_string/integer_to_string.hpp/entry.cpp
 *
 * Purpose: Unit tests for the `stlsoft/conversion/integer_to_string.hpp`
 *  umbrella header.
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

#include <stlsoft/conversion/integer_to_string.hpp>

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

    static void TEST_integer_to_base32_string();
    static void TEST_integer_to_base36_string();
    static void TEST_integer_to_decimal_string();
    static void TEST_integer_to_hexadecimal_string();
    static void TEST_integer_to_octal_string();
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
        XTESTS_RUN_CASE(TEST_integer_to_base32_string);
        XTESTS_RUN_CASE(TEST_integer_to_base36_string);
        XTESTS_RUN_CASE(TEST_integer_to_decimal_string);
        XTESTS_RUN_CASE(TEST_integer_to_hexadecimal_string);
        XTESTS_RUN_CASE(TEST_integer_to_octal_string);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_integer_to_base32_string()
{
    char                buf[21];
    char const* const   s = stlsoft::integer_to_base32_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), 0);

    TEST_PTR_NOT_NULL(s);
    TEST_MS_EQ("0", s);
}

static void TEST_integer_to_base36_string()
{
    char                buf[21];
    char const* const   s = stlsoft::integer_to_base36_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), 0);

    TEST_PTR_NOT_NULL(s);
    TEST_MS_EQ("0", s);
}

static void TEST_integer_to_decimal_string()
{
    char                buf[21];
    char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), 99);

    TEST_PTR_NOT_NULL(s);
    TEST_MS_EQ("99", s);
}

static void TEST_integer_to_hexadecimal_string()
{
    char                buf[24];
    char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), 0xAB);

    TEST_PTR_NOT_NULL(s);
    TEST_MS_EQ("ab", s);
}

static void TEST_integer_to_octal_string()
{
    char                buf[24];
    char const* const   s = stlsoft::integer_to_octal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), 8);

    TEST_PTR_NOT_NULL(s);
    TEST_MS_EQ("10", s);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

