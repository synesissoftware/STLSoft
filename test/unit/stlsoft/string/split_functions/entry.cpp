/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/split_functions/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::split()`.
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

#include <stlsoft/string/split_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/string/string_view.hpp>

/* Standard C++ header files */
#include <string>
#include <vector>

/* Standard C header files */
#include <stddef.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_2WAY_C_STRING_INPUT();
    static void TEST_2WAY_DOCUMENTED_COMMA_TABLE();
    static void TEST_2WAY_EMPTY_TOKENS();
    static void TEST_2WAY_PIPE_LADDER();
    static void TEST_2WAY_UNMATCHED_DELIMITER();
    static void TEST_3WAY_DOCUMENTED_COMMA_TABLE();
    static void TEST_3WAY_PIPE_LADDER();
    static void TEST_4WAY_DOCUMENTED_COMMA_TABLE();
    static void TEST_4WAY_PIPE_LADDER();
    static void TEST_5WAY_DOCUMENTED_COMMA_TABLE();
    static void TEST_5WAY_PIPE_LADDER();
    static void TEST_6WAY_DOCUMENTED_COMMA_TABLE();
    static void TEST_6WAY_EMPTY_TOKENS();
    static void TEST_6WAY_PIPE_LADDER();
    static void TEST_EMPTY_INPUT_CLEARS_SENTINELS();
    static void TEST_MIXED_string_AND_string_view();
    static void TEST_TRAILING_FIELDS();
    static void TEST_vector_EMPTY_AND_BLANK_TOKENS();
    static void TEST_vector_MORE_THAN_SIX();
    static void TEST_vector_NORMATIVE();
    static void TEST_wchar_t();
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
        XTESTS_RUN_CASE(TEST_2WAY_C_STRING_INPUT);
        XTESTS_RUN_CASE(TEST_2WAY_DOCUMENTED_COMMA_TABLE);
        XTESTS_RUN_CASE(TEST_2WAY_EMPTY_TOKENS);
        XTESTS_RUN_CASE(TEST_2WAY_PIPE_LADDER);
        XTESTS_RUN_CASE(TEST_2WAY_UNMATCHED_DELIMITER);
        XTESTS_RUN_CASE(TEST_3WAY_DOCUMENTED_COMMA_TABLE);
        XTESTS_RUN_CASE(TEST_3WAY_PIPE_LADDER);
        XTESTS_RUN_CASE(TEST_4WAY_DOCUMENTED_COMMA_TABLE);
        XTESTS_RUN_CASE(TEST_4WAY_PIPE_LADDER);
        XTESTS_RUN_CASE(TEST_5WAY_DOCUMENTED_COMMA_TABLE);
        XTESTS_RUN_CASE(TEST_5WAY_PIPE_LADDER);
        XTESTS_RUN_CASE(TEST_6WAY_DOCUMENTED_COMMA_TABLE);
        XTESTS_RUN_CASE(TEST_6WAY_EMPTY_TOKENS);
        XTESTS_RUN_CASE(TEST_6WAY_PIPE_LADDER);
        XTESTS_RUN_CASE(TEST_EMPTY_INPUT_CLEARS_SENTINELS);
        XTESTS_RUN_CASE(TEST_MIXED_string_AND_string_view);
        XTESTS_RUN_CASE(TEST_TRAILING_FIELDS);
        XTESTS_RUN_CASE(TEST_vector_EMPTY_AND_BLANK_TOKENS);
        XTESTS_RUN_CASE(TEST_vector_MORE_THAN_SIX);
        XTESTS_RUN_CASE(TEST_vector_NORMATIVE);
        XTESTS_RUN_CASE(TEST_wchar_t);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

typedef std::string                                             string_t;
typedef std::wstring                                            wstring_t;
typedef stlsoft::string_view                                    view_t;


#define TEST_SPLIT_2_(input, delim, n, e0, e1) \
    \
    do \
    { \
        string_t s0_("~0~"); \
        string_t s1_("~1~"); \
        \
        TEST_INT_EQ( \
            (n) \
        ,   static_cast<int>(stlsoft::split((input), (delim), s0_, s1_)) \
        ); \
        TEST_MS_EQ((e0), s0_.c_str()); \
        TEST_MS_EQ((e1), s1_.c_str()); \
    } while (0)

#define TEST_SPLIT_3_(input, delim, n, e0, e1, e2) \
    \
    do \
    { \
        string_t s0_("~0~"); \
        string_t s1_("~1~"); \
        string_t s2_("~2~"); \
        \
        TEST_INT_EQ( \
            (n) \
        ,   static_cast<int>(stlsoft::split( \
                (input) \
            ,   (delim) \
            ,   s0_ \
            ,   s1_ \
            ,   s2_ \
            )) \
        ); \
        TEST_MS_EQ((e0), s0_.c_str()); \
        TEST_MS_EQ((e1), s1_.c_str()); \
        TEST_MS_EQ((e2), s2_.c_str()); \
    } while (0)

#define TEST_SPLIT_4_(input, delim, n, e0, e1, e2, e3) \
    \
    do \
    { \
        string_t s0_("~0~"); \
        string_t s1_("~1~"); \
        string_t s2_("~2~"); \
        string_t s3_("~3~"); \
        \
        TEST_INT_EQ( \
            (n) \
        ,   static_cast<int>(stlsoft::split( \
                (input) \
            ,   (delim) \
            ,   s0_ \
            ,   s1_ \
            ,   s2_ \
            ,   s3_ \
            )) \
        ); \
        TEST_MS_EQ((e0), s0_.c_str()); \
        TEST_MS_EQ((e1), s1_.c_str()); \
        TEST_MS_EQ((e2), s2_.c_str()); \
        TEST_MS_EQ((e3), s3_.c_str()); \
    } while (0)

#define TEST_SPLIT_5_(input, delim, n, e0, e1, e2, e3, e4) \
    \
    do \
    { \
        string_t s0_("~0~"); \
        string_t s1_("~1~"); \
        string_t s2_("~2~"); \
        string_t s3_("~3~"); \
        string_t s4_("~4~"); \
        \
        TEST_INT_EQ( \
            (n) \
        ,   static_cast<int>(stlsoft::split( \
                (input) \
            ,   (delim) \
            ,   s0_ \
            ,   s1_ \
            ,   s2_ \
            ,   s3_ \
            ,   s4_ \
            )) \
        ); \
        TEST_MS_EQ((e0), s0_.c_str()); \
        TEST_MS_EQ((e1), s1_.c_str()); \
        TEST_MS_EQ((e2), s2_.c_str()); \
        TEST_MS_EQ((e3), s3_.c_str()); \
        TEST_MS_EQ((e4), s4_.c_str()); \
    } while (0)

#define TEST_SPLIT_6_(input, delim, n, e0, e1, e2, e3, e4, e5) \
    \
    do \
    { \
        string_t s0_("~0~"); \
        string_t s1_("~1~"); \
        string_t s2_("~2~"); \
        string_t s3_("~3~"); \
        string_t s4_("~4~"); \
        string_t s5_("~5~"); \
        \
        TEST_INT_EQ( \
            (n) \
        ,   static_cast<int>(stlsoft::split( \
                (input) \
            ,   (delim) \
            ,   s0_ \
            ,   s1_ \
            ,   s2_ \
            ,   s3_ \
            ,   s4_ \
            ,   s5_ \
            )) \
        ); \
        TEST_MS_EQ((e0), s0_.c_str()); \
        TEST_MS_EQ((e1), s1_.c_str()); \
        TEST_MS_EQ((e2), s2_.c_str()); \
        TEST_MS_EQ((e3), s3_.c_str()); \
        TEST_MS_EQ((e4), s4_.c_str()); \
        TEST_MS_EQ((e5), s5_.c_str()); \
    } while (0)

#define TEST_SPLIT_VECTOR_(input, delim, ...) \
    \
    do \
    { \
        char const* const expected_[] = { __VA_ARGS__ }; \
        size_t const n_expected_ = \
            sizeof(expected_) / sizeof(expected_[0]); \
        std::vector<string_t> const actual_ = \
            stlsoft::split<string_t>((input), (delim)); \
        \
        TEST_INT_EQ( \
            static_cast<int>(n_expected_) \
        ,   static_cast<int>(actual_.size()) \
        ); \
        \
        { for (size_t i_ = 0; \
            i_ != n_expected_ && i_ != actual_.size(); \
            ++i_) \
        { \
            TEST_MS_EQ(expected_[i_], actual_[i_].c_str()); \
        }} \
    } while (0)

#define TEST_SPLIT_VECTOR_EMPTY_(input, delim) \
    \
    do \
    { \
        std::vector<string_t> const actual_ = \
            stlsoft::split<string_t>((input), (delim)); \
        \
        TEST_INT_EQ(0, static_cast<int>(actual_.size())); \
    } while (0)


static void TEST_2WAY_C_STRING_INPUT()
{
    TEST_SPLIT_2_("abc|def", '|', 2, "abc", "def");
    TEST_SPLIT_2_("abc|def|ghi", '|', 2, "abc", "def|ghi");
    TEST_SPLIT_2_("abc|", '|', 2, "abc", "");
}

static void TEST_2WAY_DOCUMENTED_COMMA_TABLE()
{
    TEST_SPLIT_2_("", ',', 0, "", "");
    TEST_SPLIT_2_("a", ',', 1, "a", "");
    TEST_SPLIT_2_("a,", ',', 2, "a", "");
    TEST_SPLIT_2_("a,b", ',', 2, "a", "b");
    TEST_SPLIT_2_("a,b,", ',', 2, "a", "b,");
    TEST_SPLIT_2_("a,b,c", ',', 2, "a", "b,c");
    TEST_SPLIT_2_("a,b,c,", ',', 2, "a", "b,c,");
    TEST_SPLIT_2_("a,b,c,d", ',', 2, "a", "b,c,d");
    TEST_SPLIT_2_("a,b,c,d,", ',', 2, "a", "b,c,d,");
    TEST_SPLIT_2_("a,b,c,d,e", ',', 2, "a", "b,c,d,e");
    TEST_SPLIT_2_("a,b,c,d,e,", ',', 2, "a", "b,c,d,e,");
    TEST_SPLIT_2_("a,b,c,d,e,f", ',', 2, "a", "b,c,d,e,f");
    TEST_SPLIT_2_("a,b,c,d,e,f,", ',', 2, "a", "b,c,d,e,f,");
    TEST_SPLIT_2_("a,b,c,d,e,f,,", ',', 2, "a", "b,c,d,e,f,,");
    TEST_SPLIT_2_("a,b,c,d,e,f,g", ',', 2, "a", "b,c,d,e,f,g");
    TEST_SPLIT_2_("a,b,c,d,e,f,g,", ',', 2, "a", "b,c,d,e,f,g,");
}

static void TEST_2WAY_EMPTY_TOKENS()
{
    TEST_SPLIT_2_("", ',', 0, "", "");
    TEST_SPLIT_2_(",", ',', 2, "", "");
    TEST_SPLIT_2_(",,", ',', 2, "", ",");
    TEST_SPLIT_2_(",,,", ',', 2, "", ",,");
    TEST_SPLIT_2_(",,,,", ',', 2, "", ",,,");
    TEST_SPLIT_2_(",,,,,", ',', 2, "", ",,,,");
    TEST_SPLIT_2_(",,,,,,", ',', 2, "", ",,,,,");
    TEST_SPLIT_2_(",,,,,,,", ',', 2, "", ",,,,,,");
    TEST_SPLIT_2_(",,,,,,,,", ',', 2, "", ",,,,,,,");
}

static void TEST_2WAY_PIPE_LADDER()
{
    TEST_SPLIT_2_("", '|', 0, "", "");
    TEST_SPLIT_2_("a", '|', 1, "a", "");
    TEST_SPLIT_2_("a|", '|', 2, "a", "");
    TEST_SPLIT_2_("a|b", '|', 2, "a", "b");
    TEST_SPLIT_2_("a|b|", '|', 2, "a", "b|");
    TEST_SPLIT_2_("a|b|c", '|', 2, "a", "b|c");
    TEST_SPLIT_2_("a|b|c|", '|', 2, "a", "b|c|");
    TEST_SPLIT_2_("a|b|c|d", '|', 2, "a", "b|c|d");
    TEST_SPLIT_2_("a|b|c|d|", '|', 2, "a", "b|c|d|");
    TEST_SPLIT_2_("a|b|c|d|e", '|', 2, "a", "b|c|d|e");
    TEST_SPLIT_2_("a|b|c|d|e|", '|', 2, "a", "b|c|d|e|");
    TEST_SPLIT_2_("a|b|c|d|e|f", '|', 2, "a", "b|c|d|e|f");
    TEST_SPLIT_2_("a|b|c|d|e|f|", '|', 2, "a", "b|c|d|e|f|");
    TEST_SPLIT_2_("a|b|c|d|e|f|g", '|', 2, "a", "b|c|d|e|f|g");
    TEST_SPLIT_2_("a|b|c|d|e|f|g|", '|', 2, "a", "b|c|d|e|f|g|");
}

static void TEST_2WAY_UNMATCHED_DELIMITER()
{
    string_t const s("abc|def");
    string_t s0;
    string_t s1("~1~");

    TEST_INT_EQ(1, static_cast<int>(stlsoft::split(s, ':', s0, s1)));
    TEST_MS_EQ("abc|def", s0.c_str());
    TEST_MS_EQ("", s1.c_str());
}

static void TEST_3WAY_DOCUMENTED_COMMA_TABLE()
{
    TEST_SPLIT_3_("", ',', 0, "", "", "");
    TEST_SPLIT_3_("a", ',', 1, "a", "", "");
    TEST_SPLIT_3_("a,", ',', 2, "a", "", "");
    TEST_SPLIT_3_("a,b", ',', 2, "a", "b", "");
    TEST_SPLIT_3_("a,b,", ',', 3, "a", "b", "");
    TEST_SPLIT_3_("a,b,c", ',', 3, "a", "b", "c");
    TEST_SPLIT_3_("a,b,c,", ',', 3, "a", "b", "c,");
    TEST_SPLIT_3_("a,b,c,d", ',', 3, "a", "b", "c,d");
    TEST_SPLIT_3_("a,b,c,d,", ',', 3, "a", "b", "c,d,");
}

static void TEST_3WAY_PIPE_LADDER()
{
    TEST_SPLIT_3_("", '|', 0, "", "", "");
    TEST_SPLIT_3_("|", '|', 2, "", "", "");
    TEST_SPLIT_3_("abc", '|', 1, "abc", "", "");
    TEST_SPLIT_3_("abc|", '|', 2, "abc", "", "");
    TEST_SPLIT_3_("abc|def", '|', 2, "abc", "def", "");
    TEST_SPLIT_3_("abc||", '|', 3, "abc", "", "");
    TEST_SPLIT_3_("abc|def|", '|', 3, "abc", "def", "");
    TEST_SPLIT_3_("abc|def|ghi", '|', 3, "abc", "def", "ghi");
    TEST_SPLIT_3_("abc|def|ghi|", '|', 3, "abc", "def", "ghi|");
    TEST_SPLIT_3_("abc|def|ghi|jkl", '|', 3, "abc", "def", "ghi|jkl");
    TEST_SPLIT_3_("abc|def|ghi|jkl|", '|', 3, "abc", "def", "ghi|jkl|");
}

static void TEST_4WAY_DOCUMENTED_COMMA_TABLE()
{
    TEST_SPLIT_4_("", ',', 0, "", "", "", "");
    TEST_SPLIT_4_("a", ',', 1, "a", "", "", "");
    TEST_SPLIT_4_("a,", ',', 2, "a", "", "", "");
    TEST_SPLIT_4_("a,b", ',', 2, "a", "b", "", "");
    TEST_SPLIT_4_("a,b,", ',', 3, "a", "b", "", "");
    TEST_SPLIT_4_("a,b,c", ',', 3, "a", "b", "c", "");
    TEST_SPLIT_4_("a,b,c,", ',', 4, "a", "b", "c", "");
    TEST_SPLIT_4_("a,b,c,d", ',', 4, "a", "b", "c", "d");
    TEST_SPLIT_4_("a,b,c,d,", ',', 4, "a", "b", "c", "d,");
    TEST_SPLIT_4_("a,b,c,d,e", ',', 4, "a", "b", "c", "d,e");
}

static void TEST_4WAY_PIPE_LADDER()
{
    TEST_SPLIT_4_("", '|', 0, "", "", "", "");
    TEST_SPLIT_4_("a", '|', 1, "a", "", "", "");
    TEST_SPLIT_4_("a|", '|', 2, "a", "", "", "");
    TEST_SPLIT_4_("a|b", '|', 2, "a", "b", "", "");
    TEST_SPLIT_4_("a|b|", '|', 3, "a", "b", "", "");
    TEST_SPLIT_4_("a|b|c", '|', 3, "a", "b", "c", "");
    TEST_SPLIT_4_("a|b|c|", '|', 4, "a", "b", "c", "");
    TEST_SPLIT_4_("a|b|c|d", '|', 4, "a", "b", "c", "d");
    TEST_SPLIT_4_("a|b|c|d|", '|', 4, "a", "b", "c", "d|");
    TEST_SPLIT_4_("abc|def|ghi|", '|', 4, "abc", "def", "ghi", "");
}

static void TEST_5WAY_DOCUMENTED_COMMA_TABLE()
{
    TEST_SPLIT_5_("", ',', 0, "", "", "", "", "");
    TEST_SPLIT_5_("a", ',', 1, "a", "", "", "", "");
    TEST_SPLIT_5_("a,", ',', 2, "a", "", "", "", "");
    TEST_SPLIT_5_("a,b", ',', 2, "a", "b", "", "", "");
    TEST_SPLIT_5_("a,b,", ',', 3, "a", "b", "", "", "");
    TEST_SPLIT_5_("a,b,c", ',', 3, "a", "b", "c", "", "");
    TEST_SPLIT_5_("a,b,c,", ',', 4, "a", "b", "c", "", "");
    TEST_SPLIT_5_("a,b,c,d", ',', 4, "a", "b", "c", "d", "");
    TEST_SPLIT_5_("a,b,c,d,", ',', 5, "a", "b", "c", "d", "");
    TEST_SPLIT_5_("a,b,c,d,e", ',', 5, "a", "b", "c", "d", "e");
    TEST_SPLIT_5_("a,b,c,d,e,", ',', 5, "a", "b", "c", "d", "e,");
    TEST_SPLIT_5_("a,b,c,d,e,f", ',', 5, "a", "b", "c", "d", "e,f");
}

static void TEST_5WAY_PIPE_LADDER()
{
    TEST_SPLIT_5_("", '|', 0, "", "", "", "", "");
    TEST_SPLIT_5_("a", '|', 1, "a", "", "", "", "");
    TEST_SPLIT_5_("a|", '|', 2, "a", "", "", "", "");
    TEST_SPLIT_5_("a|b", '|', 2, "a", "b", "", "", "");
    TEST_SPLIT_5_("a|b|", '|', 3, "a", "b", "", "", "");
    TEST_SPLIT_5_("a|b|c", '|', 3, "a", "b", "c", "", "");
    TEST_SPLIT_5_("a|b|c|", '|', 4, "a", "b", "c", "", "");
    TEST_SPLIT_5_("a|b|c|d", '|', 4, "a", "b", "c", "d", "");
    TEST_SPLIT_5_("a|b|c|d|", '|', 5, "a", "b", "c", "d", "");
    TEST_SPLIT_5_("a|b|c|d|e", '|', 5, "a", "b", "c", "d", "e");
    TEST_SPLIT_5_("a|b|c|d|e|", '|', 5, "a", "b", "c", "d", "e|");
}

static void TEST_6WAY_DOCUMENTED_COMMA_TABLE()
{
    TEST_SPLIT_6_("", ',', 0, "", "", "", "", "", "");
    TEST_SPLIT_6_("a", ',', 1, "a", "", "", "", "", "");
    TEST_SPLIT_6_("a,", ',', 2, "a", "", "", "", "", "");
    TEST_SPLIT_6_("a,b", ',', 2, "a", "b", "", "", "", "");
    TEST_SPLIT_6_("a,b,", ',', 3, "a", "b", "", "", "", "");
    TEST_SPLIT_6_("a,b,c", ',', 3, "a", "b", "c", "", "", "");
    TEST_SPLIT_6_("a,b,c,", ',', 4, "a", "b", "c", "", "", "");
    TEST_SPLIT_6_("a,b,c,d", ',', 4, "a", "b", "c", "d", "", "");
    TEST_SPLIT_6_("a,b,c,d,", ',', 5, "a", "b", "c", "d", "", "");
    TEST_SPLIT_6_("a,b,c,d,e", ',', 5, "a", "b", "c", "d", "e", "");
    TEST_SPLIT_6_("a,b,c,d,e,", ',', 6, "a", "b", "c", "d", "e", "");
    TEST_SPLIT_6_("a,b,c,d,e,f", ',', 6, "a", "b", "c", "d", "e", "f");
    TEST_SPLIT_6_("a,b,c,d,e,f,", ',', 6, "a", "b", "c", "d", "e", "f,");
    TEST_SPLIT_6_("a,b,c,d,e,f,,", ',', 6, "a", "b", "c", "d", "e", "f,,");
    TEST_SPLIT_6_("a,b,c,d,e,f,g", ',', 6, "a", "b", "c", "d", "e", "f,g");
    TEST_SPLIT_6_("a,b,c,d,e,f,g,", ',', 6, "a", "b", "c", "d", "e", "f,g,");
}

static void TEST_6WAY_EMPTY_TOKENS()
{
    TEST_SPLIT_6_("", ',', 0, "", "", "", "", "", "");
    TEST_SPLIT_6_(",", ',', 2, "", "", "", "", "", "");
    TEST_SPLIT_6_(",,", ',', 3, "", "", "", "", "", "");
    TEST_SPLIT_6_(",,,", ',', 4, "", "", "", "", "", "");
    TEST_SPLIT_6_(",,,,", ',', 5, "", "", "", "", "", "");
    TEST_SPLIT_6_(",,,,,", ',', 6, "", "", "", "", "", "");
    TEST_SPLIT_6_(",,,,,,", ',', 6, "", "", "", "", "", ",");
    TEST_SPLIT_6_(",,,,,,,", ',', 6, "", "", "", "", "", ",,");
    TEST_SPLIT_6_(",,,,,,,,", ',', 6, "", "", "", "", "", ",,,");
}

static void TEST_6WAY_PIPE_LADDER()
{
    TEST_SPLIT_6_("", '|', 0, "", "", "", "", "", "");
    TEST_SPLIT_6_("|", '|', 2, "", "", "", "", "", "");
    TEST_SPLIT_6_("a", '|', 1, "a", "", "", "", "", "");
    TEST_SPLIT_6_("a|", '|', 2, "a", "", "", "", "", "");
    TEST_SPLIT_6_("a|b", '|', 2, "a", "b", "", "", "", "");
    TEST_SPLIT_6_("a|b|", '|', 3, "a", "b", "", "", "", "");
    TEST_SPLIT_6_("a|b|c", '|', 3, "a", "b", "c", "", "", "");
    TEST_SPLIT_6_("a|b|c|", '|', 4, "a", "b", "c", "", "", "");
    TEST_SPLIT_6_("a|b|c|d", '|', 4, "a", "b", "c", "d", "", "");
    TEST_SPLIT_6_("a|b|c|d|", '|', 5, "a", "b", "c", "d", "", "");
    TEST_SPLIT_6_("a|b|c|d|e", '|', 5, "a", "b", "c", "d", "e", "");
    TEST_SPLIT_6_("a|b|c|d|e|", '|', 6, "a", "b", "c", "d", "e", "");
    TEST_SPLIT_6_("a|b|c|d|e|f", '|', 6, "a", "b", "c", "d", "e", "f");
    TEST_SPLIT_6_("a|b|c|d|e|f|", '|', 6, "a", "b", "c", "d", "e", "f|");
    TEST_SPLIT_6_("a|b|c|d|e|f|g", '|', 6, "a", "b", "c", "d", "e", "f|g");
    TEST_SPLIT_6_("a|b|c|d|e|f|g|", '|', 6, "a", "b", "c", "d", "e", "f|g|");
    TEST_SPLIT_6_("abc|def|ghi|", '|', 4, "abc", "def", "ghi", "", "", "");
}

static void TEST_EMPTY_INPUT_CLEARS_SENTINELS()
{
    TEST_SPLIT_2_("", '|', 0, "", "");
    TEST_SPLIT_3_("", '|', 0, "", "", "");
    TEST_SPLIT_4_("", '|', 0, "", "", "", "");
    TEST_SPLIT_5_("", '|', 0, "", "", "", "", "");
    TEST_SPLIT_6_("", '|', 0, "", "", "", "", "", "");
}

static void TEST_MIXED_string_AND_string_view()
{
    {
        string_t const s("abc|def");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ_N("abc", s0.data(), s0.size());
        TEST_MS_EQ_N("def", s1.data(), s1.size());
    }

    {
        string_t const s("abc|def");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(1, static_cast<int>(stlsoft::split(s, ':', s0, s1)));
        TEST_MS_EQ_N("abc|def", s0.data(), s0.size());
        TEST_INT_EQ(0, static_cast<int>(s1.size()));
    }

    {
        string_t const s("abc|def|ghi");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ_N("abc", s0.data(), s0.size());
        TEST_MS_EQ_N("def|ghi", s1.data(), s1.size());
    }

    {
        view_t const s("abc|def");
        string_t s0;
        string_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ("abc", s0.c_str());
        TEST_MS_EQ("def", s1.c_str());
    }

    {
        view_t const s("abc|def");
        string_t s0;
        string_t s1;

        TEST_INT_EQ(1, static_cast<int>(stlsoft::split(s, ':', s0, s1)));
        TEST_MS_EQ("abc|def", s0.c_str());
        TEST_MS_EQ("", s1.c_str());
    }

    {
        view_t const s("abc|def|ghi");
        string_t s0;
        string_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ("abc", s0.c_str());
        TEST_MS_EQ("def|ghi", s1.c_str());
    }

    {
        view_t const s("abc|def");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ_N("abc", s0.data(), s0.size());
        TEST_MS_EQ_N("def", s1.data(), s1.size());
    }

    {
        view_t const s("abc|def");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(1, static_cast<int>(stlsoft::split(s, ':', s0, s1)));
        TEST_MS_EQ_N("abc|def", s0.data(), s0.size());
        TEST_INT_EQ(0, static_cast<int>(s1.size()));
    }

    {
        view_t const s("abc|def|ghi");
        view_t s0;
        view_t s1;

        TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
        TEST_MS_EQ_N("abc", s0.data(), s0.size());
        TEST_MS_EQ_N("def|ghi", s1.data(), s1.size());
    }
}

static void TEST_TRAILING_FIELDS()
{
    string_t const s("abc|def|");
    string_t s0;
    string_t s1;
    string_t s2;

    TEST_INT_EQ(2, static_cast<int>(stlsoft::split(s, '|', s0, s1)));
    TEST_MS_EQ("abc", s0.c_str());
    TEST_MS_EQ("def|", s1.c_str());

    s0 = s1 = s2 = string_t();
    TEST_INT_EQ(3, static_cast<int>(stlsoft::split(s, '|', s0, s1, s2)));
    TEST_MS_EQ("abc", s0.c_str());
    TEST_MS_EQ("def", s1.c_str());
    TEST_MS_EQ("", s2.c_str());
}

static void TEST_vector_EMPTY_AND_BLANK_TOKENS()
{
    TEST_SPLIT_VECTOR_EMPTY_("", ',');
    TEST_SPLIT_VECTOR_(",", ',', "", "");
    TEST_SPLIT_VECTOR_(",,", ',', "", "", "");
    TEST_SPLIT_VECTOR_("a,", ',', "a", "");
    TEST_SPLIT_VECTOR_(",a", ',', "", "a");
    TEST_SPLIT_VECTOR_("a,,b", ',', "a", "", "b");
    TEST_SPLIT_VECTOR_("a,b,c,d,e,", ',', "a", "b", "c", "d", "e", "");
}

static void TEST_vector_MORE_THAN_SIX()
{
    TEST_SPLIT_VECTOR_(
        "a,b,c,d,e,f,g"
    ,   ','
    ,   "a"
    ,   "b"
    ,   "c"
    ,   "d"
    ,   "e"
    ,   "f"
    ,   "g"
    );
    TEST_SPLIT_VECTOR_(
        "a,b,c,d,e,f,g,"
    ,   ','
    ,   "a"
    ,   "b"
    ,   "c"
    ,   "d"
    ,   "e"
    ,   "f"
    ,   "g"
    ,   ""
    );
    TEST_SPLIT_VECTOR_(
        "a,b,c,d,e,f,g,h,i,j,k,l"
    ,   ','
    ,   "a"
    ,   "b"
    ,   "c"
    ,   "d"
    ,   "e"
    ,   "f"
    ,   "g"
    ,   "h"
    ,   "i"
    ,   "j"
    ,   "k"
    ,   "l"
    );
}

static void TEST_vector_NORMATIVE()
{
    TEST_SPLIT_VECTOR_("a", ',', "a");
    TEST_SPLIT_VECTOR_("a,b", ',', "a", "b");
    TEST_SPLIT_VECTOR_("a,b,c", ',', "a", "b", "c");
    TEST_SPLIT_VECTOR_("a,b,c,d,e,f", ',', "a", "b", "c", "d", "e", "f");
    TEST_SPLIT_VECTOR_("abc|def", '|', "abc", "def");
}

static void TEST_wchar_t()
{
    {
        wstring_t s0(L"~0~");
        wstring_t s1(L"~1~");

        TEST_INT_EQ(
            2
        ,   static_cast<int>(stlsoft::split(L"abc|def", L'|', s0, s1))
        );
        TEST_WS_EQ(L"abc", s0.c_str());
        TEST_WS_EQ(L"def", s1.c_str());
    }

    {
        wstring_t s0(L"~0~");
        wstring_t s1(L"~1~");
        wstring_t s2(L"~2~");

        TEST_INT_EQ(
            3
        ,   static_cast<int>(stlsoft::split(L"a|b|c|d", L'|', s0, s1, s2))
        );
        TEST_WS_EQ(L"a", s0.c_str());
        TEST_WS_EQ(L"b", s1.c_str());
        TEST_WS_EQ(L"c|d", s2.c_str());
    }

    {
        std::vector<wstring_t> const actual =
            stlsoft::split<wstring_t>(L"a,b,c,d,e,f,g", L',');

        TEST_INT_EQ(7, static_cast<int>(actual.size()));
        TEST_WS_EQ(L"a", actual[0].c_str());
        TEST_WS_EQ(L"b", actual[1].c_str());
        TEST_WS_EQ(L"c", actual[2].c_str());
        TEST_WS_EQ(L"d", actual[3].c_str());
        TEST_WS_EQ(L"e", actual[4].c_str());
        TEST_WS_EQ(L"f", actual[5].c_str());
        TEST_WS_EQ(L"g", actual[6].c_str());
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

