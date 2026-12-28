/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/charset_tokeniser/entry.cpp
 *
 * Purpose: Unit tests for stlsoft::charset_tokeniser /
 *          stlsoft::charset_comparator.
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/string/charset_tokeniser.hpp>
#include <stlsoft/string/simple_string.hpp>
#include <stlsoft/string/string_view.hpp>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>

#include <string>
#include <vector>

#include <stddef.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CONSTRUCTORS();
    static void TEST_EMPTY_CHARSET();
    static void TEST_EMPTY_INPUT();
    static void TEST_PRESERVE_BLANKS();
    static void TEST_single_char_charset();
    static void TEST_skip_blank_tokens();
    static void TEST_view_value();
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
        XTESTS_RUN_CASE(TEST_CONSTRUCTORS);
        XTESTS_RUN_CASE(TEST_EMPTY_CHARSET);
        XTESTS_RUN_CASE(TEST_EMPTY_INPUT);
        XTESTS_RUN_CASE(TEST_PRESERVE_BLANKS);
        XTESTS_RUN_CASE(TEST_single_char_charset);
        XTESTS_RUN_CASE(TEST_skip_blank_tokens);
        XTESTS_RUN_CASE(TEST_view_value);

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
typedef stlsoft::charset_tokeniser<
    string_t
>                                                               skip_charset_tokeniser_t;
typedef stlsoft::charset_tokeniser<
    string_t
,   stlsoft::skip_blank_tokens<false>
>                                                               keep_charset_tokeniser_t;


/* charset_comparator treats every character in the delimiter string as a
 * separator and advances by one character. A trailing delimiter does not
 * yield a final empty token: N trailing delimiters produce N - 1 empty
 * tokens (same contract as string_tokeniser).
 *
 * An empty charset never matches, so the whole sequence is one token.
 */

#define EXPECT_CHAR_TOKENS_(tokens, ...) \
    \
    do \
    { \
        char const* const expected_[] = { __VA_ARGS__ }; \
        size_t const n_expected_ = sizeof(expected_) / sizeof(expected_[0]); \
        std::vector<string_t> actual_; \
        \
        actual_.assign((tokens).begin(), (tokens).end()); \
        \
        TEST_INT_EQ(static_cast<int>(n_expected_), static_cast<int>(actual_.size())); \
        \
        { for (size_t i_ = 0; i_ != n_expected_ && i_ != actual_.size(); ++i_) \
        { \
            TEST_MS_EQ(expected_[i_], actual_[i_].c_str()); \
        }} \
    } while (0)


static void TEST_skip_blank_tokens()
{
    string_t const charset(",; \t");

    {
        skip_charset_tokeniser_t const tokens("abc", charset);

        EXPECT_CHAR_TOKENS_(tokens, "abc");
        TEST_BOOLEAN_EQ(false, tokens.empty());
    }

    {
        skip_charset_tokeniser_t const tokens("a,b;c", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        skip_charset_tokeniser_t const tokens("a, b;\tc", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        skip_charset_tokeniser_t const tokens(",;a,,b; ;c;;", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        skip_charset_tokeniser_t const tokens(",,;;", charset);

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }
}

static void TEST_PRESERVE_BLANKS()
{
    string_t const charset(",;");

    {
        keep_charset_tokeniser_t const tokens("a,b;c", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        keep_charset_tokeniser_t const tokens("::", string_t(":"));

        EXPECT_CHAR_TOKENS_(tokens, "", "");
    }

    {
        keep_charset_tokeniser_t const tokens(":a:", string_t(":"));

        EXPECT_CHAR_TOKENS_(tokens, "", "a");
    }

    {
        keep_charset_tokeniser_t const tokens("a::b", string_t(":"));

        EXPECT_CHAR_TOKENS_(tokens, "a", "", "b");
    }

    {
        keep_charset_tokeniser_t const tokens("a,;b", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "", "b");
    }

    {
        keep_charset_tokeniser_t const tokens(",a;", charset);

        EXPECT_CHAR_TOKENS_(tokens, "", "a");
    }
}

static void TEST_EMPTY_INPUT()
{
    string_t const charset(",;");

    {
        skip_charset_tokeniser_t const tokens("", charset);

        TEST_BOOLEAN_EQ(true, tokens.empty());
        TEST_BOOLEAN_EQ(true, tokens.begin() == tokens.end());
    }

    {
        keep_charset_tokeniser_t const tokens("", charset);

        TEST_BOOLEAN_EQ(true, tokens.empty());
        TEST_BOOLEAN_EQ(true, tokens.begin() == tokens.end());
    }
}

static void TEST_EMPTY_CHARSET()
{
    string_t const empty_charset;

    {
        skip_charset_tokeniser_t const tokens("hello", empty_charset);

        EXPECT_CHAR_TOKENS_(tokens, "hello");
    }

    {
        keep_charset_tokeniser_t const tokens("a,b", empty_charset);

        EXPECT_CHAR_TOKENS_(tokens, "a,b");
    }

    {
        skip_charset_tokeniser_t const tokens("", empty_charset);

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }
}

static void TEST_single_char_charset()
{
    string_t const charset(":");

    {
        skip_charset_tokeniser_t const tokens("a:b:c", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        keep_charset_tokeniser_t const tokens("a::b", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "", "b");
    }
}

static void TEST_CONSTRUCTORS()
{
    string_t const charset(",;");

    {
        skip_charset_tokeniser_t const tokens("a,b;c", charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        string_t const source("a,b;c");
        skip_charset_tokeniser_t const tokens(source, charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        char const* const psz = "XYZa,b;cW";
        skip_charset_tokeniser_t const tokens(psz + 3, 5u, charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        char const buffer[] = { 'a', ',', 'b', ';', 'c' };
        skip_charset_tokeniser_t const tokens(buffer, buffer + 5, charset);

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }
}

static void TEST_view_value()
{
    typedef stlsoft::basic_simple_string<char>              simple_t;
    typedef stlsoft::basic_string_view<char>                view_t;
    typedef stlsoft::charset_tokeniser<
        simple_t
    ,   stlsoft::skip_blank_tokens<false>
    ,   view_t
    >                                                       keep_view_tokeniser_t;

    keep_view_tokeniser_t const tokens(simple_t("a,;b"), simple_t(",;"));
    keep_view_tokeniser_t::const_iterator it = tokens.begin();

    {
        view_t const a = *it;

        TEST_INT_EQ(1, static_cast<int>(a.size()));
        TEST_CHAR_EQ('a', a[0]);
    }

    ++it;

    {
        view_t const mid = *it;

        TEST_INT_EQ(0, static_cast<int>(mid.size()));
    }

    ++it;

    {
        view_t const b = *it;

        TEST_INT_EQ(1, static_cast<int>(b.size()));
        TEST_CHAR_EQ('b', b[0]);
    }

    ++it;

    TEST_BOOLEAN_EQ(true, it == tokens.end());
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
