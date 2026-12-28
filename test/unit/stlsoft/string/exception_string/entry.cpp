/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/exception_string/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::exception_string`.
 *
 * Created: 3rd February 2011
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#define _SCL_SECURE_NO_WARNINGS

#include <stlsoft/util/exception_string.hpp>


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * constants
 */

#ifdef STLSOFT_DEBUG
size_t const NUM_ITERATIONS =   1000u;
#else /* ? STLSOFT_DEBUG */
size_t const NUM_ITERATIONS =   1000000u;
#endif /* STLSOFT_DEBUG */


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_DEFAULT_INSTANCE();
    static void TEST_CTOR_SHORT();
    static void TEST_CTOR_COUNTED_13();
    static void TEST_CTOR_COUNTED_PREFIX();

    static void TEST_DEFAULT_CTOR_AND_LENGTH();
    static void TEST_DEFAULT_CTOR_AND_SIZE();
    static void TEST_C_STRING_CTOR_SHORT();
    static void TEST_C_STRING_CTOR_GROWING_LENGTHS();
    static void TEST_COPY_CTOR_SHORT();
    static void TEST_COPY_CTOR_GROWING_LENGTHS();
    static void TEST_SLICE_CTOR_SINGLE_CHAR();
    static void TEST_SLICE_CTOR_PREFIX();

    static void TEST_STRING_CONCATENATION_SHORT();
    static void TEST_STRING_CONCATENATION_GROWING_LENGTHS();
#if _STLSOFT_VER >= 0x010c0000

    static void TEST_SWAP_MEMBER();
    static void TEST_SWAP_stlsoft_swap();
    static void TEST_SWAP_std_swap();
    static void TEST_CTOR_CHAR_THEN_APPEND_DISABLED();
#endif
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char *argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.string.exception_string", verbosity))
    {
        XTESTS_RUN_CASE(TEST_DEFAULT_INSTANCE);
        XTESTS_RUN_CASE(TEST_CTOR_SHORT);
        XTESTS_RUN_CASE(TEST_CTOR_COUNTED_13);
        XTESTS_RUN_CASE(TEST_CTOR_COUNTED_PREFIX);

        XTESTS_RUN_CASE(TEST_DEFAULT_CTOR_AND_LENGTH);
        XTESTS_RUN_CASE(TEST_DEFAULT_CTOR_AND_SIZE);
        XTESTS_RUN_CASE(TEST_C_STRING_CTOR_SHORT);
        XTESTS_RUN_CASE(TEST_C_STRING_CTOR_GROWING_LENGTHS);
        XTESTS_RUN_CASE(TEST_COPY_CTOR_SHORT);
        XTESTS_RUN_CASE(TEST_COPY_CTOR_GROWING_LENGTHS);
        XTESTS_RUN_CASE(TEST_SLICE_CTOR_SINGLE_CHAR);
        XTESTS_RUN_CASE(TEST_SLICE_CTOR_PREFIX);

        XTESTS_RUN_CASE(TEST_STRING_CONCATENATION_SHORT);
        XTESTS_RUN_CASE(TEST_STRING_CONCATENATION_GROWING_LENGTHS);
#if _STLSOFT_VER >= 0x010c0000

        XTESTS_RUN_CASE(TEST_SWAP_MEMBER);
        XTESTS_RUN_CASE(TEST_SWAP_stlsoft_swap);
        XTESTS_RUN_CASE(TEST_SWAP_std_swap);
        XTESTS_RUN_CASE(TEST_CTOR_CHAR_THEN_APPEND_DISABLED);
#endif

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * macros
 */

/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    using stlsoft::exception_string;


static void TEST_DEFAULT_INSTANCE()
{
    exception_string xs;

    TEST_BOOLEAN_TRUE(xs.empty());
    TEST_INT_EQ(0u, xs.size());
}

static void TEST_CTOR_SHORT()
{
    exception_string    xs("abc");

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(3u, xs.size());
    TEST_MS_EQ("abc", xs);
}

static void TEST_CTOR_COUNTED_13()
{
    exception_string    xs("abcdefghijklmno", 13u);

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(13u, xs.size());
    TEST_MS_EQ("abcdefghijklm", xs);
}

static void TEST_CTOR_COUNTED_PREFIX()
{
    exception_string    xs("abcdefghijklmno", 3u);

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(3u, xs.size());
    TEST_MS_EQ("abc", xs);
}

static void TEST_DEFAULT_CTOR_AND_LENGTH()
{
    stlsoft::exception_string xs;

    TEST_BOOLEAN_TRUE(xs.empty());
    TEST_INT_EQ(0u, xs.length());
}

static void TEST_DEFAULT_CTOR_AND_SIZE()
{
    stlsoft::exception_string xs;

    TEST_BOOLEAN_TRUE(xs.empty());
    TEST_INT_EQ(0u, xs.size());
}

static void TEST_C_STRING_CTOR_SHORT()
{
    stlsoft::exception_string xs("a");

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(1u, xs.size());
    TEST_MS_EQ("a", xs);
}

static void TEST_C_STRING_CTOR_GROWING_LENGTHS()
{
    { for (size_t i = 1u; i != NUM_ITERATIONS; i *= 10u)
    {
        std::string s(i, '*');

        stlsoft::exception_string xs(s.c_str());

        TEST_BOOLEAN_FALSE(xs.empty());
        TEST_INT_EQ(i, xs.size());
        TEST_MS_EQ(s, xs);
    }}
}

static void TEST_COPY_CTOR_SHORT()
{
    stlsoft::exception_string xs1("a");

    TEST_BOOLEAN_FALSE(xs1.empty());
    TEST_INT_EQ(1u, xs1.size());
    TEST_MS_EQ("a", xs1);

    stlsoft::exception_string xs2(xs1);

    TEST_BOOLEAN_FALSE(xs2.empty());
    TEST_INT_EQ(1u, xs2.size());
    TEST_MS_EQ("a", xs2);
    TEST_MS_EQ(xs1, xs2);
}

static void TEST_COPY_CTOR_GROWING_LENGTHS()
{
    { for (size_t i = 1u; i != NUM_ITERATIONS; i *= 10u)
    {
        std::string s(i, '*');

        stlsoft::exception_string xs1(s.c_str());

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(i, xs1.size());
        TEST_MS_EQ(s, xs1);

        stlsoft::exception_string xs2(xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(i, xs2.size());
        TEST_MS_EQ(s, xs2);
    }}
}

static void TEST_SLICE_CTOR_SINGLE_CHAR()
{
    stlsoft::exception_string xs("a", 1u);

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(1u, xs.size());
    TEST_MS_EQ("a", xs);
}

static void TEST_SLICE_CTOR_PREFIX()
{
    stlsoft::exception_string xs("ab", 1u);

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(1u, xs.size());
    TEST_MS_EQ("a", xs);
}

static void TEST_STRING_CONCATENATION_SHORT()
{
    stlsoft::exception_string xs1("a");

    TEST_BOOLEAN_FALSE(xs1.empty());
    TEST_INT_EQ(1u, xs1.size());
    TEST_MS_EQ("a", xs1);

    stlsoft::exception_string xs2 = xs1 + 'b';

    TEST_BOOLEAN_FALSE(xs2.empty());
    TEST_INT_EQ(2u, xs2.size());
    TEST_MS_EQ("ab", xs2);

    stlsoft::exception_string xs3 = xs1 + "b";

    TEST_BOOLEAN_FALSE(xs3.empty());
    TEST_INT_EQ(2u, xs3.size());
    TEST_MS_EQ("ab", xs3);

    stlsoft::exception_string xs4 = 'b' + xs1;

    TEST_BOOLEAN_FALSE(xs4.empty());
    TEST_INT_EQ(2u, xs4.size());
    TEST_MS_EQ("ba", xs4);

    stlsoft::exception_string xs5 = "b" + xs1;

    TEST_BOOLEAN_FALSE(xs5.empty());
    TEST_INT_EQ(2u, xs5.size());
    TEST_MS_EQ("ba", xs5);
}

static void TEST_STRING_CONCATENATION_GROWING_LENGTHS()
{
    { for (size_t i = 1u; i != NUM_ITERATIONS; i *= 10u)
    {
        std::string s(i, '*');

        stlsoft::exception_string xs1(s.c_str());

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(i, xs1.size());
        TEST_MS_EQ(s, xs1);

        stlsoft::exception_string xs2 = xs1 + 'b';

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(i + 1u, xs2.size());
        TEST_MS_EQ(s + "b", xs2);

        stlsoft::exception_string xs3 = xs1 + "b";

        TEST_BOOLEAN_FALSE(xs3.empty());
        TEST_INT_EQ(i + 1u, xs3.size());
        TEST_MS_EQ(s + "b", xs3);

        stlsoft::exception_string xs4 = 'b' + xs1;

        TEST_BOOLEAN_FALSE(xs4.empty());
        TEST_INT_EQ(i + 1u, xs4.size());
        TEST_MS_EQ("b" + s, xs4);

        stlsoft::exception_string xs5 = "b" + xs1;

        TEST_BOOLEAN_FALSE(xs5.empty());
        TEST_INT_EQ(i + 1u, xs5.size());
        TEST_MS_EQ("b" + s, xs5);
    }}
}

#if _STLSOFT_VER >= 0x010c0000

static void TEST_SWAP_MEMBER()
{
    { for (size_t i = 1u; i != NUM_ITERATIONS; i *= 10u)
    {
        std::string s(i, '*');

        stlsoft::exception_string xs1(s.c_str());

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(i, xs1.size());
        TEST_MS_EQ(s, xs1);

        stlsoft::exception_string xs2;

        TEST_BOOLEAN_TRUE(xs2.empty());
        TEST_INT_EQ(0u, xs2.size());

        xs2.swap(xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(i, xs2.size());
        TEST_MS_EQ(s, xs2);

        TEST_BOOLEAN_TRUE(xs1.empty());
        TEST_INT_EQ(0u, xs1.size());
    }}
}

static void TEST_SWAP_stlsoft_swap()
{
        std::string s1("abc");
        std::string s2(2000, '~');

        stlsoft::exception_string xs1(s1.c_str());
        stlsoft::exception_string xs2(s2.c_str());

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(s1.size(), xs1.size());
        TEST_MS_EQ(s1, xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(s2.size(), xs2.size());
        TEST_MS_EQ(s2, xs2);

        stlsoft::swap(xs1, xs2);

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(s2.size(), xs1.size());
        TEST_MS_EQ(s2, xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(s1.size(), xs2.size());
        TEST_MS_EQ(s1, xs2);
}

static void TEST_SWAP_std_swap()
{
        std::string s1("abc");
        std::string s2(2000, '~');

        stlsoft::exception_string xs1(s1.c_str());
        stlsoft::exception_string xs2(s2.c_str());

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(s1.size(), xs1.size());
        TEST_MS_EQ(s1, xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(s2.size(), xs2.size());
        TEST_MS_EQ(s2, xs2);

        std::swap(xs1, xs2);

        TEST_BOOLEAN_FALSE(xs1.empty());
        TEST_INT_EQ(s2.size(), xs1.size());
        TEST_MS_EQ(s2, xs1);

        TEST_BOOLEAN_FALSE(xs2.empty());
        TEST_INT_EQ(s1.size(), xs2.size());
        TEST_MS_EQ(s1, xs2);
}

static void TEST_CTOR_CHAR_THEN_APPEND_DISABLED()
{
# if 0
    stlsoft::exception_string xs("a");

    TEST_BOOLEAN_FALSE(xs.empty());
    TEST_INT_EQ(1u, xs.size());
    TEST_MS_EQ("a", xs);

    stlsoft::exception_string xs2 = xs + "bcdefghijklmnopqrstuvwxyz";

    TEST_BOOLEAN_FALSE(xs2.empty());
    TEST_INT_EQ(26u, xs2.size());
    TEST_MS_EQ("abcdefghijklmnopqrstuvwxyz", xs2);
# endif /* 0 */
}
#endif
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */

