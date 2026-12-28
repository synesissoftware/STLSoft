/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/limits/integral_format_width_limits/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::integral_format_width_limits`.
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

#include <stlsoft/limits/integral_format_width_limits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/limits/integral_limits.hpp>
#include <stlsoft/stlsoft.h>
#include <stlsoft/traits/integral_printf_format_traits.hpp>
#include <stlsoft/util/string/snprintf.h>

/* Standard C header files */
#include <limits.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_maxDecimalWidth_FIXED();
    static void TEST_maxDecimalWidth_NATIVE();
    static void TEST_maxDecimalWidthWithoutSign_FIXED();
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
        XTESTS_RUN_CASE(TEST_maxDecimalWidth_FIXED);
        XTESTS_RUN_CASE(TEST_maxDecimalWidth_NATIVE);
        XTESTS_RUN_CASE(TEST_maxDecimalWidthWithoutSign_FIXED);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

#define EXPECT_MAX_DECIMAL_WIDTH_(type, value)                              \
                                                                            \
    do                                                                      \
    {                                                                       \
        char        buf[21];                                                \
        int const   n = stlsoft::snprintf(                                  \
                            buf                                             \
                        ,   STLSOFT_NUM_ELEMENTS(buf)                       \
                        ,   stlsoft::integral_printf_format_traits<type>::decimal_format_a() \
                        ,   (value)                                         \
                        );                                                  \
                                                                            \
        TEST_INT_EQ(n, int(stlsoft::integral_format_width_limits<type>::maxDecimalWidth)); \
    } while (0)


static void TEST_maxDecimalWidth_FIXED()
{
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_sint8_t, stlsoft::integral_limits<stlsoft::ss_sint8_t>::minimum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_uint8_t, stlsoft::integral_limits<stlsoft::ss_uint8_t>::maximum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_sint16_t, stlsoft::integral_limits<stlsoft::ss_sint16_t>::minimum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_uint16_t, stlsoft::integral_limits<stlsoft::ss_uint16_t>::maximum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_sint32_t, stlsoft::integral_limits<stlsoft::ss_sint32_t>::minimum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_uint32_t, stlsoft::integral_limits<stlsoft::ss_uint32_t>::maximum());
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_sint64_t, stlsoft::integral_limits<stlsoft::ss_sint64_t>::minimum());
    EXPECT_MAX_DECIMAL_WIDTH_(stlsoft::ss_uint64_t, stlsoft::integral_limits<stlsoft::ss_uint64_t>::maximum());
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */

    TEST_INT_EQ(4, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint8_t>::maxDecimalWidth));
    TEST_INT_EQ(3, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint8_t>::maxDecimalWidth));
    TEST_INT_EQ(6, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint16_t>::maxDecimalWidth));
    TEST_INT_EQ(5, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint16_t>::maxDecimalWidth));
    TEST_INT_EQ(11, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint32_t>::maxDecimalWidth));
    TEST_INT_EQ(10, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint32_t>::maxDecimalWidth));
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ(20, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint64_t>::maxDecimalWidth));
    TEST_INT_EQ(20, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint64_t>::maxDecimalWidth));
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_maxDecimalWidth_NATIVE()
{
#ifdef STLSOFT_CF_char_IS_UNSIGNED
    EXPECT_MAX_DECIMAL_WIDTH_(char, UCHAR_MAX);
#else /* ? STLSOFT_CF_char_IS_UNSIGNED */
    EXPECT_MAX_DECIMAL_WIDTH_(char, SCHAR_MIN);
#endif /* STLSOFT_CF_char_IS_UNSIGNED */
    EXPECT_MAX_DECIMAL_WIDTH_(signed char, SCHAR_MIN);
    EXPECT_MAX_DECIMAL_WIDTH_(unsigned char, UCHAR_MAX);
    EXPECT_MAX_DECIMAL_WIDTH_(signed short, SHRT_MIN);
    EXPECT_MAX_DECIMAL_WIDTH_(unsigned short, USHRT_MAX);
    EXPECT_MAX_DECIMAL_WIDTH_(signed int, INT_MIN);
    EXPECT_MAX_DECIMAL_WIDTH_(unsigned int, UINT_MAX);
    EXPECT_MAX_DECIMAL_WIDTH_(signed long, LONG_MIN);
    EXPECT_MAX_DECIMAL_WIDTH_(unsigned long, ULONG_MAX);
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    EXPECT_MAX_DECIMAL_WIDTH_(signed long long, LLONG_MIN);
    EXPECT_MAX_DECIMAL_WIDTH_(unsigned long long, ULLONG_MAX);
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_maxDecimalWidthWithoutSign_FIXED()
{
    TEST_INT_EQ(3, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint8_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(3, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint8_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(5, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint16_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(5, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint16_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(10, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint32_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(10, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint32_t>::maxDecimalWidthWithoutSign));
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ(19, int(stlsoft::integral_format_width_limits<stlsoft::ss_sint64_t>::maxDecimalWidthWithoutSign));
    TEST_INT_EQ(20, int(stlsoft::integral_format_width_limits<stlsoft::ss_uint64_t>::maxDecimalWidthWithoutSign));
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

