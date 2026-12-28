/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/count_digits/count_decimal_digits/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::count_decimal_digits()`.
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

#include <stlsoft/util/count_digits/count_decimal_digits.h>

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

    static void TEST_count_decimal_digits_WITH_uint8();
    static void TEST_count_decimal_digits_WITH_uint16();
    static void TEST_count_decimal_digits_WITH_uint32();
    static void TEST_count_decimal_digits_WITH_uint64();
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
        XTESTS_RUN_CASE(TEST_count_decimal_digits_WITH_uint8);
        XTESTS_RUN_CASE(TEST_count_decimal_digits_WITH_uint16);
        XTESTS_RUN_CASE(TEST_count_decimal_digits_WITH_uint32);
        XTESTS_RUN_CASE(TEST_count_decimal_digits_WITH_uint64);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_count_decimal_digits_WITH_uint8()
{
    typedef stlsoft::ss_uint8_t                             uint_t;

    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(0)));

    for (unsigned i = 0; i != 256; ++i)
    {
        int const n = (i < 10) ? 1 : (i < 100) ? 2 : 3;

        TEST_INT_EQ(n, stlsoft::count_decimal_digits(static_cast<uint_t>(i)));
    }
}

static void TEST_count_decimal_digits_WITH_uint16()
{
    typedef stlsoft::ss_uint16_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(0)));
    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(1)));
    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(9)));
    TEST_INT_EQ(2, stlsoft::count_decimal_digits(uint_t(10)));
    TEST_INT_EQ(2, stlsoft::count_decimal_digits(uint_t(99)));
    TEST_INT_EQ(3, stlsoft::count_decimal_digits(uint_t(100)));
    TEST_INT_EQ(3, stlsoft::count_decimal_digits(uint_t(999)));
    TEST_INT_EQ(4, stlsoft::count_decimal_digits(uint_t(1000)));
    TEST_INT_EQ(4, stlsoft::count_decimal_digits(uint_t(9999)));
    TEST_INT_EQ(5, stlsoft::count_decimal_digits(uint_t(10000)));
    TEST_INT_EQ(5, stlsoft::count_decimal_digits(uint_t(65535)));

    for (unsigned i = 0; i != 65536; ++i)
    {
        int const n =
            (i < 10) ? 1 :
            (i < 100) ? 2 :
            (i < 1000) ? 3 :
            (i < 10000) ? 4 :
            5;

        TEST_INT_EQ(n, stlsoft::count_decimal_digits(static_cast<uint_t>(i)));
    }
}

static void TEST_count_decimal_digits_WITH_uint32()
{
    typedef stlsoft::ss_uint32_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(0)));
    TEST_INT_EQ(6, stlsoft::count_decimal_digits(uint_t(100000)));
    TEST_INT_EQ(6, stlsoft::count_decimal_digits(uint_t(999999)));
    TEST_INT_EQ(10, stlsoft::count_decimal_digits(uint_t(0xffffffff)));

    for (uint_t i = 1; i < 0x80000000; i *= 2)
    {
        int const n =
            (i < 10) ? 1 :
            (i < 100) ? 2 :
            (i < 1000) ? 3 :
            (i < 10000) ? 4 :
            (i < 100000) ? 5 :
            (i < 1000000) ? 6 :
            (i < 10000000) ? 7 :
            (i < 100000000) ? 8 :
            (i < 1000000000) ? 9 :
            10;

        TEST_INT_EQ(n, stlsoft::count_decimal_digits(i));
    }
}

static void TEST_count_decimal_digits_WITH_uint64()
{
    typedef stlsoft::ss_uint64_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(0)));
    TEST_INT_EQ(1, stlsoft::count_decimal_digits(uint_t(9)));
    TEST_INT_EQ(2, stlsoft::count_decimal_digits(uint_t(10)));
    TEST_INT_EQ(10, stlsoft::count_decimal_digits(uint_t(9999999999ULL)));
    TEST_INT_EQ(11, stlsoft::count_decimal_digits(uint_t(10000000000ULL)));
    TEST_INT_EQ(20, stlsoft::count_decimal_digits(uint_t(0xffffffffffffffffULL)));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


