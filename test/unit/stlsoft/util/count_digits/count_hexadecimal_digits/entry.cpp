/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/count_digits/count_hexadecimal_digits/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::count_hexadecimal_digits()`.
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

#include <stlsoft/util/count_digits/count_hexadecimal_digits.h>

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

    static void TEST_count_hexadecimal_digits_WITH_uint8();
    static void TEST_count_hexadecimal_digits_WITH_uint16();
    static void TEST_count_hexadecimal_digits_WITH_uint32();
    static void TEST_count_hexadecimal_digits_WITH_uint64();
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
        XTESTS_RUN_CASE(TEST_count_hexadecimal_digits_WITH_uint8);
        XTESTS_RUN_CASE(TEST_count_hexadecimal_digits_WITH_uint16);
        XTESTS_RUN_CASE(TEST_count_hexadecimal_digits_WITH_uint32);
        XTESTS_RUN_CASE(TEST_count_hexadecimal_digits_WITH_uint64);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_count_hexadecimal_digits_WITH_uint8()
{
    typedef stlsoft::ss_uint8_t                             uint_t;

    TEST_INT_EQ(1, stlsoft::count_hexadecimal_digits(uint_t(0)));

    for (unsigned i = 0; i != 256; ++i)
    {
        int const n = (i < 16) ? 1 : 2;

        TEST_INT_EQ(n, stlsoft::count_hexadecimal_digits(static_cast<uint_t>(i)));
    }
}

static void TEST_count_hexadecimal_digits_WITH_uint16()
{
    typedef stlsoft::ss_uint16_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_hexadecimal_digits(uint_t(0)));
    TEST_INT_EQ(1, stlsoft::count_hexadecimal_digits(uint_t(0xf)));
    TEST_INT_EQ(2, stlsoft::count_hexadecimal_digits(uint_t(0x10)));
    TEST_INT_EQ(4, stlsoft::count_hexadecimal_digits(uint_t(0xffff)));

    for (unsigned i = 0; i != 65536; ++i)
    {
        int const n =
            (i < 0x10) ? 1 :
            (i < 0x100) ? 2 :
            (i < 0x1000) ? 3 :
            4;

        TEST_INT_EQ(n, stlsoft::count_hexadecimal_digits(static_cast<uint_t>(i)));
    }
}

static void TEST_count_hexadecimal_digits_WITH_uint32()
{
    typedef stlsoft::ss_uint32_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_hexadecimal_digits(uint_t(0)));
    TEST_INT_EQ(5, stlsoft::count_hexadecimal_digits(uint_t(0x10000)));
    TEST_INT_EQ(8, stlsoft::count_hexadecimal_digits(uint_t(0x10000000)));
    TEST_INT_EQ(8, stlsoft::count_hexadecimal_digits(uint_t(0xffffffff)));
}

static void TEST_count_hexadecimal_digits_WITH_uint64()
{
    typedef stlsoft::ss_uint64_t                            uint_t;

    TEST_INT_EQ(1, stlsoft::count_hexadecimal_digits(uint_t(0)));
    TEST_INT_EQ(12, stlsoft::count_hexadecimal_digits(uint_t(0xffffffffffffULL)));
    TEST_INT_EQ(13, stlsoft::count_hexadecimal_digits(uint_t(0x1000000000000ULL)));
    TEST_INT_EQ(16, stlsoft::count_hexadecimal_digits(uint_t(0xffffffffffffffffULL)));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

