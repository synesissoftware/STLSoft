/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_string/integer_to_zeropadded_decimal_string/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::integer_to_zeropadded_decimal_string()`.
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

#include <stlsoft/conversion/integer_to_string/integer_to_zeropadded_decimal_string.hpp>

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

    static void TEST_unsigned_int_123();
    static void TEST_unsigned_int_ZERO();
    static void TEST_unsigned_short_123();
    static void TEST_unsigned_short_ZERO();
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
        XTESTS_RUN_CASE(TEST_unsigned_int_123);
        XTESTS_RUN_CASE(TEST_unsigned_int_ZERO);
        XTESTS_RUN_CASE(TEST_unsigned_short_123);
        XTESTS_RUN_CASE(TEST_unsigned_short_ZERO);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_unsigned_int_123()
{
    unsigned int const value = 123u;

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 0, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 1, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 2, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 3, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 4, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("0123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 17, &n);

        TEST_INT_EQ(17u, n);
        TEST_MS_EQ("00000000000000123", s);
    }
}

static void TEST_unsigned_int_ZERO()
{
    unsigned int const value = 0u;

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 0, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 1, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 2, &n);

        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("00", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 17, &n);

        TEST_INT_EQ(17u, n);
        TEST_MS_EQ("00000000000000000", s);
    }
}

static void TEST_unsigned_short_123()
{
    unsigned short const value = 123u;

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 0, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 1, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 2, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 3, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 4, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("0123", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 17, &n);

        TEST_INT_EQ(17u, n);
        TEST_MS_EQ("00000000000000123", s);
    }
}

static void TEST_unsigned_short_ZERO()
{
    unsigned short const value = 0u;

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 0, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 1, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 2, &n);

        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("00", s);
    }

    {
        char                sz[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_zeropadded_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, 17, &n);

        TEST_INT_EQ(17u, n);
        TEST_MS_EQ("00000000000000000", s);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

