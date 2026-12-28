/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/integral_printf_traits/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::integral_printf_traits`.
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

#include <stlsoft/util/integral_printf_traits.hpp>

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

    static void TEST_decimal_format_FIXED();
    static void TEST_decimal_format_NATIVE();
    static void TEST_format_FIXED();
    static void TEST_format_NATIVE();
    static void TEST_hex_format_FIXED();
    static void TEST_hex_format_NATIVE();
    static void TEST_hexadecimal_format_lower_FIXED();
    static void TEST_hexadecimal_format_lower_NATIVE();
    static void TEST_hexadecimal_format_upper_FIXED();
    static void TEST_hexadecimal_format_upper_NATIVE();
    static void TEST_maxDecimalWidth();
    static void TEST_octal_format_FIXED();
    static void TEST_octal_format_NATIVE();
    static void TEST_size_min_max_FIXED();
    static void TEST_size_min_max_NATIVE();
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
        XTESTS_RUN_CASE(TEST_decimal_format_FIXED);
        XTESTS_RUN_CASE(TEST_decimal_format_NATIVE);
        XTESTS_RUN_CASE(TEST_format_FIXED);
        XTESTS_RUN_CASE(TEST_format_NATIVE);
        XTESTS_RUN_CASE(TEST_hex_format_FIXED);
        XTESTS_RUN_CASE(TEST_hex_format_NATIVE);
        XTESTS_RUN_CASE(TEST_hexadecimal_format_lower_FIXED);
        XTESTS_RUN_CASE(TEST_hexadecimal_format_lower_NATIVE);
        XTESTS_RUN_CASE(TEST_hexadecimal_format_upper_FIXED);
        XTESTS_RUN_CASE(TEST_hexadecimal_format_upper_NATIVE);
        XTESTS_RUN_CASE(TEST_maxDecimalWidth);
        XTESTS_RUN_CASE(TEST_octal_format_FIXED);
        XTESTS_RUN_CASE(TEST_octal_format_NATIVE);
        XTESTS_RUN_CASE(TEST_size_min_max_FIXED);
        XTESTS_RUN_CASE(TEST_size_min_max_NATIVE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

#if defined(STLSOFT_CF_64_BIT_PRINTF_USES_I64)
# define STLSOFT_TEST_FMT64_D                               "%I64d"
# define STLSOFT_TEST_FMT64_U                               "%I64u"
# define STLSOFT_TEST_FMT64_X                               "%I64x"
# define STLSOFT_TEST_FMT64_XX                              "%I64X"
# define STLSOFT_TEST_FMT64_O                               "%I64o"
# define STLSOFT_TEST_WFMT64_D                              L"%I64d"
# define STLSOFT_TEST_WFMT64_U                              L"%I64u"
# define STLSOFT_TEST_WFMT64_X                              L"%I64x"
# define STLSOFT_TEST_WFMT64_XX                             L"%I64X"
# define STLSOFT_TEST_WFMT64_O                              L"%I64o"
#else /* ? STLSOFT_CF_64_BIT_PRINTF_USES_I64 */
# define STLSOFT_TEST_FMT64_D                               "%lld"
# define STLSOFT_TEST_FMT64_U                               "%llu"
# define STLSOFT_TEST_FMT64_X                               "%llx"
# define STLSOFT_TEST_FMT64_XX                              "%llX"
# define STLSOFT_TEST_FMT64_O                               "%llo"
# define STLSOFT_TEST_WFMT64_D                              L"%lld"
# define STLSOFT_TEST_WFMT64_U                              L"%llu"
# define STLSOFT_TEST_WFMT64_X                              L"%llx"
# define STLSOFT_TEST_WFMT64_XX                             L"%llX"
# define STLSOFT_TEST_WFMT64_O                              L"%llo"
#endif /* STLSOFT_CF_64_BIT_PRINTF_USES_I64 */

#define EXPECT_DECIMAL_FORMAT_(type, fmt_a, fmt_w)                          \
                                                                            \
    do                                                                      \
    {                                                                       \
        TEST_MS_EQ((fmt_a), stlsoft::integral_printf_traits<type>::decimal_format_a()); \
        TEST_WS_EQ((fmt_w), stlsoft::integral_printf_traits<type>::decimal_format_w()); \
    } while (0)

#define EXPECT_HEXADECIMAL_FORMAT_(type, upper, fmt_a, fmt_w)               \
                                                                            \
    do                                                                      \
    {                                                                       \
        TEST_MS_EQ((fmt_a), stlsoft::integral_printf_traits<type>::hexadecimal_format_a(upper)); \
        TEST_WS_EQ((fmt_w), stlsoft::integral_printf_traits<type>::hexadecimal_format_w(upper)); \
    } while (0)

#define EXPECT_OCTAL_FORMAT_(type, fmt_a, fmt_w)                            \
                                                                            \
    do                                                                      \
    {                                                                       \
        TEST_MS_EQ((fmt_a), stlsoft::integral_printf_traits<type>::octal_format_a()); \
        TEST_WS_EQ((fmt_w), stlsoft::integral_printf_traits<type>::octal_format_w()); \
    } while (0)


static void TEST_decimal_format_FIXED()
{
    EXPECT_DECIMAL_FORMAT_(stlsoft::sint8_t, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(stlsoft::uint8_t, "%u", L"%u");
    EXPECT_DECIMAL_FORMAT_(stlsoft::sint16_t, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(stlsoft::uint16_t, "%u", L"%u");
    EXPECT_DECIMAL_FORMAT_(stlsoft::sint32_t, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(stlsoft::uint32_t, "%u", L"%u");
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    EXPECT_DECIMAL_FORMAT_(stlsoft::sint64_t, STLSOFT_TEST_FMT64_D, STLSOFT_TEST_WFMT64_D);
    EXPECT_DECIMAL_FORMAT_(stlsoft::uint64_t, STLSOFT_TEST_FMT64_U, STLSOFT_TEST_WFMT64_U);
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_decimal_format_NATIVE()
{
#ifdef STLSOFT_CF_char_IS_UNSIGNED
    EXPECT_DECIMAL_FORMAT_(char, "%u", L"%u");
#else /* ? STLSOFT_CF_char_IS_UNSIGNED */
    EXPECT_DECIMAL_FORMAT_(char, "%d", L"%d");
#endif /* STLSOFT_CF_char_IS_UNSIGNED */
    EXPECT_DECIMAL_FORMAT_(signed char, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(unsigned char, "%u", L"%u");
    EXPECT_DECIMAL_FORMAT_(signed short, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(unsigned short, "%u", L"%u");
    EXPECT_DECIMAL_FORMAT_(signed int, "%d", L"%d");
    EXPECT_DECIMAL_FORMAT_(unsigned int, "%u", L"%u");
    EXPECT_DECIMAL_FORMAT_(signed long, "%ld", L"%ld");
    EXPECT_DECIMAL_FORMAT_(unsigned long, "%lu", L"%lu");
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    EXPECT_DECIMAL_FORMAT_(signed long long, STLSOFT_TEST_FMT64_D, STLSOFT_TEST_WFMT64_D);
    EXPECT_DECIMAL_FORMAT_(unsigned long long, STLSOFT_TEST_FMT64_U, STLSOFT_TEST_WFMT64_U);
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_format_FIXED()
{
# include <stlsoft/internal/warnings/push/suppress_deprecation_.h>
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<stlsoft::sint8_t>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<stlsoft::sint8_t>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<stlsoft::uint8_t>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<stlsoft::uint8_t>::format_w());
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<stlsoft::sint16_t>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<stlsoft::sint16_t>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<stlsoft::uint16_t>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<stlsoft::uint16_t>::format_w());
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<stlsoft::sint32_t>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<stlsoft::sint32_t>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<stlsoft::uint32_t>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<stlsoft::uint32_t>::format_w());
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_MS_EQ(STLSOFT_TEST_FMT64_D, stlsoft::integral_printf_traits<stlsoft::sint64_t>::format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_D, stlsoft::integral_printf_traits<stlsoft::sint64_t>::format_w());
    TEST_MS_EQ(STLSOFT_TEST_FMT64_U, stlsoft::integral_printf_traits<stlsoft::uint64_t>::format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_U, stlsoft::integral_printf_traits<stlsoft::uint64_t>::format_w());
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
# include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>
}

static void TEST_format_NATIVE()
{
# include <stlsoft/internal/warnings/push/suppress_deprecation_.h>
#ifdef STLSOFT_CF_char_IS_UNSIGNED
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<char>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<char>::format_w());
#else /* ? STLSOFT_CF_char_IS_UNSIGNED */
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<char>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<char>::format_w());
#endif /* STLSOFT_CF_char_IS_UNSIGNED */
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<signed char>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<signed char>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<unsigned char>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<unsigned char>::format_w());
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<signed short>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<signed short>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<unsigned short>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<unsigned short>::format_w());
    TEST_MS_EQ("%d", stlsoft::integral_printf_traits<signed int>::format_a());
    TEST_WS_EQ(L"%d", stlsoft::integral_printf_traits<signed int>::format_w());
    TEST_MS_EQ("%u", stlsoft::integral_printf_traits<unsigned int>::format_a());
    TEST_WS_EQ(L"%u", stlsoft::integral_printf_traits<unsigned int>::format_w());
    TEST_MS_EQ("%ld", stlsoft::integral_printf_traits<signed long>::format_a());
    TEST_WS_EQ(L"%ld", stlsoft::integral_printf_traits<signed long>::format_w());
    TEST_MS_EQ("%lu", stlsoft::integral_printf_traits<unsigned long>::format_a());
    TEST_WS_EQ(L"%lu", stlsoft::integral_printf_traits<unsigned long>::format_w());
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    TEST_MS_EQ(STLSOFT_TEST_FMT64_D, stlsoft::integral_printf_traits<signed long long>::format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_D, stlsoft::integral_printf_traits<signed long long>::format_w());
    TEST_MS_EQ(STLSOFT_TEST_FMT64_U, stlsoft::integral_printf_traits<unsigned long long>::format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_U, stlsoft::integral_printf_traits<unsigned long long>::format_w());
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
# include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>
}

static void TEST_hex_format_FIXED()
{
# include <stlsoft/internal/warnings/push/suppress_deprecation_.h>
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::sint8_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::sint8_t>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::uint8_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::uint8_t>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::sint16_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::sint16_t>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::uint16_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::uint16_t>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::sint32_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::sint32_t>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<stlsoft::uint32_t>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<stlsoft::uint32_t>::hex_format_w());
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_MS_EQ(STLSOFT_TEST_FMT64_X, stlsoft::integral_printf_traits<stlsoft::sint64_t>::hex_format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_X, stlsoft::integral_printf_traits<stlsoft::sint64_t>::hex_format_w());
    TEST_MS_EQ(STLSOFT_TEST_FMT64_X, stlsoft::integral_printf_traits<stlsoft::uint64_t>::hex_format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_X, stlsoft::integral_printf_traits<stlsoft::uint64_t>::hex_format_w());
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
# include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>
}

static void TEST_hex_format_NATIVE()
{
# include <stlsoft/internal/warnings/push/suppress_deprecation_.h>
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<signed char>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<signed char>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<unsigned char>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<unsigned char>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<signed short>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<signed short>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<unsigned short>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<unsigned short>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<signed int>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<signed int>::hex_format_w());
    TEST_MS_EQ("%x", stlsoft::integral_printf_traits<unsigned int>::hex_format_a());
    TEST_WS_EQ(L"%x", stlsoft::integral_printf_traits<unsigned int>::hex_format_w());
    TEST_MS_EQ("%lx", stlsoft::integral_printf_traits<signed long>::hex_format_a());
    TEST_WS_EQ(L"%lx", stlsoft::integral_printf_traits<signed long>::hex_format_w());
    TEST_MS_EQ("%lx", stlsoft::integral_printf_traits<unsigned long>::hex_format_a());
    TEST_WS_EQ(L"%lx", stlsoft::integral_printf_traits<unsigned long>::hex_format_w());
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    TEST_MS_EQ(STLSOFT_TEST_FMT64_X, stlsoft::integral_printf_traits<signed long long>::hex_format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_X, stlsoft::integral_printf_traits<signed long long>::hex_format_w());
    TEST_MS_EQ(STLSOFT_TEST_FMT64_X, stlsoft::integral_printf_traits<unsigned long long>::hex_format_a());
    TEST_WS_EQ(STLSOFT_TEST_WFMT64_X, stlsoft::integral_printf_traits<unsigned long long>::hex_format_w());
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
# include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>
}

static void TEST_hexadecimal_format_lower_FIXED()
{
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint8_t, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint8_t, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint16_t, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint16_t, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint32_t, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint32_t, false, "%x", L"%x");
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint64_t, false, STLSOFT_TEST_FMT64_X, STLSOFT_TEST_WFMT64_X);
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint64_t, false, STLSOFT_TEST_FMT64_X, STLSOFT_TEST_WFMT64_X);
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_hexadecimal_format_lower_NATIVE()
{
    EXPECT_HEXADECIMAL_FORMAT_(signed char, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned char, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(signed short, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned short, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(signed int, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned int, false, "%x", L"%x");
    EXPECT_HEXADECIMAL_FORMAT_(signed long, false, "%lx", L"%lx");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned long, false, "%lx", L"%lx");
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    EXPECT_HEXADECIMAL_FORMAT_(signed long long, false, STLSOFT_TEST_FMT64_X, STLSOFT_TEST_WFMT64_X);
    EXPECT_HEXADECIMAL_FORMAT_(unsigned long long, false, STLSOFT_TEST_FMT64_X, STLSOFT_TEST_WFMT64_X);
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_hexadecimal_format_upper_FIXED()
{
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint8_t, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint8_t, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint16_t, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint16_t, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint32_t, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint32_t, true, "%X", L"%X");
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::sint64_t, true, STLSOFT_TEST_FMT64_XX, STLSOFT_TEST_WFMT64_XX);
    EXPECT_HEXADECIMAL_FORMAT_(stlsoft::uint64_t, true, STLSOFT_TEST_FMT64_XX, STLSOFT_TEST_WFMT64_XX);
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_hexadecimal_format_upper_NATIVE()
{
    EXPECT_HEXADECIMAL_FORMAT_(signed char, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned char, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(signed short, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned short, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(signed int, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned int, true, "%X", L"%X");
    EXPECT_HEXADECIMAL_FORMAT_(signed long, true, "%lX", L"%lX");
    EXPECT_HEXADECIMAL_FORMAT_(unsigned long, true, "%lX", L"%lX");
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    EXPECT_HEXADECIMAL_FORMAT_(signed long long, true, STLSOFT_TEST_FMT64_XX, STLSOFT_TEST_WFMT64_XX);
    EXPECT_HEXADECIMAL_FORMAT_(unsigned long long, true, STLSOFT_TEST_FMT64_XX, STLSOFT_TEST_WFMT64_XX);
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_maxDecimalWidth()
{
    TEST_INT_EQ(4, int(stlsoft::integral_printf_traits<stlsoft::ss_sint8_t>::maxDecimalWidth));
    TEST_INT_EQ(3, int(stlsoft::integral_printf_traits<stlsoft::ss_uint8_t>::maxDecimalWidth));
    TEST_INT_EQ(6, int(stlsoft::integral_printf_traits<stlsoft::ss_sint16_t>::maxDecimalWidth));
    TEST_INT_EQ(5, int(stlsoft::integral_printf_traits<stlsoft::ss_uint16_t>::maxDecimalWidth));
    TEST_INT_EQ(11, int(stlsoft::integral_printf_traits<stlsoft::ss_sint32_t>::maxDecimalWidth));
    TEST_INT_EQ(10, int(stlsoft::integral_printf_traits<stlsoft::ss_uint32_t>::maxDecimalWidth));
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ(20, int(stlsoft::integral_printf_traits<stlsoft::ss_sint64_t>::maxDecimalWidth));
    TEST_INT_EQ(20, int(stlsoft::integral_printf_traits<stlsoft::ss_uint64_t>::maxDecimalWidth));
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_octal_format_FIXED()
{
    EXPECT_OCTAL_FORMAT_(stlsoft::sint8_t, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(stlsoft::uint8_t, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(stlsoft::sint16_t, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(stlsoft::uint16_t, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(stlsoft::sint32_t, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(stlsoft::uint32_t, "%o", L"%o");
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    EXPECT_OCTAL_FORMAT_(stlsoft::sint64_t, STLSOFT_TEST_FMT64_O, STLSOFT_TEST_WFMT64_O);
    EXPECT_OCTAL_FORMAT_(stlsoft::uint64_t, STLSOFT_TEST_FMT64_O, STLSOFT_TEST_WFMT64_O);
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_octal_format_NATIVE()
{
    EXPECT_OCTAL_FORMAT_(signed char, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(unsigned char, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(signed short, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(unsigned short, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(signed int, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(unsigned int, "%o", L"%o");
    EXPECT_OCTAL_FORMAT_(signed long, "%lo", L"%lo");
    EXPECT_OCTAL_FORMAT_(unsigned long, "%lo", L"%lo");
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT
    EXPECT_OCTAL_FORMAT_(signed long long, STLSOFT_TEST_FMT64_O, STLSOFT_TEST_WFMT64_O);
    EXPECT_OCTAL_FORMAT_(unsigned long long, STLSOFT_TEST_FMT64_O, STLSOFT_TEST_WFMT64_O);
#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_size_min_max_FIXED()
{
    TEST_INT_EQ(5, int(stlsoft::integral_printf_traits<stlsoft::ss_sint8_t>::size_min));
    TEST_INT_EQ(4, int(stlsoft::integral_printf_traits<stlsoft::ss_sint8_t>::size_max));
    TEST_INT_EQ(5, int(stlsoft::integral_printf_traits<stlsoft::ss_sint8_t>::size));

    TEST_INT_EQ(2, int(stlsoft::integral_printf_traits<stlsoft::ss_uint8_t>::size_min));
    TEST_INT_EQ(4, int(stlsoft::integral_printf_traits<stlsoft::ss_uint8_t>::size_max));
    TEST_INT_EQ(4, int(stlsoft::integral_printf_traits<stlsoft::ss_uint8_t>::size));

    TEST_INT_EQ(7, int(stlsoft::integral_printf_traits<stlsoft::ss_sint16_t>::size_min));
    TEST_INT_EQ(6, int(stlsoft::integral_printf_traits<stlsoft::ss_sint16_t>::size_max));
    TEST_INT_EQ(7, int(stlsoft::integral_printf_traits<stlsoft::ss_sint16_t>::size));

    TEST_INT_EQ(2, int(stlsoft::integral_printf_traits<stlsoft::ss_uint16_t>::size_min));
    TEST_INT_EQ(6, int(stlsoft::integral_printf_traits<stlsoft::ss_uint16_t>::size_max));
    TEST_INT_EQ(6, int(stlsoft::integral_printf_traits<stlsoft::ss_uint16_t>::size));

    TEST_INT_EQ(12, int(stlsoft::integral_printf_traits<stlsoft::ss_sint32_t>::size_min));
    TEST_INT_EQ(11, int(stlsoft::integral_printf_traits<stlsoft::ss_sint32_t>::size_max));
    TEST_INT_EQ(12, int(stlsoft::integral_printf_traits<stlsoft::ss_sint32_t>::size));

    TEST_INT_EQ(2, int(stlsoft::integral_printf_traits<stlsoft::ss_uint32_t>::size_min));
    TEST_INT_EQ(11, int(stlsoft::integral_printf_traits<stlsoft::ss_uint32_t>::size_max));
    TEST_INT_EQ(11, int(stlsoft::integral_printf_traits<stlsoft::ss_uint32_t>::size));

#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ(21, int(stlsoft::integral_printf_traits<stlsoft::ss_sint64_t>::size_min));
    TEST_INT_EQ(20, int(stlsoft::integral_printf_traits<stlsoft::ss_sint64_t>::size_max));
    TEST_INT_EQ(21, int(stlsoft::integral_printf_traits<stlsoft::ss_sint64_t>::size));

    TEST_INT_EQ(2, int(stlsoft::integral_printf_traits<stlsoft::ss_uint64_t>::size_min));
    TEST_INT_EQ(21, int(stlsoft::integral_printf_traits<stlsoft::ss_uint64_t>::size_max));
    TEST_INT_EQ(21, int(stlsoft::integral_printf_traits<stlsoft::ss_uint64_t>::size));
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_size_min_max_NATIVE()
{
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_SCHAR_MIN)), size_t(stlsoft::integral_printf_traits<signed char>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_SCHAR_MAX)), size_t(stlsoft::integral_printf_traits<signed char>::size_max));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_UCHAR_MIN)), size_t(stlsoft::integral_printf_traits<unsigned char>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_UCHAR_MAX)), size_t(stlsoft::integral_printf_traits<unsigned char>::size_max));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_SHORT_MIN)), size_t(stlsoft::integral_printf_traits<signed short>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_SHORT_MAX)), size_t(stlsoft::integral_printf_traits<signed short>::size_max));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_USHORT_MIN)), size_t(stlsoft::integral_printf_traits<unsigned short>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_USHORT_MAX)), size_t(stlsoft::integral_printf_traits<unsigned short>::size_max));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_LONG_MIN)), size_t(stlsoft::integral_printf_traits<signed long>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_LONG_MAX)), size_t(stlsoft::integral_printf_traits<signed long>::size_max));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_ULONG_MIN)), size_t(stlsoft::integral_printf_traits<unsigned long>::size_min));
    TEST_INT_EQ(sizeof(STLSOFT_STRINGIZE(STLSOFT_INTEGRAL_PRINTF_TRAITS_ULONG_MAX)), size_t(stlsoft::integral_printf_traits<unsigned long>::size_max));
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

