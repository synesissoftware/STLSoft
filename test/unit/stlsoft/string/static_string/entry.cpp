/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/static_string/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::basic_static_string`.
 *
 * Created: 4th November 2008
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * feature control
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/string/static_string.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/limits/integral_limits.hpp>

/* Standard C++ header files */
#include <iomanip>
#include <iterator>
#include <sstream>
#include <stdexcept>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    // construction

    static void TEST_CTOR_DEFAULT();
    static void TEST_CTOR_COPY();
    static void TEST_CTOR_S_POS();
    static void TEST_CTOR_S_POS_N();
    static void TEST_CTOR_CCS();
    static void TEST_CTOR_CCS_TOO_LARGE();
    static void TEST_CTOR_CCS_N();
    static void TEST_CTOR_CCS_N_TOO_LARGE();
    static void TEST_CTOR_N_CH();
    static void TEST_CTOR_N_CH_TOO_LARGE();
    static void TEST_CTOR_RANGE_TOO_LARGE();

    // `assign()`

    static void TEST_ASSIGN_CCS();
    static void TEST_ASSIGN_CCS_TOO_LARGE();
    static void TEST_ASSIGN_CCS_N();
    static void TEST_ASSIGN_CCS_N_TOO_LARGE();
    static void TEST_ASSIGN_S();
    static void TEST_ASSIGN_S_POS_N();
    static void TEST_ASSIGN_S_POS_N_OUTOFRANGE();
    static void TEST_ASSIGN_N_CH();
    static void TEST_ASSIGN_N_CH_TOO_LARGE();
    static void TEST_ASSIGN_RANGE();
    static void TEST_ASSIGN_RANGE_TOO_LARGE();
    static void TEST_OPASSIGN_CCS_TOO_LARGE();

    // `append()`

    static void TEST_APPEND_CCS();
    static void TEST_APPEND_CCS_TOO_LARGE();
    static void TEST_APPEND_CCS_N();
    static void TEST_APPEND_CCS_N_TOO_LARGE();
    static void TEST_APPEND_S();
    static void TEST_APPEND_S_TOO_LARGE();
    static void TEST_APPEND_S_POS_N();
    static void TEST_APPEND_S_POS_N_TOO_LARGE();
    static void TEST_APPEND_N_CH();
    static void TEST_APPEND_N_CH_TOO_LARGE();
    static void TEST_APPEND_RANGE();
    static void TEST_APPEND_RANGE_TOO_LARGE();
    static void TEST_OPADDASSIGN_CCS();
    static void TEST_OPADDASSIGN_CCS_TOO_LARGE();
    static void TEST_OPADDASSIGN_S();
    static void TEST_OPADDASSIGN_S_TOO_LARGE();
    static void TEST_OPADDASSIGN_CH();
    static void TEST_OPADDASSIGN_CH_TOO_LARGE();
    static void TEST_push_back();
    static void TEST_push_back_TOO_LARGE();
    static void TEST_pop_back();

    // modifiers

    static void TEST_RESERVE();
    static void TEST_RESERVE_TOO_LARGE();
    static void TEST_SWAP_MEMBER();
    static void TEST_SWAP_BY_ADL();
    static void TEST_SWAP_stlsoft_swap();
    static void TEST_SWAP_FREE();
    static void TEST_SWAP_USING_std_swap();
    static void TEST_RESIZE();
    static void TEST_RESIZE_TOO_LARGE();
    static void TEST_CLEAR();

    // attributes

    static void TEST_max_size();
    static void TEST_CAPACITY();


    // comparison

    static void TEST_compare_CHAR();
    static void TEST_compare_EMPTY();
    static void TEST_compare_EMBEDDED_NUL();
    static void TEST_compare_WCHAR();
    static void TEST_contains_EMPTY();
    static void TEST_contains_NONEMPTY();
    static void TEST_contains_SUBSTRING();
    static void TEST_starts_with_EMPTY();
    static void TEST_starts_with_ALPHABET();
    static void TEST_ends_with_EMPTY();
    static void TEST_ends_with_ALPHABET();


    // accessors

    static void TEST_at();
    static void TEST_at_EMPTY_OUT_OF_RANGE();
    static void TEST_at_NONEMPTY_OUT_OF_RANGE();
    static void TEST_COPY();
    static void TEST_SUBSTR();
    static void TEST_SUBSTR_THROW();


    // length-error attempts
#ifdef STLSOFT_CF_EXCEPTION_SUPPORT

    static void TEST_OVERLONG_CTOR();
    static void TEST_OVERLONG_RESIZE();
#endif /* STLSOFT_CF_EXCEPTION_SUPPORT */


    // search


    // traits


    // operators : insertion

    static void TEST_INSERTION_DEFAULT();
    static void TEST_INSERTION_WITH_WIDTH();
    static void TEST_INSERTION_WITH_FILL_AND_WIDTH();
    static void TEST_INSERTION_FIELD_WIDTH();


    // shims : sas

    static void TEST_STRING_ACCESS_SHIMS();
    static void TEST_CONST_ITERATORS();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.string.static_string", verbosity))
    {
        // construction

        XTESTS_RUN_CASE(TEST_CTOR_DEFAULT);
        XTESTS_RUN_CASE(TEST_CTOR_COPY);
        XTESTS_RUN_CASE(TEST_CTOR_S_POS);
        XTESTS_RUN_CASE(TEST_CTOR_S_POS_N);
        XTESTS_RUN_CASE(TEST_CTOR_CCS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_CTOR_CCS_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_CTOR_CCS_N);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_CTOR_CCS_N_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_CTOR_N_CH);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_CTOR_N_CH_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_CTOR_RANGE_TOO_LARGE, std::length_error);

        // `assign()`

        XTESTS_RUN_CASE(TEST_ASSIGN_CCS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_ASSIGN_CCS_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_ASSIGN_CCS_N);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_ASSIGN_CCS_N_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_ASSIGN_S);
        XTESTS_RUN_CASE(TEST_ASSIGN_S_POS_N);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_ASSIGN_S_POS_N_OUTOFRANGE, std::out_of_range);
        XTESTS_RUN_CASE(TEST_ASSIGN_N_CH);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_ASSIGN_N_CH_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_ASSIGN_RANGE);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_ASSIGN_RANGE_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_OPASSIGN_CCS_TOO_LARGE, std::length_error);

        // `append()`

        XTESTS_RUN_CASE(TEST_APPEND_CCS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_CCS_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_APPEND_CCS_N);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_CCS_N_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_APPEND_S);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_S_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_APPEND_S_POS_N);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_S_POS_N_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_APPEND_N_CH);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_N_CH_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_APPEND_RANGE);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_APPEND_RANGE_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_OPADDASSIGN_CCS);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_OPADDASSIGN_CCS_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_OPADDASSIGN_S);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_OPADDASSIGN_S_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_OPADDASSIGN_CH);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_OPADDASSIGN_CH_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_push_back);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_push_back_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_pop_back);

        // modifiers

        XTESTS_RUN_CASE(TEST_RESERVE);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_RESERVE_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_SWAP_MEMBER);
        XTESTS_RUN_CASE(TEST_SWAP_BY_ADL);
        XTESTS_RUN_CASE(TEST_SWAP_stlsoft_swap);
        XTESTS_RUN_CASE(TEST_SWAP_FREE);
        XTESTS_RUN_CASE(TEST_SWAP_USING_std_swap);
        XTESTS_RUN_CASE(TEST_RESIZE);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_RESIZE_TOO_LARGE, std::length_error);
        XTESTS_RUN_CASE(TEST_CLEAR);

        // attributes

        XTESTS_RUN_CASE(TEST_max_size);
        XTESTS_RUN_CASE(TEST_CAPACITY);

        // comparison

        XTESTS_RUN_CASE(TEST_compare_CHAR);
        XTESTS_RUN_CASE(TEST_compare_EMPTY);
        XTESTS_RUN_CASE(TEST_compare_EMBEDDED_NUL);
        XTESTS_RUN_CASE(TEST_compare_WCHAR);
        XTESTS_RUN_CASE(TEST_contains_EMPTY);
        XTESTS_RUN_CASE(TEST_contains_NONEMPTY);
        XTESTS_RUN_CASE(TEST_contains_SUBSTRING);
        XTESTS_RUN_CASE(TEST_starts_with_EMPTY);
        XTESTS_RUN_CASE(TEST_starts_with_ALPHABET);
        XTESTS_RUN_CASE(TEST_ends_with_EMPTY);
        XTESTS_RUN_CASE(TEST_ends_with_ALPHABET);

        // accessors

        XTESTS_RUN_CASE(TEST_at);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_at_EMPTY_OUT_OF_RANGE, std::out_of_range);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_at_NONEMPTY_OUT_OF_RANGE, std::out_of_range);
        XTESTS_RUN_CASE(TEST_COPY);
        XTESTS_RUN_CASE(TEST_SUBSTR);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_SUBSTR_THROW, std::out_of_range);


        // length-error attempts

#ifdef STLSOFT_CF_EXCEPTION_SUPPORT

        XTESTS_RUN_CASE(TEST_OVERLONG_CTOR);
        XTESTS_RUN_CASE(TEST_OVERLONG_RESIZE);
#endif /* STLSOFT_CF_EXCEPTION_SUPPORT */


        // search


        // traits


        // operators : insertion

        XTESTS_RUN_CASE(TEST_INSERTION_DEFAULT);
        XTESTS_RUN_CASE(TEST_INSERTION_WITH_WIDTH);
        XTESTS_RUN_CASE(TEST_INSERTION_WITH_FILL_AND_WIDTH);
        XTESTS_RUN_CASE(TEST_INSERTION_FIELD_WIDTH);


        // shims : sas

        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS);
        XTESTS_RUN_CASE(TEST_CONST_ITERATORS);


        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef stlsoft::basic_static_string<char, 10>          string_10_t;
    typedef stlsoft::basic_static_string<char, 30>          string_30_t;
    typedef stlsoft::basic_static_string<wchar_t, 10>       wstring_10_t;


    struct SimpleStream
    {
        std::string     contents;

        SimpleStream&
        write(
            char const*     s
        ,   std::streamsize n
        )
        {
            contents.append(s, static_cast<std::size_t>(n));

            return *this;
        }

        std::string
        str() const
        {
            return contents;
        }
    };

#if 0

    SimpleStream&
    operator <<(
        SimpleStream&       stm
    ,   char const*         s
    )
    {
        std::size_t const   len = ::strlen(s);

        stm.write(s, len);

        return stm;
    }
#endif


    static char const alphabet[] = "abcdefghijklmnopqrstuvwxyz";

    static char const alphabet2[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";


// construction

static void TEST_CTOR_DEFAULT()
{
    typedef string_10_t string_t;

    string_t    s;

    TEST_BOOLEAN_TRUE(s.empty());
    TEST_INT_EQ(0u, s.size());
    TEST_INT_GE(0u, s.capacity());
    TEST_INT_NE(0u, s.max_size());
}

static void TEST_CTOR_COPY()
{
    typedef string_10_t string_t;

    {
        string_t    s1;
        string_t    s2(s1);

        TEST_INT_EQ(s1.size(), s2.size());
        TEST_MS_EQ(s1, s2);
    }

    {
        string_t    s1("abc");
        string_t    s2(s1);

        TEST_INT_EQ(s1.size(), s2.size());
        TEST_MS_EQ(s1, s2);
    }
}

static void TEST_CTOR_S_POS()
{
    typedef string_10_t string_t;

    {
        string_t    s1;
        string_t    s2(s1, 0);

        TEST_INT_EQ(s1.size(), s2.size());
        TEST_MS_EQ(s1, s2);
    }

    {
        string_t    s1("abc");
        string_t    s2(s1, 1);

        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("bc", s2);
    }
}

static void TEST_CTOR_S_POS_N()
{
    typedef string_10_t string_t;

    {
        string_t    s1("abc");
        string_t    s2(s1, 0u, s1.size());

        TEST_INT_EQ(s1.size(), s2.size());
        TEST_MS_EQ(s1, s2);
    }

    {
        string_t    s1("abc");
        string_t    s2(s1, 1u, s1.size() - 1u);

        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("bc", s2);
    }

    // deliberately over-specify n
    {
        string_t    s1("abc");
        string_t    s2(s1, 1u, 500);

        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("bc", s2);
    }
}

static void TEST_CTOR_CCS()
{
    typedef string_10_t string_t;

    {
        string_t    s("abc");

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(3u, s.size());
        TEST_MS_EQ("abc", s);
    }

    {
        string_t    s(static_cast<char const*>(NULL));

        TEST_BOOLEAN_TRUE(s.empty());
        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(0u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
    }
}

static void TEST_CTOR_CCS_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(alphabet);
}

static void TEST_CTOR_CCS_N()
{
    typedef string_30_t string_t;

    {
        string_t    s(alphabet, 3);

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(3u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
    }

    {
        string_t    s(static_cast<char const*>(NULL), size_t(0));

        TEST_BOOLEAN_TRUE(s.empty());
        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(0u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
    }
}

static void TEST_CTOR_CCS_N_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 11);
}

static void TEST_CTOR_N_CH()
{
    typedef string_10_t string_t;

    {
        string_t    s(0, '~');

        TEST_BOOLEAN_TRUE(s.empty());
        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(0u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
    }

    {
        string_t    s(8, '~');

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(8u, s.size());
        TEST_INT_GE(8u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
#if 0
        TEST_CHAR_EQ('~', s.front());
        TEST_CHAR_EQ('~', s.back());

        string_t const& cs = s;

        TEST_CHAR_EQ('~', cs.front());
        TEST_CHAR_EQ('~', cs.back());
#endif
    }

    {
        string_t    s(9, '~');

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(9u, s.size());
        TEST_INT_GE(9u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
#if 0
        TEST_CHAR_EQ('~', s.front());
        TEST_CHAR_EQ('~', s.back());

        string_t const& cs = s;

        TEST_CHAR_EQ('~', cs.front());
        TEST_CHAR_EQ('~', cs.back());
#endif
    }

    {
        string_t    s(10, '~');

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(10u, s.size());
        TEST_INT_GE(10u, s.capacity());
        TEST_INT_NE(0u, s.max_size());
#if 0
        TEST_CHAR_EQ('~', s.front());
        TEST_CHAR_EQ('~', s.back());

        string_t const& cs = s;

        TEST_CHAR_EQ('~', cs.front());
        TEST_CHAR_EQ('~', cs.back());
#endif
    }
}

static void TEST_CTOR_N_CH_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(11, '~');
}

static void TEST_CTOR_RANGE_TOO_LARGE()
{
    typedef string_30_t  string_t;

    string_t s2(&alphabet2[0], &alphabet2[0] + STLSOFT_NUM_ELEMENTS(alphabet2) -1);
}


// `assign()`

static void TEST_ASSIGN_CCS()
{
    typedef string_10_t string_t;

    {
        char const* const   s1 = "";
        string_t            s2;

        s2.assign(s1);

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const* const   s1 = NULL;
        string_t            s2;

        s2.assign(s1);

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const* const   s1 = "abc";
        string_t            s2;

        s2.assign(s1);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_ASSIGN_CCS_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.assign(alphabet);
}

static void TEST_ASSIGN_CCS_N()
{
    typedef string_10_t string_t;

    {
        char const* const   s1 = "";
        string_t            s2;

        s2.assign(s1, size_t(0));

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const* const   s1 = NULL;
        string_t            s2;

        s2.assign(s1, size_t(0));

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const* const   s1 = "abc";
        string_t            s2;

        s2.assign(s1, 2);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("ab", s2);
    }
}

static void TEST_ASSIGN_CCS_N_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.assign(alphabet, 11);
}

static void TEST_ASSIGN_S()
{
    typedef string_10_t string_t;

    {
        string_t const  s1;
        string_t        s2;

        s2.assign(s1);

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        string_t const  s1("abc");
        string_t        s2;

        s2.assign(s1);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }

    {
        string_t const  s1("abc");
        string_t        s2;

        s2.assign(s1);
        s2.assign(s2);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }

}

static void TEST_ASSIGN_S_POS_N()
{
    typedef string_10_t string_t;

    {
        string_t const  s1;
        string_t        s2;

        s2.assign(s1, size_t(0), size_t(0));

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        string_t const  s1("abc");
        string_t        s2;

        s2.assign(s1, 1, 2);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("bc", s2);
    }

    {
        string_t const  s1("abc");
        string_t        s2;

        s2.assign(s1, 1, 200);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(2u, s2.size());
        TEST_MS_EQ("bc", s2);
    }
}

static void TEST_ASSIGN_S_POS_N_OUTOFRANGE()
{
    typedef string_10_t string_t;

    string_t const  s1("abc");
    string_t        s2;

    s2.assign(s1, 4, 0);
}

static void TEST_ASSIGN_N_CH()
{
    typedef string_10_t string_t;

    {
        char const      ch1 =   '\0';
        string_t        s2;

        s2.assign(0, ch1);

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const      ch1 =   'x';
        string_t        s2;

        s2.assign(0, ch1);

        TEST_BOOLEAN_TRUE(s2.empty());
        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);
    }

    {
        char const      ch1 =   'x';
        string_t        s2;

        s2.assign(3, ch1);

        TEST_BOOLEAN_FALSE(s2.empty());
        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("xxx", s2);
    }
}

static void TEST_ASSIGN_N_CH_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.assign(11, 'x');
}

static void TEST_ASSIGN_RANGE()
{
    typedef string_30_t string_t;

    {
        string_t s;

        s.assign(&alphabet[0], &alphabet[0] + 0);

        TEST_BOOLEAN_TRUE(s.empty());
        TEST_INT_EQ(0u, s.size());
        TEST_MS_EQ("", s);
    }

    {
        string_t s;

        s.assign(&alphabet[0], &alphabet[0] + STLSOFT_NUM_ELEMENTS(alphabet) -1);

        TEST_BOOLEAN_FALSE(s.empty());
        TEST_INT_EQ(26u, s.size());
        TEST_MS_EQ("abcdefghijklmnopqrstuvwxyz", s);
    }
}

static void TEST_ASSIGN_RANGE_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.assign(&alphabet2[0], &alphabet2[0] + STLSOFT_NUM_ELEMENTS(alphabet2) -1);
}

static void TEST_OPASSIGN_CCS_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s = alphabet;
}




// `append()`

static void TEST_APPEND_CCS()
{
    typedef string_10_t string_t;

    string_t s("abc");

    TEST_INT_EQ(3u, s.size());
    TEST_MS_EQ("abc", s);

    s.append(alphabet + 19);

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("abctuvwxyz", s);
}

static void TEST_APPEND_CCS_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s("abc");

    s.append(alphabet + 3);
}

static void TEST_APPEND_CCS_N()
{
    typedef string_10_t string_t;

    string_t s("abc");

    TEST_INT_EQ(3u, s.size());
    TEST_MS_EQ("abc", s);

    s.append(alphabet + 3, 7);

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("abcdefghij", s);
}

static void TEST_APPEND_CCS_N_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s("abc");

    s.append(alphabet + 3, 8);
}

static void TEST_APPEND_S()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 2);

    TEST_INT_EQ(8u, s1.size());
    TEST_MS_EQ("abcdefgh", s1);

    s1.append(s2);

    TEST_INT_EQ(10u, s1.size());
    TEST_MS_EQ("abcdefghij", s1);
}

static void TEST_APPEND_S_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 8);

    s1.append(s2);
}

static void TEST_APPEND_S_POS_N()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 8);

    TEST_INT_EQ(8u, s1.size());
    TEST_MS_EQ("abcdefgh", s1);

    s1.append(s2, 0, 2);

    TEST_INT_EQ(10u, s1.size());
    TEST_MS_EQ("abcdefghij", s1);
}

static void TEST_APPEND_S_POS_N_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 8);

    s1.append(s2, 0, 3);
}

static void TEST_APPEND_N_CH()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 9);

    TEST_INT_EQ(9u, s.size());
    TEST_MS_EQ("abcdefghi", s);

    s.append(1, 'j');

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("abcdefghij", s);
}

static void TEST_APPEND_N_CH_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 10);

    s.append(1, 'k');
}

static void TEST_APPEND_RANGE()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 8);

    TEST_INT_EQ(8u, s.size());
    TEST_MS_EQ("abcdefgh", s);

    s.append(alphabet + 8, alphabet + 10);

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("abcdefghij", s);
}

static void TEST_APPEND_RANGE_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 8);

    s.append(alphabet + 8, alphabet + 11);
}

static void TEST_OPADDASSIGN_CCS()
{
    typedef string_10_t string_t;

    string_t s("abc");

    TEST_INT_EQ(3u, s.size());
    TEST_MS_EQ("abc", s);

    s += alphabet + 19;

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("abctuvwxyz", s);
}

static void TEST_OPADDASSIGN_CCS_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s("abc");

    s += alphabet + 3;
}

static void TEST_OPADDASSIGN_S()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 2);

    TEST_INT_EQ(8u, s1.size());
    TEST_MS_EQ("abcdefgh", s1);

    s1 += s2;

    TEST_INT_EQ(10u, s1.size());
    TEST_MS_EQ("abcdefghij", s1);
}

static void TEST_OPADDASSIGN_S_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t        s1(alphabet, 8);
    string_t const  s2(alphabet + 8, 3);

    s1 += s2;
}

static void TEST_OPADDASSIGN_CH()
{
    typedef string_10_t string_t;

    string_t s(9, '~');

    TEST_INT_EQ(9u, s.size());
    TEST_MS_EQ("~~~~~~~~~", s);

    s += '+';

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("~~~~~~~~~+", s);
}

static void TEST_OPADDASSIGN_CH_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(10, '~');

    s += '+';
}

static void TEST_push_back()
{
    typedef string_10_t string_t;

    string_t s(8, '~');

    s.push_back('+');
    s.push_back('+');

    TEST_INT_EQ(10u, s.size());
    TEST_MS_EQ("~~~~~~~~++", s);
}

static void TEST_push_back_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s(10, '~');

    s.push_back('+');
}

static void TEST_pop_back()
{
    typedef string_10_t string_t;

    string_t s(alphabet, 10);

    TEST_MS_EQ("abcdefghij", s);

    s.pop_back();

    TEST_MS_EQ("abcdefghi", s);

    s.pop_back();
    s.pop_back();
    s.pop_back();

    TEST_INT_EQ(6u, s.size());
    TEST_MS_EQ("abcdef", s);

    s.pop_back();
    s.pop_back();
    s.pop_back();
    s.pop_back();

    TEST_MS_EQ("ab", s);

    s.pop_back();

    TEST_INT_EQ(1u, s.size());
    TEST_MS_EQ("a", s);

    s.pop_back();

    TEST_INT_EQ(0u, s.size());
    TEST_MS_EQ("", s);

    s.pop_back();

    TEST_INT_EQ(0u, s.size());
    TEST_MS_EQ("", s);
}


// modifiers

static void TEST_RESERVE()
{
    typedef string_10_t string_t;

    {
        string_t s;

        s.reserve(0);

        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(0u, s.capacity());
        TEST_MS_EQ("", s);

        s.reserve(1);

        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(1u, s.capacity());
        TEST_MS_EQ("", s);

        s.reserve(2);

        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(2u, s.capacity());
        TEST_MS_EQ("", s);

        s.reserve(8);

        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(8u, s.capacity());
        TEST_MS_EQ("", s);

        s.reserve(10);

        TEST_INT_EQ(0u, s.size());
        TEST_INT_GE(10u, s.capacity());
        TEST_MS_EQ("", s);
    }

    {
        string_t s("abc");

        s.reserve(0);

        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(0u, s.capacity());
        TEST_MS_EQ("abc", s);

        s.reserve(1);

        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(1u, s.capacity());
        TEST_MS_EQ("abc", s);

        s.reserve(2);

        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(2u, s.capacity());
        TEST_MS_EQ("abc", s);

        s.reserve(8);

        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(8u, s.capacity());
        TEST_MS_EQ("abc", s);

        s.reserve(10);

        TEST_INT_EQ(3u, s.size());
        TEST_INT_GE(10u, s.capacity());
        TEST_MS_EQ("abc", s);
    }
}

static void TEST_RESERVE_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.reserve(11);
}

static void TEST_SWAP_MEMBER()
{
    typedef string_10_t string_t;

    {
        string_t s1;
        string_t s2;

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());

        s1.swap(s2);

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());
    }

    {
        string_t    s1("abc");
        string_t    s2;

        TEST_INT_EQ(3u, s1.size());
        TEST_MS_EQ("abc", s1);

        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);

        s1.swap(s2);

        TEST_INT_EQ(0u, s1.size());
        TEST_MS_EQ("", s1);

        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_SWAP_BY_ADL()
{
    typedef string_10_t string_t;

    {
        string_t s1;
        string_t s2;

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());

        swap(s2, s1);

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());
    }

    {
        string_t    s1("abc");
        string_t    s2;

        TEST_INT_EQ(3u, s1.size());
        TEST_MS_EQ("abc", s1);

        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);

        swap(s1, s2);

        TEST_INT_EQ(0u, s1.size());
        TEST_MS_EQ("", s1);

        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_SWAP_stlsoft_swap()
{
    typedef string_10_t string_t;

    {
        string_t s1;
        string_t s2;

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());

        stlsoft::swap(s2, s1);

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());
    }

    {
        string_t    s1("abc");
        string_t    s2;

        TEST_INT_EQ(3u, s1.size());
        TEST_MS_EQ("abc", s1);

        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);

        stlsoft::swap(s1, s2);

        TEST_INT_EQ(0u, s1.size());
        TEST_MS_EQ("", s1);

        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_SWAP_FREE()
{
    typedef string_10_t string_t;

    {
        string_t s1;
        string_t s2;

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());

        swap(s1, s2);

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());
    }

    {
        string_t    s1("abc");
        string_t    s2;

        TEST_INT_EQ(3u, s1.size());
        TEST_MS_EQ("abc", s1);

        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);

        swap(s1, s2);

        TEST_INT_EQ(0u, s1.size());
        TEST_MS_EQ("", s1);

        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_SWAP_USING_std_swap()
{
    using std::swap;

    typedef string_10_t string_t;

    {
        string_t s1;
        string_t s2;

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());

        swap(s1, s2);

        TEST_BOOLEAN_TRUE(s1.empty());
        TEST_BOOLEAN_TRUE(s2.empty());
    }

    {
        string_t s1("abc");
        string_t s2;

        TEST_INT_EQ(3u, s1.size());
        TEST_MS_EQ("abc", s1);

        TEST_INT_EQ(0u, s2.size());
        TEST_MS_EQ("", s2);

        swap(s1, s2);

        TEST_INT_EQ(0u, s1.size());
        TEST_MS_EQ("", s1);

        TEST_INT_EQ(3u, s2.size());
        TEST_MS_EQ("abc", s2);
    }
}

static void TEST_RESIZE()
{
    typedef string_10_t string_t;

    {
        string_t s;

        TEST_INT_EQ(0u, s.size());

        s.resize(1, '~');

        TEST_INT_EQ(1u, s.size());
        TEST_MS_EQ("~", s);

        s.resize(1, '~');

        TEST_INT_EQ(1u, s.size());
        TEST_MS_EQ("~", s);

        s.resize(8, '~');

        TEST_INT_EQ(8u, s.size());
        TEST_MS_EQ("~~~~~~~~", s);
    }

    {
        string_t s("abc");

        TEST_INT_EQ(3u, s.size());

        s.clear();

        TEST_INT_EQ(0u, s.size());
    }

    {
        string_t s("abcdefghij");

        TEST_INT_EQ(10u, s.size());

        s.clear();

        TEST_INT_EQ(0u, s.size());
    }
}

static void TEST_RESIZE_TOO_LARGE()
{
    typedef string_10_t string_t;

    string_t s("abcdefghij");

    s.resize(11);
}

static void TEST_CLEAR()
{
    typedef string_10_t string_t;

    {
        string_t s;

        TEST_INT_EQ(0u, s.size());

        s.clear();

        TEST_INT_EQ(0u, s.size());
    }

    {
        string_t s("abc");

        TEST_INT_EQ(3u, s.size());

        s.clear();

        TEST_INT_EQ(0u, s.size());
    }
}


// attributes


static void TEST_max_size()
{
    {
        typedef string_10_t string_t;

        TEST_INT_EQ(10u, string_t::max_size());
    }

    {
        typedef string_30_t string_t;

        TEST_INT_EQ(30u, string_t::max_size());
    }
}

static void TEST_CAPACITY()
{
    {
        typedef string_10_t string_t;

        string_t s;

        TEST_INT_EQ(10u, s.capacity());
    }

    {
        typedef string_30_t string_t;

        string_t s;

        TEST_INT_EQ(30u, s.capacity());
    }
}




// comparison

static void TEST_compare_CHAR()
{
    typedef string_10_t string_t;

    string_t const  abc("abc");
    string_t const  abd("abd");
    unsigned char const below_u[] = { 0x01, 0 };
    unsigned char const above_u[] = { 0xFF, 0 };
    char const* const   below = reinterpret_cast<char const*>(below_u);
    char const* const   above = reinterpret_cast<char const*>(above_u);

    TEST_INT_EQ(0, abc.compare(string_t("abc")));
    TEST_INT_EQ(0, abc.compare("abc"));
    TEST_INT_LT(0, abc.compare(abd));
    TEST_INT_LT(0, abc.compare("abd"));
    TEST_INT_GT(0, abd.compare(abc));
    TEST_INT_GT(0, abd.compare("abc"));
    TEST_INT_LT(0, string_t(below).compare(above));
}

static void TEST_compare_EMPTY()
{
    typedef string_10_t string_t;

    string_t const  empty;
    string_t const  empty2;
    string_t const  a("a");

    TEST_INT_EQ(0, empty.compare(empty2));
    TEST_INT_EQ(0, empty.compare(""));
    TEST_INT_LT(0, empty.compare(a));
    TEST_INT_LT(0, empty.compare("a"));
    TEST_INT_GT(0, a.compare(empty));
    TEST_INT_GT(0, a.compare(""));
}

static void TEST_compare_EMBEDDED_NUL()
{
    typedef string_10_t string_t;

    char const      src_x[] = { 'a', '\0', 'x' };
    char const      src_y[] = { 'a', '\0', 'y' };
    char const      src_b[] = { 'b', '\0', 'x' };
    string_t const  s_ax(src_x, 3);
    string_t const  s_ay(src_y, 3);
    string_t const  s_bx(src_b, 3);
    string_t const  s_ax2(src_x, 3);

    TEST_INT_EQ(3u, s_ax.size());
    TEST_INT_EQ(int('a'), int(s_ax.data()[0]));
    TEST_INT_EQ(0, int(s_ax.data()[1]));
    TEST_INT_EQ(int('x'), int(s_ax.data()[2]));
    TEST_INT_EQ(0, s_ax.compare(s_ax2));
    TEST_INT_LT(0, s_ax.compare("ax"));
    TEST_INT_LT(0, s_ax.compare(s_ay));
    TEST_INT_GT(0, s_bx.compare(s_ax));
    TEST_INT_LT(0, string_t("a").compare(s_ax));
}

static void TEST_compare_WCHAR()
{
    typedef wstring_10_t string_t;

    string_t const  abc(L"abc");
    string_t const  abd(L"abd");
    string_t const  empty;
    wchar_t const   src_x[] = { L'a', L'\0', L'x' };
    wchar_t const   src_y[] = { L'a', L'\0', L'y' };
    string_t const  w_ax(src_x, 3);
    string_t const  w_ay(src_y, 3);

    TEST_INT_EQ(0, abc.compare(string_t(L"abc")));
    TEST_INT_LT(0, abc.compare(abd));
    TEST_INT_GT(0, abd.compare(abc));
    TEST_INT_EQ(0, empty.compare(string_t()));
    TEST_INT_EQ(0, empty.compare(L""));
    TEST_INT_LT(0, empty.compare(abc));
    TEST_INT_EQ(3u, w_ax.size());
    TEST_INT_EQ(int(L'a'), int(w_ax.data()[0]));
    TEST_INT_EQ(0, int(w_ax.data()[1]));
    TEST_INT_EQ(int(L'x'), int(w_ax.data()[2]));
    TEST_INT_LT(0, w_ax.compare(L"ax"));
    TEST_INT_LT(0, w_ax.compare(w_ay));
}

static void TEST_contains_EMPTY()
{
    typedef string_30_t string_t;

    string_t const s;

    {
        TEST_BOOLEAN_TRUE(s.contains(""));
        TEST_BOOLEAN_FALSE(s.contains("a"));
        TEST_BOOLEAN_FALSE(s.contains("b"));
        TEST_BOOLEAN_FALSE(s.contains("c"));
        TEST_BOOLEAN_FALSE(s.contains("d"));
        TEST_BOOLEAN_FALSE(s.contains("e"));
        TEST_BOOLEAN_FALSE(s.contains("i"));
        TEST_BOOLEAN_FALSE(s.contains("o"));
        TEST_BOOLEAN_FALSE(s.contains("u"));
        TEST_BOOLEAN_FALSE(s.contains("x"));
        TEST_BOOLEAN_FALSE(s.contains("y"));
        TEST_BOOLEAN_FALSE(s.contains("z"));

        TEST_BOOLEAN_FALSE(s.contains("ab"));
        TEST_BOOLEAN_FALSE(s.contains("abc"));
        TEST_BOOLEAN_FALSE(s.contains("abcd"));
        TEST_BOOLEAN_FALSE(s.contains("abcde"));

        TEST_BOOLEAN_FALSE(s.contains("aa"));
        TEST_BOOLEAN_FALSE(s.contains("bcde"));
        TEST_BOOLEAN_FALSE(s.contains("acde"));
        TEST_BOOLEAN_FALSE(s.contains("abde"));
        TEST_BOOLEAN_FALSE(s.contains("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.contains(string_t("")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("a")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("b")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("c")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("d")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("e")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("i")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("o")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("u")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("x")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("y")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("z")));

        TEST_BOOLEAN_FALSE(s.contains(string_t("ab")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abc")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abcd")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abcde")));

        TEST_BOOLEAN_FALSE(s.contains(string_t("aa")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abce")));
    }

    {
        TEST_BOOLEAN_FALSE(s.contains('a'));
        TEST_BOOLEAN_FALSE(s.contains('b'));
        TEST_BOOLEAN_FALSE(s.contains('c'));
        TEST_BOOLEAN_FALSE(s.contains('d'));
        TEST_BOOLEAN_FALSE(s.contains('e'));
        TEST_BOOLEAN_FALSE(s.contains('i'));
        TEST_BOOLEAN_FALSE(s.contains('o'));
        TEST_BOOLEAN_FALSE(s.contains('u'));
        TEST_BOOLEAN_FALSE(s.contains('x'));
        TEST_BOOLEAN_FALSE(s.contains('y'));
        TEST_BOOLEAN_FALSE(s.contains('z'));
    }
}

static void TEST_contains_NONEMPTY()
{
    typedef string_30_t string_t;

    string_t const s(alphabet);

    {
        TEST_BOOLEAN_TRUE(s.contains(""));
        TEST_BOOLEAN_TRUE(s.contains("a"));
        TEST_BOOLEAN_TRUE(s.contains("b"));
        TEST_BOOLEAN_TRUE(s.contains("c"));
        TEST_BOOLEAN_TRUE(s.contains("d"));
        TEST_BOOLEAN_TRUE(s.contains("e"));
        TEST_BOOLEAN_TRUE(s.contains("i"));
        TEST_BOOLEAN_TRUE(s.contains("o"));
        TEST_BOOLEAN_TRUE(s.contains("u"));
        TEST_BOOLEAN_TRUE(s.contains("x"));
        TEST_BOOLEAN_TRUE(s.contains("y"));
        TEST_BOOLEAN_TRUE(s.contains("z"));

        TEST_BOOLEAN_TRUE(s.contains("ab"));
        TEST_BOOLEAN_TRUE(s.contains("abc"));
        TEST_BOOLEAN_TRUE(s.contains("abcd"));
        TEST_BOOLEAN_TRUE(s.contains("abcde"));

        TEST_BOOLEAN_FALSE(s.contains("aa"));
        TEST_BOOLEAN_TRUE(s.contains("bcde"));
        TEST_BOOLEAN_FALSE(s.contains("acde"));
        TEST_BOOLEAN_FALSE(s.contains("abde"));
        TEST_BOOLEAN_FALSE(s.contains("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.contains(string_t("")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("a")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("b")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("c")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("d")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("e")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("i")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("o")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("u")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("x")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("y")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("z")));

        TEST_BOOLEAN_TRUE(s.contains(string_t("ab")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("abc")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("abcd")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("abcde")));

        TEST_BOOLEAN_FALSE(s.contains(string_t("aa")));
        TEST_BOOLEAN_TRUE(s.contains(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.contains(string_t("abce")));
    }

    {
        TEST_BOOLEAN_TRUE(s.contains('a'));
        TEST_BOOLEAN_TRUE(s.contains('b'));
        TEST_BOOLEAN_TRUE(s.contains('c'));
        TEST_BOOLEAN_TRUE(s.contains('d'));
        TEST_BOOLEAN_TRUE(s.contains('e'));
        TEST_BOOLEAN_TRUE(s.contains('i'));
        TEST_BOOLEAN_TRUE(s.contains('o'));
        TEST_BOOLEAN_TRUE(s.contains('u'));
        TEST_BOOLEAN_TRUE(s.contains('x'));
        TEST_BOOLEAN_TRUE(s.contains('y'));
        TEST_BOOLEAN_TRUE(s.contains('z'));

        TEST_BOOLEAN_FALSE(s.contains(' '));
        TEST_BOOLEAN_FALSE(s.contains('*'));
    }
}

static void TEST_contains_SUBSTRING()
{
    typedef string_30_t string_t;

    {
        string_t const s("abdabeabcab");

        {
            TEST_BOOLEAN_TRUE(s.contains("abc"));
        }
    }

    {
        string_t const s("abdabeabfab");

        {
            TEST_BOOLEAN_FALSE(s.contains("abc"));
        }
    }

    {
        string_t const s("aaaaaaaaaaaaaaaaaaaaaaaaaaab");

        {
            TEST_BOOLEAN_TRUE(s.contains("ab"));
            TEST_BOOLEAN_FALSE(s.contains("ac"));
        }
    }
}

static void TEST_starts_with_EMPTY()
{
    typedef string_30_t string_t;

    string_t const s;

    {
        TEST_BOOLEAN_TRUE(s.starts_with(""));
        TEST_BOOLEAN_FALSE(s.starts_with("a"));
        TEST_BOOLEAN_FALSE(s.starts_with("b"));
        TEST_BOOLEAN_FALSE(s.starts_with("c"));
        TEST_BOOLEAN_FALSE(s.starts_with("d"));
        TEST_BOOLEAN_FALSE(s.starts_with("e"));
        TEST_BOOLEAN_FALSE(s.starts_with("i"));
        TEST_BOOLEAN_FALSE(s.starts_with("o"));
        TEST_BOOLEAN_FALSE(s.starts_with("u"));
        TEST_BOOLEAN_FALSE(s.starts_with("x"));
        TEST_BOOLEAN_FALSE(s.starts_with("y"));
        TEST_BOOLEAN_FALSE(s.starts_with("z"));

        TEST_BOOLEAN_FALSE(s.starts_with("ab"));
        TEST_BOOLEAN_FALSE(s.starts_with("abc"));
        TEST_BOOLEAN_FALSE(s.starts_with("abcd"));
        TEST_BOOLEAN_FALSE(s.starts_with("abcde"));

        TEST_BOOLEAN_FALSE(s.starts_with("aa"));
        TEST_BOOLEAN_FALSE(s.starts_with("bcde"));
        TEST_BOOLEAN_FALSE(s.starts_with("acde"));
        TEST_BOOLEAN_FALSE(s.starts_with("abde"));
        TEST_BOOLEAN_FALSE(s.starts_with("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("a")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("b")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("c")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("d")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("e")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("i")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("o")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("u")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("x")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("y")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("z")));

        TEST_BOOLEAN_FALSE(s.starts_with(string_t("ab")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abc")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abcd")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abcde")));

        TEST_BOOLEAN_FALSE(s.starts_with(string_t("aa")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abce")));
    }

    {
        TEST_BOOLEAN_FALSE(s.starts_with('a'));
        TEST_BOOLEAN_FALSE(s.starts_with('b'));
        TEST_BOOLEAN_FALSE(s.starts_with('c'));
        TEST_BOOLEAN_FALSE(s.starts_with('d'));
        TEST_BOOLEAN_FALSE(s.starts_with('e'));
        TEST_BOOLEAN_FALSE(s.starts_with('i'));
        TEST_BOOLEAN_FALSE(s.starts_with('o'));
        TEST_BOOLEAN_FALSE(s.starts_with('u'));
        TEST_BOOLEAN_FALSE(s.starts_with('x'));
        TEST_BOOLEAN_FALSE(s.starts_with('y'));
        TEST_BOOLEAN_FALSE(s.starts_with('z'));
    }
}

static void TEST_starts_with_ALPHABET()
{
    typedef string_30_t string_t;

    string_t const s(alphabet);

    {
        TEST_BOOLEAN_TRUE(s.starts_with(""));
        TEST_BOOLEAN_TRUE(s.starts_with("a"));
        TEST_BOOLEAN_FALSE(s.starts_with("b"));
        TEST_BOOLEAN_FALSE(s.starts_with("c"));
        TEST_BOOLEAN_FALSE(s.starts_with("d"));
        TEST_BOOLEAN_FALSE(s.starts_with("e"));
        TEST_BOOLEAN_FALSE(s.starts_with("i"));
        TEST_BOOLEAN_FALSE(s.starts_with("o"));
        TEST_BOOLEAN_FALSE(s.starts_with("u"));
        TEST_BOOLEAN_FALSE(s.starts_with("x"));
        TEST_BOOLEAN_FALSE(s.starts_with("y"));
        TEST_BOOLEAN_FALSE(s.starts_with("z"));

        TEST_BOOLEAN_TRUE(s.starts_with("ab"));
        TEST_BOOLEAN_TRUE(s.starts_with("abc"));
        TEST_BOOLEAN_TRUE(s.starts_with("abcd"));
        TEST_BOOLEAN_TRUE(s.starts_with("abcde"));

        TEST_BOOLEAN_FALSE(s.starts_with("aa"));
        TEST_BOOLEAN_FALSE(s.starts_with("bcde"));
        TEST_BOOLEAN_FALSE(s.starts_with("acde"));
        TEST_BOOLEAN_FALSE(s.starts_with("abde"));
        TEST_BOOLEAN_FALSE(s.starts_with("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("")));
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("a")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("b")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("c")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("d")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("e")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("i")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("o")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("u")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("x")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("y")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("z")));

        TEST_BOOLEAN_TRUE(s.starts_with(string_t("ab")));
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("abc")));
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("abcd")));
        TEST_BOOLEAN_TRUE(s.starts_with(string_t("abcde")));

        TEST_BOOLEAN_FALSE(s.starts_with(string_t("aa")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.starts_with(string_t("abce")));
    }

    {
        TEST_BOOLEAN_TRUE(s.starts_with('a'));
        TEST_BOOLEAN_FALSE(s.starts_with('b'));
        TEST_BOOLEAN_FALSE(s.starts_with('c'));
        TEST_BOOLEAN_FALSE(s.starts_with('d'));
        TEST_BOOLEAN_FALSE(s.starts_with('e'));
        TEST_BOOLEAN_FALSE(s.starts_with('i'));
        TEST_BOOLEAN_FALSE(s.starts_with('o'));
        TEST_BOOLEAN_FALSE(s.starts_with('u'));
        TEST_BOOLEAN_FALSE(s.starts_with('x'));
        TEST_BOOLEAN_FALSE(s.starts_with('y'));
        TEST_BOOLEAN_FALSE(s.starts_with('z'));
    }
}

static void TEST_ends_with_EMPTY()
{
    typedef string_30_t string_t;

    string_t const s;

    {
        TEST_BOOLEAN_TRUE(s.ends_with(""));
        TEST_BOOLEAN_FALSE(s.ends_with("a"));
        TEST_BOOLEAN_FALSE(s.ends_with("b"));
        TEST_BOOLEAN_FALSE(s.ends_with("c"));
        TEST_BOOLEAN_FALSE(s.ends_with("d"));
        TEST_BOOLEAN_FALSE(s.ends_with("e"));
        TEST_BOOLEAN_FALSE(s.ends_with("i"));
        TEST_BOOLEAN_FALSE(s.ends_with("o"));
        TEST_BOOLEAN_FALSE(s.ends_with("u"));
        TEST_BOOLEAN_FALSE(s.ends_with("x"));
        TEST_BOOLEAN_FALSE(s.ends_with("y"));
        TEST_BOOLEAN_FALSE(s.ends_with("z"));

        TEST_BOOLEAN_FALSE(s.ends_with("yz"));
        TEST_BOOLEAN_FALSE(s.ends_with("xyz"));
        TEST_BOOLEAN_FALSE(s.ends_with("wxyz"));
        TEST_BOOLEAN_FALSE(s.ends_with("vwxyz"));

        TEST_BOOLEAN_FALSE(s.ends_with("aa"));
        TEST_BOOLEAN_FALSE(s.ends_with("bcde"));
        TEST_BOOLEAN_FALSE(s.ends_with("acde"));
        TEST_BOOLEAN_FALSE(s.ends_with("abde"));
        TEST_BOOLEAN_FALSE(s.ends_with("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("a")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("b")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("c")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("d")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("e")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("i")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("o")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("u")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("x")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("y")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("z")));

        TEST_BOOLEAN_FALSE(s.ends_with(string_t("yz")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("xyz")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("wxyz")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("vwxyz")));

        TEST_BOOLEAN_FALSE(s.ends_with(string_t("aa")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("abce")));
    }


    {
        TEST_BOOLEAN_FALSE(s.ends_with('a'));
        TEST_BOOLEAN_FALSE(s.ends_with('b'));
        TEST_BOOLEAN_FALSE(s.ends_with('c'));
        TEST_BOOLEAN_FALSE(s.ends_with('d'));
        TEST_BOOLEAN_FALSE(s.ends_with('e'));
        TEST_BOOLEAN_FALSE(s.ends_with('i'));
        TEST_BOOLEAN_FALSE(s.ends_with('o'));
        TEST_BOOLEAN_FALSE(s.ends_with('u'));
        TEST_BOOLEAN_FALSE(s.ends_with('x'));
        TEST_BOOLEAN_FALSE(s.ends_with('y'));
        TEST_BOOLEAN_FALSE(s.ends_with('z'));
    }
}

static void TEST_ends_with_ALPHABET()
{
    typedef string_30_t string_t;

    string_t const s(alphabet);

    {
        TEST_BOOLEAN_TRUE(s.ends_with(""));
        TEST_BOOLEAN_FALSE(s.ends_with("a"));
        TEST_BOOLEAN_FALSE(s.ends_with("b"));
        TEST_BOOLEAN_FALSE(s.ends_with("c"));
        TEST_BOOLEAN_FALSE(s.ends_with("d"));
        TEST_BOOLEAN_FALSE(s.ends_with("e"));
        TEST_BOOLEAN_FALSE(s.ends_with("i"));
        TEST_BOOLEAN_FALSE(s.ends_with("o"));
        TEST_BOOLEAN_FALSE(s.ends_with("u"));
        TEST_BOOLEAN_FALSE(s.ends_with("x"));
        TEST_BOOLEAN_FALSE(s.ends_with("y"));
        TEST_BOOLEAN_TRUE(s.ends_with("z"));

        TEST_BOOLEAN_TRUE(s.ends_with("yz"));
        TEST_BOOLEAN_TRUE(s.ends_with("xyz"));
        TEST_BOOLEAN_TRUE(s.ends_with("wxyz"));
        TEST_BOOLEAN_TRUE(s.ends_with("vwxyz"));

        TEST_BOOLEAN_FALSE(s.ends_with("aa"));
        TEST_BOOLEAN_FALSE(s.ends_with("bcde"));
        TEST_BOOLEAN_FALSE(s.ends_with("acde"));
        TEST_BOOLEAN_FALSE(s.ends_with("abde"));
        TEST_BOOLEAN_FALSE(s.ends_with("abce"));
    }

    {
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("a")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("b")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("c")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("d")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("e")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("i")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("o")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("u")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("x")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("y")));
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("z")));

        TEST_BOOLEAN_TRUE(s.ends_with(string_t("yz")));
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("xyz")));
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("wxyz")));
        TEST_BOOLEAN_TRUE(s.ends_with(string_t("vwxyz")));

        TEST_BOOLEAN_FALSE(s.ends_with(string_t("aa")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("bcde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("acde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("abde")));
        TEST_BOOLEAN_FALSE(s.ends_with(string_t("abce")));
    }


    {
        TEST_BOOLEAN_FALSE(s.ends_with('a'));
        TEST_BOOLEAN_FALSE(s.ends_with('b'));
        TEST_BOOLEAN_FALSE(s.ends_with('c'));
        TEST_BOOLEAN_FALSE(s.ends_with('d'));
        TEST_BOOLEAN_FALSE(s.ends_with('e'));
        TEST_BOOLEAN_FALSE(s.ends_with('i'));
        TEST_BOOLEAN_FALSE(s.ends_with('o'));
        TEST_BOOLEAN_FALSE(s.ends_with('u'));
        TEST_BOOLEAN_FALSE(s.ends_with('x'));
        TEST_BOOLEAN_FALSE(s.ends_with('y'));
        TEST_BOOLEAN_TRUE(s.ends_with('z'));
    }
}


// accessors

static void TEST_at()
{
    typedef string_10_t string_t;

    {
        string_t s("abc");

        TEST_CHAR_EQ('a', s.at(0u));
        TEST_CHAR_EQ('b', s.at(1u));
        TEST_CHAR_EQ('c', s.at(2u));
    }

    {
        string_t const s("abc");

        TEST_CHAR_EQ('a', s.at(0u));
        TEST_CHAR_EQ('b', s.at(1u));
        TEST_CHAR_EQ('c', s.at(2u));
    }

    {
        string_t const s;

        s.at(0u);
    }

    {
        string_t const s("abc");

        s.at(3u);
    }
}

static void TEST_at_EMPTY_OUT_OF_RANGE()
{
    typedef string_10_t string_t;

    string_t s;

    s.at(0u);
}

static void TEST_at_NONEMPTY_OUT_OF_RANGE()
{
    typedef string_10_t string_t;

    string_t const s("abc");

    s.at(4u);
}

static void TEST_COPY()
{
    typedef stlsoft::basic_static_string<char, 26> string_t;

    string_t const s_alphabet(alphabet);

    TEST_MS_EQ("abcdefghijklmnopqrstuvwxyz", s_alphabet);

    {
        string_t    s;
        char        dest[101];
        size_t      cch = s.copy(&dest[0], STLSOFT_NUM_ELEMENTS(dest), 0);

        TEST_INT_EQ(0u, cch);
    }

    {
        string_t    s;
        char        dest[101];
        size_t      cch = s.copy(&dest[0], STLSOFT_NUM_ELEMENTS(dest), 10);

        TEST_INT_EQ(0u, cch);
    }

    {
        string_t    s("abc");
        char        dest[101];
        size_t      cch = s.copy(&dest[0], STLSOFT_NUM_ELEMENTS(dest), 0);

        TEST_INT_EQ(3u, cch);
    }

    {
        string_t    s("abc");
        char        dest[101];
        size_t      cch = s.copy(&dest[0], STLSOFT_NUM_ELEMENTS(dest), 2);

        TEST_INT_EQ(1u, cch);
    }

    {
        string_t    s("abc");
        char        dest[101];
        size_t      cch = s.copy(&dest[0], STLSOFT_NUM_ELEMENTS(dest), 3);

        TEST_INT_EQ(0u, cch);
    }

    {
        char dest[26 + 1] = { 0 };

        size_t n = s_alphabet.copy(&dest[0], 26);
        dest[26] = '\0';

        TEST_INT_EQ(26u, n);
        TEST_MS_EQ("abcdefghijklmnopqrstuvwxyz", dest);
    }

    {
        char dest[20 + 1] = { 0 };

        size_t n = s_alphabet.copy(&dest[0], 20);
        dest[20] = '\0';

        TEST_INT_EQ(20u, n);
        TEST_MS_EQ("abcdefghijklmnopqrst", dest);
    }

    {
        char dest[20 + 1] = { 0 };

        size_t n = s_alphabet.copy(&dest[0], 20, 6);
        dest[20] = '\0';

        TEST_INT_EQ(20u, n);
        TEST_MS_EQ("ghijklmnopqrstuvwxyz", dest);
    }

    {
        char dest[10 + 1] = { 0 };

        size_t n = s_alphabet.copy(&dest[0], 20, 16);
        dest[10] = '\0';

        TEST_INT_EQ(10u, n);
        TEST_MS_EQ("qrstuvwxyz", dest);
    }
}

static void TEST_SUBSTR()
{
    typedef string_10_t string_t;

    string_t const  s1("abcdefghi");
    string_t        s2 = s1.substr(0);
    string_t        s3 = s1.substr(0, s1.size());
    string_t        s4 = s1.substr(0, s1.size() * 2);
    string_t        s5 = s1.substr();

    TEST_MS_EQ(s1, s2);
    TEST_MS_EQ(s1, s3);
    TEST_MS_EQ(s1, s4);
    TEST_MS_EQ(s1, s5);
}

static void TEST_SUBSTR_THROW()
{
    typedef string_10_t string_t;

    string_t const  s1("abcdefghi");
    string_t        s2 = s1.substr(s1.size() + 1);

    TEST_FAIL("should not get here");
}


// length-error attempts
#ifdef STLSOFT_CF_EXCEPTION_SUPPORT

static void TEST_OVERLONG_CTOR()
{
    typedef string_10_t                                     string_t;

    try
    {
        string_t s("abcdefghijk");

        TEST_FAIL("should not get here");
    }
    catch (std::length_error& x)
    {
#ifdef XTESTS_USE_SHWILD

        TEST_MS_MATCHES("operation would result in static_string (of 11 element(s)) that is too large for static limit (of 10 element(s))", x.what());
#else

        STLSOFT_SUPPRESS_UNUSED(x);
#endif // XTESTS_USE_SHWILD
    }
}

static void TEST_OVERLONG_RESIZE()
{
    typedef string_10_t                                     string_t;

    try
    {
        string_t s("abc");

        TEST_PASSED();

        s.resize(stlsoft::integral_limits<std::size_t>::maximum());

        TEST_FAIL("should not get here");
    }
    catch (std::length_error& x)
    {
#ifdef XTESTS_USE_SHWILD

        TEST_MS_MATCHES("operation would result in static_string (of ?* element(s)) that is too large for static limit (of 10 element(s))", x.what());
#else

        STLSOFT_SUPPRESS_UNUSED(x);
#endif // XTESTS_USE_SHWILD
    }
}
#endif /* STLSOFT_CF_EXCEPTION_SUPPORT */


// operators : insertion

static void TEST_INSERTION_DEFAULT()
{
    typedef string_10_t string_t;

    string_t const  s1;
    string_t const  s2("abc");
    string_t const  s3("def");

    {
        std::stringstream   ss;

        ss
            << std::left
            << s1
            << s2
            << std::right
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }

    {
        SimpleStream    ss;

        ss
            << s1
            << s2
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }
}

static void TEST_INSERTION_WITH_WIDTH()
{
    typedef string_10_t string_t;

    string_t const  s2("abc");
    string_t const  s3("def");

    {
        std::stringstream ss;

        ss
            << std::setw(2)
            << std::left
            << s2
            << std::right
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }
}

static void TEST_INSERTION_WITH_FILL_AND_WIDTH()
{
    typedef string_10_t string_t;

    string_t const  s1;
    string_t const  s2("abc");
    string_t const  s3("def");

    {
        std::stringstream ss;

        ss
            << std::setfill('_')
            << std::setw(4)
            << s1
            << std::setw(4) << std::left
            << s2
            << std::setw(4) << std::right
            << s3
            ;

        TEST_MS_EQ("____abc__def", ss.str());
    }
}

static void TEST_INSERTION_FIELD_WIDTH()
{
    typedef string_10_t string_t;

    const std::size_t FIELD_WIDTH = 2000;
#if defined(_MSC_VER) &&\
    _MSC_VER == 1700

    STLSOFT_SUPPRESS_UNUSED(&FIELD_WIDTH);
# define FIELD_WIDTH (2000)
#endif

    string_t const  s1;
    string_t const  s2("abc");
    string_t const  s3("defg");

    std::stringstream   ss;

    ss
        << std::setfill('_')
        << std::setw(FIELD_WIDTH)
        << s1
        << std::setw(FIELD_WIDTH) << std::left
        << s2
        << std::setw(FIELD_WIDTH) << std::right
        << s3
        ;


#if __cplusplus >= 201402L
    std::string expected = ([&s2, &s3, FIELD_WIDTH]() {
#else
    struct Expected
    {
        static
        std::string
        fn(
            string_t const& s2
        ,   string_t const& s3
        )
#endif

        {
            std::string r;

            r.append(FIELD_WIDTH, '_');

            r.append(s2.data(), s2.size());
            r.append(FIELD_WIDTH - s2.size(), '_');

            r.append(FIELD_WIDTH - s3.size(), '_');
            r.append(s3.data(), s3.size());

            return r;
        }
#if __cplusplus >= 201402L
    })();
#else
    };

    std::string const expected = Expected::fn(s2, s3);
#endif

    TEST_MS_EQ(
        expected
        , ss.str());

#ifdef FIELD_WIDTH
# undef FIELD_WIDTH
#endif
} // anonymous namespace


// shims : sas

static void TEST_STRING_ACCESS_SHIMS()
{
    typedef string_10_t string_t;
    typedef wstring_10_t wstring_t;

    {
        string_t    s;

        TEST_INT_EQ(0u, stlsoft::c_str_len_a(s));
        TEST_INT_EQ(0u, stlsoft::c_str_len(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_data_a(s));
        TEST_MS_EQ("", stlsoft::c_str_data_a(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_data(s));
        TEST_MS_EQ("", stlsoft::c_str_data(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_ptr_a(s));
        TEST_MS_EQ("", stlsoft::c_str_ptr_a(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_ptr(s));
        TEST_MS_EQ("", stlsoft::c_str_ptr(s));

        TEST_PTR_NULL(stlsoft::c_str_ptr_null_a(s));

        TEST_PTR_NULL(stlsoft::c_str_ptr_null(s));
    }

    {
        wstring_t   s;

        TEST_INT_EQ(0u, stlsoft::c_str_len_w(s));
//      TEST_INT_EQ(0u, stlsoft::c_str_len(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_data_w(s));
        TEST_WS_EQ(L"", stlsoft::c_str_data_w(s));

//      TEST_PTR_NOT_NULL(stlsoft::c_str_data(s));
//      TEST_WS_EQ(L"", stlsoft::c_str_data(s));

        TEST_PTR_NOT_NULL(stlsoft::c_str_ptr_w(s));
        TEST_WS_EQ(L"", stlsoft::c_str_ptr_w(s));

//      TEST_PTR_NOT_NULL(stlsoft::c_str_ptr(s));
//      TEST_WS_EQ(L"", stlsoft::c_str_ptr(s));

        TEST_PTR_NULL(stlsoft::c_str_ptr_null_w(s));

//      TEST_PTR_NULL(stlsoft::c_str_ptr_null(s));
    }
}

static void TEST_CONST_ITERATORS()
{
    {
        string_10_t const empty;

        TEST_BOOLEAN_TRUE(empty.cbegin() == empty.begin());
        TEST_BOOLEAN_TRUE(empty.cend() == empty.end());
        TEST_BOOLEAN_TRUE(empty.cbegin() == empty.cend());
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
        TEST_BOOLEAN_TRUE(empty.crbegin() == empty.rbegin());
        TEST_BOOLEAN_TRUE(empty.crend() == empty.rend());
        TEST_BOOLEAN_TRUE(empty.crbegin() == empty.crend());
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
    }

    {
        string_10_t const s("abcd");

        TEST_BOOLEAN_TRUE(s.cbegin() == s.begin());
        TEST_BOOLEAN_TRUE(s.cend() == s.end());
        TEST_CHAR_EQ('a', *s.cbegin());
        TEST_CHAR_EQ('d', *(s.cend() - 1));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
        TEST_BOOLEAN_TRUE(s.crbegin() == s.rbegin());
        TEST_BOOLEAN_TRUE(s.crend() == s.rend());
        TEST_CHAR_EQ('d', *s.crbegin());
        TEST_CHAR_EQ('a', *(s.crend() - 1));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

