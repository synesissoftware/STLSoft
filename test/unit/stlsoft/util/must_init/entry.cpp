/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/must_init/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::must_init`.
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

#include <stlsoft/util/must_init.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <limits.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_int_ARITHMETIC_BINARY();
    static void TEST_int_ARITHMETIC_UNARY();
    static void TEST_int_BITWISE_BINARY();
    static void TEST_int_BITWISE_UNARY();
    static void TEST_int_CONSTRUCTION();
    static void TEST_short_CONSTRUCTION();
    static void TEST_SPECIALISATIONS();
    static void TEST_unsigned_short_CONSTRUCTION();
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
        XTESTS_RUN_CASE(TEST_int_ARITHMETIC_BINARY);
        XTESTS_RUN_CASE(TEST_int_ARITHMETIC_UNARY);
        XTESTS_RUN_CASE(TEST_int_BITWISE_BINARY);
        XTESTS_RUN_CASE(TEST_int_BITWISE_UNARY);
        XTESTS_RUN_CASE(TEST_int_CONSTRUCTION);
        XTESTS_RUN_CASE(TEST_short_CONSTRUCTION);
        XTESTS_RUN_CASE(TEST_SPECIALISATIONS);
        XTESTS_RUN_CASE(TEST_unsigned_short_CONSTRUCTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_int_ARITHMETIC_BINARY()
{
    stlsoft::int_init_t v(0);

    TEST_INT_EQ(0, v.get());
    TEST_BOOLEAN_TRUE(0 == v);
    TEST_BOOLEAN_TRUE(v == 0);

    v = v + 1;

    TEST_INT_EQ(1, v.get());
    TEST_BOOLEAN_TRUE(1 == v);
    TEST_BOOLEAN_TRUE(v == 1);

    v = v - 1;

    TEST_INT_EQ(0, v.get());
    TEST_BOOLEAN_TRUE(0 == v);
    TEST_BOOLEAN_TRUE(v == 0);

    v = v + 1;
    v = 1 + v;

    TEST_INT_EQ(2, v.get());
    TEST_BOOLEAN_TRUE(2 == v);
    TEST_BOOLEAN_TRUE(v == 2);

    v = v + v;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v = v * 1;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v = v / 1;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v = v % 8;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);
}

static void TEST_int_ARITHMETIC_UNARY()
{
    stlsoft::int_init_t v(0);

    TEST_INT_EQ(0, v.get());
    TEST_BOOLEAN_TRUE(0 == v);
    TEST_BOOLEAN_TRUE(v == 0);

    v += 1;

    TEST_INT_EQ(1, v.get());
    TEST_BOOLEAN_TRUE(1 == v);
    TEST_BOOLEAN_TRUE(v == 1);

    v -= 1;

    TEST_INT_EQ(0, v.get());
    TEST_BOOLEAN_TRUE(0 == v);
    TEST_BOOLEAN_TRUE(v == 0);

    v += 1;
    v += 1;

    TEST_INT_EQ(2, v.get());
    TEST_BOOLEAN_TRUE(2 == v);
    TEST_BOOLEAN_TRUE(v == 2);

    v += v;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v *= 1;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v /= 1;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);

    v %= 8;

    TEST_INT_EQ(4, v.get());
    TEST_BOOLEAN_TRUE(4 == v);
    TEST_BOOLEAN_TRUE(v == 4);
}

static void TEST_int_BITWISE_BINARY()
{
    stlsoft::int_init_t v(0x0000);

    TEST_INT_EQ(0x0000, v.get());
    TEST_BOOLEAN_TRUE(0x0000 == v);
    TEST_BOOLEAN_TRUE(v == 0x0000);

    v = v | 0x0011;

    TEST_INT_EQ(0x0011, v.get());
    TEST_BOOLEAN_TRUE(0x0011 == v);
    TEST_BOOLEAN_TRUE(v == 0x0011);

    v = v & 0x000f;

    TEST_INT_EQ(0x0001, v.get());
    TEST_BOOLEAN_TRUE(0x0001 == v);
    TEST_BOOLEAN_TRUE(v == 0x0001);

    v = v << 8;

    TEST_INT_EQ(0x0100, v.get());
    TEST_BOOLEAN_TRUE(0x0100 == v);
    TEST_BOOLEAN_TRUE(v == 0x0100);

    v = v >> 4;

    TEST_INT_EQ(0x0010, v.get());
    TEST_BOOLEAN_TRUE(0x0010 == v);
    TEST_BOOLEAN_TRUE(v == 0x0010);

    v = v ^ 0xffff;
    v = v & 0xffff;

    TEST_INT_EQ(0xffef, v.get());
    TEST_BOOLEAN_TRUE(0xffef == v);
    TEST_BOOLEAN_TRUE(v == 0xffef);
}

static void TEST_int_BITWISE_UNARY()
{
    stlsoft::int_init_t v(0x0000);

    TEST_INT_EQ(0x0000, v.get());
    TEST_BOOLEAN_TRUE(0x0000 == v);
    TEST_BOOLEAN_TRUE(v == 0x0000);

    v |= 0x0011;

    TEST_INT_EQ(0x0011, v.get());
    TEST_BOOLEAN_TRUE(0x0011 == v);
    TEST_BOOLEAN_TRUE(v == 0x0011);

    v &= 0x000f;

    TEST_INT_EQ(0x0001, v.get());
    TEST_BOOLEAN_TRUE(0x0001 == v);
    TEST_BOOLEAN_TRUE(v == 0x0001);

    v <<= 8;

    TEST_INT_EQ(0x0100, v.get());
    TEST_BOOLEAN_TRUE(0x0100 == v);
    TEST_BOOLEAN_TRUE(v == 0x0100);

    v >>= 4;

    TEST_INT_EQ(0x0010, v.get());
    TEST_BOOLEAN_TRUE(0x0010 == v);
    TEST_BOOLEAN_TRUE(v == 0x0010);

    v ^= 0xffff;
    v &= 0xffff;

    TEST_INT_EQ(0xffef, v.get());
    TEST_BOOLEAN_TRUE(0xffef == v);
    TEST_BOOLEAN_TRUE(v == 0xffef);
}

static void TEST_int_CONSTRUCTION()
{
    int const values[] =
    {
        INT_MIN,
        -43434534,
        -20000,
        -3000,
        -400,
        -50,
        -6,
        -1,
        0,
        3,
        10,
        99,
        271,
        7871,
        3434534,
        INT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        stlsoft::int_init_t v(values[i]);

        TEST_INT_EQ(values[i], v.get());
    }
}

static void TEST_short_CONSTRUCTION()
{
    short const values[] =
    {
        SHRT_MIN,
        -20000,
        -3000,
        -400,
        -50,
        -6,
        -1,
        0,
        3,
        10,
        99,
        271,
        7871,
        SHRT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        stlsoft::short_init_t v(values[i]);

        TEST_INT_EQ(values[i], v.get());
    }
}

static void TEST_SPECIALISATIONS()
{
    {
        stlsoft::bool_init_t v(false);

        TEST_BOOLEAN_FALSE(v.get());
    }

    {
        stlsoft::char_init_t v('\0');

        TEST_BOOLEAN_TRUE('\0' == v.get());
    }

    {
        stlsoft::wchar_t_init_t v(0);

        TEST_BOOLEAN_TRUE(wchar_t(0) == v.get());
    }

    {
        stlsoft::signed_char_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::unsigned_char_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::short_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::unsigned_short_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::int_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::unsigned_int_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::long_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::unsigned_long_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    {
        stlsoft::sint64_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }

    {
        stlsoft::uint64_init_t v(0);

        TEST_INT_EQ(0, v.get());
    }
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */

    {
        stlsoft::float_init_t v(0.0f);

        TEST_BOOLEAN_TRUE(0.0f == v.get());
    }

    {
        stlsoft::double_init_t v(0.0);

        TEST_BOOLEAN_TRUE(0.0 == v.get());
    }

    {
        stlsoft::long_double_init_t v(0.0);

        TEST_BOOLEAN_TRUE(0.0 == v.get());
    }
}

static void TEST_unsigned_short_CONSTRUCTION()
{
    unsigned short const values[] =
    {
        0,
        3,
        10,
        99,
        271,
        7871,
        20000,
        USHRT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        stlsoft::unsigned_short_init_t v(values[i]);

        TEST_INT_EQ(values[i], v.get());
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


