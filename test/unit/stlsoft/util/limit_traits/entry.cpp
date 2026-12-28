/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/limit_traits/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::limit_traits`.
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

#include <stlsoft/util/limit_traits.h>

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

    static void TEST_bool();
    static void TEST_signed_char();
    static void TEST_signed_int();
    static void TEST_signed_long();
    static void TEST_signed_long_long();
    static void TEST_signed_short();
    static void TEST_ss_sint16_t();
    static void TEST_ss_sint32_t();
    static void TEST_ss_sint64_t();
    static void TEST_ss_sint8_t();
    static void TEST_ss_uint16_t();
    static void TEST_ss_uint32_t();
    static void TEST_ss_uint64_t();
    static void TEST_ss_uint8_t();
    static void TEST_unsigned_char();
    static void TEST_unsigned_int();
    static void TEST_unsigned_long();
    static void TEST_unsigned_long_long();
    static void TEST_unsigned_short();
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
        XTESTS_RUN_CASE(TEST_bool);
        XTESTS_RUN_CASE(TEST_signed_char);
        XTESTS_RUN_CASE(TEST_signed_int);
        XTESTS_RUN_CASE(TEST_signed_long);
        XTESTS_RUN_CASE(TEST_signed_long_long);
        XTESTS_RUN_CASE(TEST_signed_short);
        XTESTS_RUN_CASE(TEST_ss_sint16_t);
        XTESTS_RUN_CASE(TEST_ss_sint32_t);
        XTESTS_RUN_CASE(TEST_ss_sint64_t);
        XTESTS_RUN_CASE(TEST_ss_sint8_t);
        XTESTS_RUN_CASE(TEST_ss_uint16_t);
        XTESTS_RUN_CASE(TEST_ss_uint32_t);
        XTESTS_RUN_CASE(TEST_ss_uint64_t);
        XTESTS_RUN_CASE(TEST_ss_uint8_t);
        XTESTS_RUN_CASE(TEST_unsigned_char);
        XTESTS_RUN_CASE(TEST_unsigned_int);
        XTESTS_RUN_CASE(TEST_unsigned_long);
        XTESTS_RUN_CASE(TEST_unsigned_long_long);
        XTESTS_RUN_CASE(TEST_unsigned_short);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_bool()
{
    TEST_BOOLEAN_FALSE(stlsoft::limit_traits<bool>::minimum());
    TEST_BOOLEAN_TRUE(stlsoft::limit_traits<bool>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_BOOLEAN_FALSE(stlsoft::limit_traits<bool>::minimum_value);
    TEST_BOOLEAN_TRUE(stlsoft::limit_traits<bool>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_signed_char()
{
    TEST_INT_EQ(SCHAR_MIN, stlsoft::limit_traits<signed char>::minimum());
    TEST_INT_EQ(SCHAR_MAX, stlsoft::limit_traits<signed char>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(SCHAR_MIN, stlsoft::limit_traits<signed char>::minimum_value);
    TEST_INT_EQ(SCHAR_MAX, stlsoft::limit_traits<signed char>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_signed_int()
{
    TEST_INT_EQ(INT_MIN, stlsoft::limit_traits<signed int>::minimum());
    TEST_INT_EQ(INT_MAX, stlsoft::limit_traits<signed int>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(INT_MIN, stlsoft::limit_traits<signed int>::minimum_value);
    TEST_INT_EQ(INT_MAX, stlsoft::limit_traits<signed int>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_signed_long()
{
    TEST_INT_EQ(LONG_MIN, stlsoft::limit_traits<signed long>::minimum());
    TEST_INT_EQ(LONG_MAX, stlsoft::limit_traits<signed long>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(LONG_MIN, stlsoft::limit_traits<signed long>::minimum_value);
    TEST_INT_EQ(LONG_MAX, stlsoft::limit_traits<signed long>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_signed_long_long()
{
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT

# ifdef LLONG_MIN
    TEST_INT_EQ(LLONG_MIN, stlsoft::limit_traits<signed long long>::minimum());
# endif
# ifdef LLONG_MAX
    TEST_INT_EQ(LLONG_MAX, stlsoft::limit_traits<signed long long>::maximum());
# endif

# ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
#  ifdef LLONG_MIN
    TEST_INT_EQ(LLONG_MIN, stlsoft::limit_traits<signed long long>::minimum_value);
#  endif
#  ifdef LLONG_MAX
    TEST_INT_EQ(LLONG_MAX, stlsoft::limit_traits<signed long long>::maximum_value);
#  endif
# endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */

#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_signed_short()
{
    TEST_INT_EQ(SHRT_MIN, stlsoft::limit_traits<signed short>::minimum());
    TEST_INT_EQ(SHRT_MAX, stlsoft::limit_traits<signed short>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(SHRT_MIN, stlsoft::limit_traits<signed short>::minimum_value);
    TEST_INT_EQ(SHRT_MAX, stlsoft::limit_traits<signed short>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_sint16_t()
{
    TEST_INT_EQ(STLSOFT_GEN_SINT16_SUFFIX(-32768), stlsoft::limit_traits<stlsoft::ss_sint16_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_SINT16_SUFFIX(+32767), stlsoft::limit_traits<stlsoft::ss_sint16_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_SINT16_SUFFIX(-32768), stlsoft::limit_traits<stlsoft::ss_sint16_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_SINT16_SUFFIX(+32767), stlsoft::limit_traits<stlsoft::ss_sint16_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_sint32_t()
{
    TEST_INT_EQ((- STLSOFT_GEN_SINT32_SUFFIX(2147483647) - 1), stlsoft::limit_traits<stlsoft::ss_sint32_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_SINT32_SUFFIX(0x7fffffff), stlsoft::limit_traits<stlsoft::ss_sint32_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ((- STLSOFT_GEN_SINT32_SUFFIX(2147483647) - 1), stlsoft::limit_traits<stlsoft::ss_sint32_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_SINT32_SUFFIX(0x7fffffff), stlsoft::limit_traits<stlsoft::ss_sint32_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_sint64_t()
{
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ((-STLSOFT_GEN_SINT64_SUFFIX(9223372036854775807) - 1), stlsoft::limit_traits<stlsoft::ss_sint64_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_SINT64_SUFFIX(0x7fffffffffffffff), stlsoft::limit_traits<stlsoft::ss_sint64_t>::maximum());

# ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ((-STLSOFT_GEN_SINT64_SUFFIX(9223372036854775807) - 1), stlsoft::limit_traits<stlsoft::ss_sint64_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_SINT64_SUFFIX(0x7fffffffffffffff), stlsoft::limit_traits<stlsoft::ss_sint64_t>::maximum_value);
# endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_ss_sint8_t()
{
    TEST_INT_EQ(STLSOFT_GEN_SINT8_SUFFIX(-128), stlsoft::limit_traits<stlsoft::ss_sint8_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_SINT8_SUFFIX(+127), stlsoft::limit_traits<stlsoft::ss_sint8_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_SINT8_SUFFIX(-128), stlsoft::limit_traits<stlsoft::ss_sint8_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_SINT8_SUFFIX(+127), stlsoft::limit_traits<stlsoft::ss_sint8_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_uint16_t()
{
    TEST_INT_EQ(STLSOFT_GEN_UINT16_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint16_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_UINT16_SUFFIX(+65535), stlsoft::limit_traits<stlsoft::ss_uint16_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_UINT16_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint16_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_UINT16_SUFFIX(+65535), stlsoft::limit_traits<stlsoft::ss_uint16_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_uint32_t()
{
    TEST_INT_EQ(STLSOFT_GEN_UINT32_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint32_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_UINT32_SUFFIX(+4294967295), stlsoft::limit_traits<stlsoft::ss_uint32_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_UINT32_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint32_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_UINT32_SUFFIX(+4294967295), stlsoft::limit_traits<stlsoft::ss_uint32_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_ss_uint64_t()
{
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_UINT64_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint64_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_UINT64_SUFFIX(+18446744073709551615), stlsoft::limit_traits<stlsoft::ss_uint64_t>::maximum());

# ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_UINT64_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint64_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_UINT64_SUFFIX(+18446744073709551615), stlsoft::limit_traits<stlsoft::ss_uint64_t>::maximum_value);
# endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_ss_uint8_t()
{
    TEST_INT_EQ(STLSOFT_GEN_UINT8_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint8_t>::minimum());
    TEST_INT_EQ(STLSOFT_GEN_UINT8_SUFFIX(+255), stlsoft::limit_traits<stlsoft::ss_uint8_t>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(STLSOFT_GEN_UINT8_SUFFIX(0), stlsoft::limit_traits<stlsoft::ss_uint8_t>::minimum_value);
    TEST_INT_EQ(STLSOFT_GEN_UINT8_SUFFIX(+255), stlsoft::limit_traits<stlsoft::ss_uint8_t>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_unsigned_char()
{
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned char>::minimum());
    TEST_INT_EQ(UCHAR_MAX, stlsoft::limit_traits<unsigned char>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned char>::minimum_value);
    TEST_INT_EQ(UCHAR_MAX, stlsoft::limit_traits<unsigned char>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_unsigned_int()
{
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned int>::minimum());
    TEST_INT_EQ(UINT_MAX, stlsoft::limit_traits<unsigned int>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned int>::minimum_value);
    TEST_INT_EQ(UINT_MAX, stlsoft::limit_traits<unsigned int>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_unsigned_long()
{
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned long>::minimum());
    TEST_INT_EQ(ULONG_MAX, stlsoft::limit_traits<unsigned long>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned long>::minimum_value);
    TEST_INT_EQ(ULONG_MAX, stlsoft::limit_traits<unsigned long>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}

static void TEST_unsigned_long_long()
{
#ifdef STLSOFT_CF_BUILTIN_long_long_SUPPORT

    TEST_INT_EQ(0, stlsoft::limit_traits<unsigned long long>::minimum());
# ifdef ULLONG_MAX
    TEST_INT_EQ(ULLONG_MAX, stlsoft::limit_traits<unsigned long long>::maximum());
# endif

# ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(0, stlsoft::limit_traits<unsigned long long>::minimum_value);
#  ifdef ULLONG_MAX
    TEST_INT_EQ(ULLONG_MAX, stlsoft::limit_traits<unsigned long long>::maximum_value);
#  endif
# endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */

#endif /* STLSOFT_CF_BUILTIN_long_long_SUPPORT */
}

static void TEST_unsigned_short()
{
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned short>::minimum());
    TEST_INT_EQ(USHRT_MAX, stlsoft::limit_traits<unsigned short>::maximum());

#ifdef STLSOFT_CF_MEMBER_CONSTANT_SUPPORT
    TEST_INT_EQ(0u, stlsoft::limit_traits<unsigned short>::minimum_value);
    TEST_INT_EQ(USHRT_MAX, stlsoft::limit_traits<unsigned short>::maximum_value);
#endif /* STLSOFT_CF_MEMBER_CONSTANT_SUPPORT */
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

