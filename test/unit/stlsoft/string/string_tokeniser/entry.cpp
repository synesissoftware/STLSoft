/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/string_tokeniser/entry.cpp
 *
 * Purpose: Unit tests for stlsoft::string_tokeniser.
 *
 * Created: 9th August 2026
 * Updated: 18th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/string/simple_string.hpp>
#include <stlsoft/string/string_tokeniser.hpp>
#include <stlsoft/string/string_view.hpp>
#include <xtests/terse-api.h>
#include <stlsoft/stlsoft.h>

#include <iterator>
#include <string>
#include <type_traits>
#include <vector>

#include <stddef.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_char_AND_PRESERVE_BLANKS();
    static void TEST_char_AND_skip_blank_tokens();
    static void TEST_CONSTRUCTORS();
    static void TEST_DOCUMENTED_EXAMPLES();
    static void TEST_EMPTY_DELIMITER();
    static void TEST_EMPTY_INPUT();
    static void TEST_EMPTY_TOKEN_CREATE();
    static void TEST_string_tokeniser_ignore_blanks();
    static void TEST_ITERATORS();
    static void TEST_ITERATORS_default_constructed();
    static void TEST_operator_star_returns_mutable_value();
    static void TEST_string_AND_near_miss_search();
    static void TEST_string_AND_overlapping_delimiter();
    static void TEST_string_AND_prefix_at_end();
    static void TEST_string_AND_PRESERVE_BLANKS();
    static void TEST_string_AND_skip_blank_tokens();
    static void TEST_string_AND_view();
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
        XTESTS_RUN_CASE(TEST_char_AND_PRESERVE_BLANKS);
        XTESTS_RUN_CASE(TEST_char_AND_skip_blank_tokens);
        XTESTS_RUN_CASE(TEST_CONSTRUCTORS);
        XTESTS_RUN_CASE(TEST_DOCUMENTED_EXAMPLES);
        XTESTS_RUN_CASE(TEST_EMPTY_DELIMITER);
        XTESTS_RUN_CASE(TEST_EMPTY_INPUT);
        XTESTS_RUN_CASE(TEST_EMPTY_TOKEN_CREATE);
        XTESTS_RUN_CASE(TEST_string_tokeniser_ignore_blanks);
        XTESTS_RUN_CASE(TEST_ITERATORS);
        XTESTS_RUN_CASE(TEST_ITERATORS_default_constructed);
        XTESTS_RUN_CASE(TEST_operator_star_returns_mutable_value);
        XTESTS_RUN_CASE(TEST_string_AND_near_miss_search);
        XTESTS_RUN_CASE(TEST_string_AND_overlapping_delimiter);
        XTESTS_RUN_CASE(TEST_string_AND_prefix_at_end);
        XTESTS_RUN_CASE(TEST_string_AND_PRESERVE_BLANKS);
        XTESTS_RUN_CASE(TEST_string_AND_skip_blank_tokens);
        XTESTS_RUN_CASE(TEST_string_AND_view);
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
typedef stlsoft::string_tokeniser<
    string_t
,   char
>                                                               skip_char_tokeniser_t;
typedef stlsoft::string_tokeniser<
    string_t
,   char
,   stlsoft::skip_blank_tokens<false>
>                                                               keep_char_tokeniser_t;
typedef stlsoft::string_tokeniser<
    string_t
,   string_t
>                                                               skip_string_tokeniser_t;
typedef stlsoft::string_tokeniser<
    string_t
,   string_t
,   stlsoft::skip_blank_tokens<false>
>                                                               keep_string_tokeniser_t;


/* A trailing delimiter does not yield a final empty token: N trailing
 * delimiters produce N - 1 empty tokens. That is the contract locked in
 * by these tests (and by the examples in string_tokeniser.hpp).
 *
 * TEST_string_AND_prefix_at_end expects a tail that is a proper prefix of
 * the delimiter to stay part of the token. The sequence is the first three
 * characters of a longer buffer, built with the (pointer, length) constructor
 * so the neighbour past end is under the test's control. The end-bounded
 * comparator must not treat that neighbour as completing the delimiter.
 *
 * TEST_ITERATORS_default_constructed requires a default-constructed
 * const_iterator for string_tokeniser<std::string, char>. Underlying
 * iterators are value-initialised so class iterators (e.g. libc++
 * __wrap_iter) are well-formed.
 *
 * TEST_EMPTY_DELIMITER: a zero-length string delimiter yields a single
 * token spanning the whole sequence (or an empty sequence when the
 * source is empty). It must not advance by zero and hang.
 *
 * TEST_EMPTY_TOKEN_CREATE locks empty token values from
 * string_tokeniser_type_traits::create(f, t) when f == t, including the
 * legacy (pointer, length) create path that must not use &*f on an empty
 * range.
 *
 * TEST_operator_star_returns_mutable_value expects decltype(*it) to be
 * V, not const V, so tokens can be moved from.
 *
 * TEST_string_AND_near_miss_search and
 * TEST_string_AND_overlapping_delimiter lock string-delimiter location
 * via find_delimiter (std::search), including long almost-matches and
 * overlapping delimiter placements.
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

#define EXPECT_WIDE_TOKENS_(tokens, ...) \
    \
    do \
    { \
        wchar_t const* const expected_[] = { __VA_ARGS__ }; \
        size_t const n_expected_ = sizeof(expected_) / sizeof(expected_[0]); \
        std::vector<wstring_t> actual_; \
        \
        actual_.assign((tokens).begin(), (tokens).end()); \
        \
        TEST_INT_EQ(static_cast<int>(n_expected_), static_cast<int>(actual_.size())); \
        \
        { for (size_t i_ = 0; i_ != n_expected_ && i_ != actual_.size(); ++i_) \
        { \
            TEST_WS_EQ(expected_[i_], actual_[i_].c_str()); \
        }} \
    } while (0)


static void TEST_EMPTY_DELIMITER()
{
    string_t const empty_delim;

    {
        skip_string_tokeniser_t const tokens("hello", empty_delim);

        EXPECT_CHAR_TOKENS_(tokens, "hello");
    }

    {
        keep_string_tokeniser_t const tokens("hello", empty_delim);

        EXPECT_CHAR_TOKENS_(tokens, "hello");
    }

    {
        skip_string_tokeniser_t const tokens("a:b:c", empty_delim);

        EXPECT_CHAR_TOKENS_(tokens, "a:b:c");
    }

    {
        skip_string_tokeniser_t const tokens("", empty_delim);

        TEST_BOOLEAN_EQ(true, tokens.empty());
        TEST_BOOLEAN_EQ(true, tokens.begin() == tokens.end());
    }

    {
        keep_string_tokeniser_t const tokens("", empty_delim);

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }
}

static void TEST_EMPTY_INPUT()
{
    {
        skip_char_tokeniser_t const tokens("", ':');

        TEST_BOOLEAN_EQ(true, tokens.empty());
        TEST_BOOLEAN_EQ(true, tokens.begin() == tokens.end());
    }

    {
        keep_char_tokeniser_t const tokens("", ':');

        TEST_BOOLEAN_EQ(true, tokens.empty());
        TEST_BOOLEAN_EQ(true, tokens.begin() == tokens.end());
    }

    {
        skip_string_tokeniser_t const tokens("", string_t("\r\n"));

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }
}

static void TEST_EMPTY_TOKEN_CREATE()
{
    typedef stlsoft::string_tokeniser_type_traits<
        string_t
    ,   string_t
    >                                                       traits_t;
    typedef stlsoft::basic_simple_string<char>              simple_t;
    typedef stlsoft::basic_string_view<char>                view_t;
    typedef stlsoft::string_tokeniser_type_traits<
        simple_t
    ,   view_t
    >                                                       view_traits_t;
    typedef stlsoft::string_tokeniser<
        simple_t
    ,   char
    ,   stlsoft::skip_blank_tokens<false>
    ,   view_t
    >                                                       keep_view_tokeniser_t;

    /* Direct empty-range create (f == t). */
    {
        string_t const source("ab");
        string_t const empty = traits_t::create(source.begin(), source.begin());

        TEST_INT_EQ(0, static_cast<int>(empty.size()));
        TEST_BOOLEAN_EQ(true, empty.empty());
    }

    {
        string_t const source;
        string_t const empty = traits_t::create(source.end(), source.end());

        TEST_INT_EQ(0, static_cast<int>(empty.size()));
    }

    {
        simple_t const source("xy");
        view_t const empty = view_traits_t::create(source.begin(), source.begin());

        TEST_INT_EQ(0, static_cast<int>(empty.size()));
    }

    /* Preserve-blanks walks that must form empty tokens via create(). */
    {
        keep_char_tokeniser_t const tokens("::", ':');

        EXPECT_CHAR_TOKENS_(tokens, "", "");
    }

    {
        keep_char_tokeniser_t const tokens(":a:", ':');

        EXPECT_CHAR_TOKENS_(tokens, "", "a");
    }

    {
        keep_char_tokeniser_t const tokens("a::b", ':');

        EXPECT_CHAR_TOKENS_(tokens, "a", "", "b");
    }

    {
        keep_view_tokeniser_t const tokens(simple_t(":a::b:"), ':');
        keep_view_tokeniser_t::const_iterator it = tokens.begin();
        view_t const leading = *it;

        TEST_INT_EQ(0, static_cast<int>(leading.size()));

        ++it;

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
    }
}

static void TEST_char_AND_skip_blank_tokens()
{
    {
        skip_char_tokeniser_t const tokens("abc", ':');

        EXPECT_CHAR_TOKENS_(tokens, "abc");
        TEST_BOOLEAN_EQ(false, tokens.empty());
    }

    {
        skip_char_tokeniser_t const tokens("a:b:c", ':');

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        skip_char_tokeniser_t const tokens(":a::b:c::", ':');

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        skip_char_tokeniser_t const tokens("::::", ':');

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }

    {
        skip_char_tokeniser_t const tokens("a:b:", ':');

        EXPECT_CHAR_TOKENS_(tokens, "a", "b");
    }
}

static void TEST_char_AND_PRESERVE_BLANKS()
{
    {
        keep_char_tokeniser_t const tokens("a,b", ',');

        EXPECT_CHAR_TOKENS_(tokens, "a", "b");
    }

    {
        keep_char_tokeniser_t const tokens("a,,b", ',');

        EXPECT_CHAR_TOKENS_(tokens, "a", "", "b");
    }

    {
        keep_char_tokeniser_t const tokens(",a", ',');

        EXPECT_CHAR_TOKENS_(tokens, "", "a");
    }

    {
        /* One trailing delimiter: the final empty token is absent. */
        keep_char_tokeniser_t const tokens("a,", ',');

        EXPECT_CHAR_TOKENS_(tokens, "a");
    }

    {
        /* Two trailing delimiters: one empty token, between them. */
        keep_char_tokeniser_t const tokens("a,,", ',');

        EXPECT_CHAR_TOKENS_(tokens, "a", "");
    }

    {
        keep_char_tokeniser_t const tokens(",", ',');

        EXPECT_CHAR_TOKENS_(tokens, "");
    }

    {
        keep_char_tokeniser_t const tokens(",,,", ',');

        EXPECT_CHAR_TOKENS_(tokens, "", "", "");
    }

    {
        keep_char_tokeniser_t const tokens("abc", ',');

        EXPECT_CHAR_TOKENS_(tokens, "abc");
    }
}

static void TEST_DOCUMENTED_EXAMPLES()
{
    {
        skip_char_tokeniser_t const tokens(":abc::def:ghi:jkl::::::::::", ':');

        EXPECT_CHAR_TOKENS_(tokens, "abc", "def", "ghi", "jkl");
    }

    {
        /* Header sample. ostream would print ",abc,,def,ghi,jkl,,,,,,,,,,"
         * which is these 15 tokens, each followed by a comma.
         */
        keep_char_tokeniser_t const tokens(":abc::def:ghi:jkl::::::::::", ':');

        EXPECT_CHAR_TOKENS_(
            tokens
        ,   ""
        ,   "abc"
        ,   ""
        ,   "def"
        ,   "ghi"
        ,   "jkl"
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        ,   ""
        );
    }

    {
        skip_string_tokeniser_t const tokens(
            "\r\nabc\r\n\r\ndef\r\nghi\r\njkl\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n\r\n"
        ,   string_t("\r\n")
        );

        EXPECT_CHAR_TOKENS_(tokens, "abc", "def", "ghi", "jkl");
    }
}

static void TEST_string_AND_skip_blank_tokens()
{
    string_t const delim("XY");

    {
        skip_string_tokeniser_t const tokens("XYabcXYdefXY", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abc", "def");
    }

    {
        skip_string_tokeniser_t const tokens("abc", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abc");
    }

    {
        /* Full delimiter at the end, so the compare stays in range. */
        skip_string_tokeniser_t const tokens("abcXY", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abc");
    }

    {
        /* Second delimiter character mismatches, still in range. */
        skip_string_tokeniser_t const tokens("abXZc", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abXZc");
    }

    {
        skip_string_tokeniser_t const tokens("XYXY", delim);

        TEST_BOOLEAN_EQ(true, tokens.empty());
    }

    {
        /* Delimiter longer than the string; first character differs. */
        skip_string_tokeniser_t const tokens("hello", string_t("\r\n"));

        EXPECT_CHAR_TOKENS_(tokens, "hello");
    }
}

static void TEST_string_AND_PRESERVE_BLANKS()
{
    string_t const delim("::");

    {
        keep_string_tokeniser_t const tokens("::abc", delim);

        EXPECT_CHAR_TOKENS_(tokens, "", "abc");
    }

    {
        keep_string_tokeniser_t const tokens("abc::def", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abc", "def");
    }

    {
        keep_string_tokeniser_t const tokens("abc::::def", delim);

        EXPECT_CHAR_TOKENS_(tokens, "abc", "", "def");
    }

    {
        keep_string_tokeniser_t const tokens("a::", delim);

        EXPECT_CHAR_TOKENS_(tokens, "a");
    }

    {
        keep_string_tokeniser_t const tokens("a::::", delim);

        EXPECT_CHAR_TOKENS_(tokens, "a", "");
    }

    {
        keep_string_tokeniser_t const tokens("::", delim);

        EXPECT_CHAR_TOKENS_(tokens, "");
    }

    {
        keep_string_tokeniser_t const tokens("xxAxx", string_t("xx"));

        EXPECT_CHAR_TOKENS_(tokens, "", "A");
    }

    {
        keep_string_tokeniser_t const tokens("aaaa", string_t("aa"));

        EXPECT_CHAR_TOKENS_(tokens, "", "");
    }
}

static void TEST_string_AND_near_miss_search()
{
    /* Long almost-matches: each "aaaab" shares a four-character prefix
     * with the delimiter "aaaac". find_delimiter (std::search) must still
     * locate only real delimiter hits.
     */
    string_t const delim("aaaac");
    string_t       source;

    { for (int i = 0; i != 8; ++i)
    {
        source += "aaaab";
    }}

    source += "aaaac";
    source += "TOKEN";
    source += "aaaac";
    source += "TAIL";

    {
        skip_string_tokeniser_t const tokens(source, delim);

        EXPECT_CHAR_TOKENS_(tokens, "aaaabaaaabaaaabaaaabaaaabaaaabaaaabaaaab", "TOKEN", "TAIL");
    }

    {
        keep_string_tokeniser_t const tokens(source, delim);

        EXPECT_CHAR_TOKENS_(tokens, "aaaabaaaabaaaabaaaabaaaabaaaabaaaabaaaab", "TOKEN", "TAIL");
    }
}

static void TEST_string_AND_overlapping_delimiter()
{
    string_t const delim("aa");

    {
        skip_string_tokeniser_t const tokens("aaXaaYaa", delim);

        EXPECT_CHAR_TOKENS_(tokens, "X", "Y");
    }

    {
        keep_string_tokeniser_t const tokens("aaaa", delim);

        EXPECT_CHAR_TOKENS_(tokens, "", "");
    }

    {
        /* "aa" matches at index 1; the leftover trailing 'a' is its own
         * token (not a delimiter).
         */
        keep_string_tokeniser_t const tokens("baaa", delim);

        EXPECT_CHAR_TOKENS_(tokens, "b", "a");
    }

    {
        skip_string_tokeniser_t const tokens("baaa", delim);

        EXPECT_CHAR_TOKENS_(tokens, "b", "a");
    }
}

static void TEST_string_AND_prefix_at_end()
{
    typedef stlsoft::basic_string_view<char>                view_t;
    typedef stlsoft::string_tokeniser<
        view_t
    ,   string_t
    ,   stlsoft::skip_blank_tokens<true>
    ,   string_t
    >                                                       tokeniser_t;
    typedef stlsoft::string_tokeniser_type_traits<
        view_t
    ,   string_t
    >                                                       traits_t;
    typedef stlsoft::string_tokeniser_comparator<
        string_t
    ,   view_t
    ,   traits_t
    >                                                       comparator_t;

    string_t const delim("XY");

    /* Neighbour does not complete the delimiter: the sequence is one token. */
    {
        char const buf[] = { 'a', 'b', 'X', 'Z', 'Z' };
        tokeniser_t const           tokens(buf, 3u, delim);
        tokeniser_t::const_iterator const it = tokens.begin();
        string_t const              token = *it;

        TEST_BOOLEAN_EQ(false, it == tokens.end());
        TEST_INT_EQ(3, static_cast<int>(token.size()));
        TEST_CHAR_EQ('a', token[0]);
        TEST_CHAR_EQ('b', token[1]);
        TEST_CHAR_EQ('X', token[2]);
    }

    /* Neighbour completes "XY" past the sequence end. A bounded compare
     * leaves one token, "abX". The unbounded compare matches and yields
     * "ab".
     */
    {
        char const buf[] = { 'a', 'b', 'X', 'Y', 'Z' };
        tokeniser_t const           tokens(buf, 3u, delim);
        tokeniser_t::const_iterator const it = tokens.begin();
        string_t const              token = *it;

        TEST_BOOLEAN_EQ(false, it == tokens.end());
        TEST_INT_EQ(3, static_cast<int>(token.size()));
        if (3 == static_cast<int>(token.size()))
        {
            TEST_CHAR_EQ('a', token[0]);
            TEST_CHAR_EQ('b', token[1]);
            TEST_CHAR_EQ('X', token[2]);
        }
    }

    {
        char const buf[] = { 'a', 'b', 'X', 'Y', 'Z' };
        view_t const source(buf, 3u);
        view_t::const_iterator at_x = source.begin() + 2;

        TEST_BOOLEAN_EQ(true, comparator_t::not_equal(delim, at_x, source.end()));
    }
}

static void TEST_CONSTRUCTORS()
{
    {
        string_t        source("a:b:c");
        skip_char_tokeniser_t const tokens(source, ':');

        source = "mutated";

        EXPECT_CHAR_TOKENS_(tokens, "a", "b", "c");
    }

    {
        char const data[] = { 'a', '\0', 'b', ':', 'c' };
        skip_char_tokeniser_t const tokens(data, 5u, ':');
        std::vector<string_t> actual;

        actual.assign(tokens.begin(), tokens.end());

        TEST_INT_EQ(2, static_cast<int>(actual.size()));

        if (2 == actual.size())
        {
            TEST_INT_EQ(3, static_cast<int>(actual[0].size()));
            TEST_CHAR_EQ('a', actual[0][0]);
            TEST_CHAR_EQ('\0', actual[0][1]);
            TEST_CHAR_EQ('b', actual[0][2]);
            TEST_MS_EQ("c", actual[1].c_str());
        }
    }

    {
        char const source[] = "x:yy:z";
        skip_char_tokeniser_t const tokens(source + 0, source + 6, ':');

        EXPECT_CHAR_TOKENS_(tokens, "x", "yy", "z");
    }

    {
        stlsoft::basic_simple_string<char> const shimmed("p:q");
        skip_char_tokeniser_t const tokens(shimmed, ':');

        EXPECT_CHAR_TOKENS_(tokens, "p", "q");
    }

    {
        skip_char_tokeniser_t const original("a:b", ':');
        skip_char_tokeniser_t const copy(original);

        EXPECT_CHAR_TOKENS_(copy, "a", "b");
        EXPECT_CHAR_TOKENS_(original, "a", "b");
    }
}

static void TEST_ITERATORS()
{
    skip_char_tokeniser_t const tokens("a:b:c", ':');
    skip_char_tokeniser_t::const_iterator const begin = tokens.begin();
    skip_char_tokeniser_t::const_iterator const end = tokens.end();
    skip_char_tokeniser_t::const_iterator it = begin;
    skip_char_tokeniser_t::const_iterator copy(begin);

    TEST_BOOLEAN_EQ(false, begin == end);
    TEST_BOOLEAN_EQ(true, begin != end);
    TEST_MS_EQ("a", (*it).c_str());

    copy = it;
    ++it;

    TEST_MS_EQ("b", (*it).c_str());
    TEST_MS_EQ("a", (*copy).c_str());
    TEST_BOOLEAN_EQ(false, it == copy);

    {
        skip_char_tokeniser_t::const_iterator post = it++;

        TEST_MS_EQ("b", (*post).c_str());
        TEST_MS_EQ("c", (*it).c_str());
    }

    ++it;

    TEST_BOOLEAN_EQ(true, it == end);

    {
        std::vector<string_t> first;
        std::vector<string_t> second;

        first.assign(tokens.begin(), tokens.end());
        second.assign(tokens.begin(), tokens.end());

        TEST_INT_EQ(static_cast<int>(first.size()), static_cast<int>(second.size()));

        { for (size_t i = 0; i != first.size() && i != second.size(); ++i)
        {
            TEST_MS_EQ(first[i].c_str(), second[i].c_str());
        }}

        TEST_INT_EQ(3, static_cast<int>(std::distance(tokens.begin(), tokens.end())));
    }
}

static void TEST_ITERATORS_default_constructed()
{
    /* Default construction value-initialises the underlying iterators. */
    {
        skip_char_tokeniser_t::const_iterator it;
        skip_char_tokeniser_t::const_iterator it2;

        TEST_BOOLEAN_EQ(true, it == it2);

        skip_char_tokeniser_t const tokens("a:b", ':');
        it = tokens.begin();

        TEST_MS_EQ("a", (*it).c_str());
        TEST_BOOLEAN_EQ(true, it == tokens.begin());
    }

    /* Pointer-iterator sequence types lock the same post-conditions. */
    {
        typedef stlsoft::basic_simple_string<char>          simple_t;
        typedef stlsoft::string_tokeniser<
            simple_t
        ,   char
        >                                                   tokeniser_t;

        tokeniser_t::const_iterator it;
        tokeniser_t::const_iterator it2;

        TEST_BOOLEAN_EQ(true, it == it2);

        tokeniser_t const tokens(simple_t("x:y"), ':');
        it = tokens.begin();

        TEST_MS_EQ("x", (*it).c_str());
    }

    {
        typedef stlsoft::basic_string_view<char>            view_t;
        typedef stlsoft::string_tokeniser<
            view_t
        ,   char
        ,   stlsoft::skip_blank_tokens<true>
        ,   string_t
        >                                                   tokeniser_t;

        tokeniser_t::const_iterator it;
        tokeniser_t::const_iterator it2;

        TEST_BOOLEAN_EQ(true, it == it2);

        char const buf[] = { 'p', ':', 'q' };
        tokeniser_t const tokens(buf, 3u, ':');
        it = tokens.begin();

        TEST_MS_EQ("p", (*it).c_str());
    }
}

static void TEST_operator_star_returns_mutable_value()
{
    skip_char_tokeniser_t const tokens("a:b", ':');
    skip_char_tokeniser_t::const_iterator const it = tokens.begin();

    /* operator* returns V by value, not const V, so the caller can move
     * the token.
     */
    TEST_BOOLEAN_EQ(true, (std::is_same<string_t, decltype(*it)>::value));
}

static void TEST_string_tokeniser_ignore_blanks()
{
    typedef stlsoft::string_tokeniser<
        string_t
    ,   char
    ,   stlsoft::string_tokeniser_ignore_blanks<true>
    >                                                       skip_t;
    typedef stlsoft::string_tokeniser<
        string_t
    ,   char
    ,   stlsoft::string_tokeniser_ignore_blanks<false>
    >                                                       keep_t;

    {
        skip_t const tokens(":a::b:", ':');

        EXPECT_CHAR_TOKENS_(tokens, "a", "b");
    }

    {
        keep_t const tokens("a,,", ',');

        EXPECT_CHAR_TOKENS_(tokens, "a", "");
    }
}

static void TEST_string_AND_view()
{
    typedef stlsoft::basic_simple_string<char>              string_t;
    typedef stlsoft::basic_string_view<char>                view_t;
    typedef stlsoft::string_tokeniser<
        string_t
    ,   char
    ,   stlsoft::skip_blank_tokens<true>
    ,   view_t
    >                                                       tokeniser_t;

    string_t const source("a:bb:c");
    tokeniser_t const tokens(source, ':');
    tokeniser_t::const_iterator it = tokens.begin();
    view_t const first = *it;

    TEST_INT_EQ(1, static_cast<int>(first.size()));
    TEST_CHAR_EQ('a', first[0]);

    ++it;

    {
        view_t const second = *it;

        TEST_INT_EQ(2, static_cast<int>(second.size()));
        TEST_CHAR_EQ('b', second[0]);
        TEST_CHAR_EQ('b', second[1]);
    }

    ++it;

    {
        view_t const third = *it;

        TEST_INT_EQ(1, static_cast<int>(third.size()));
        TEST_CHAR_EQ('c', third[0]);
    }

    ++it;

    TEST_BOOLEAN_EQ(true, it == tokens.end());

    /* The first view still refers into the tokeniser's copy. */
    TEST_INT_EQ(1, static_cast<int>(first.size()));
    TEST_CHAR_EQ('a', first[0]);
}

static void TEST_wchar_t()
{
    typedef stlsoft::string_tokeniser<
        wstring_t
    ,   wchar_t
    >                                                       skip_t;
    typedef stlsoft::string_tokeniser<
        wstring_t
    ,   wchar_t
    ,   stlsoft::skip_blank_tokens<false>
    >                                                       keep_t;

    {
        skip_t const tokens(L"|abc||def|ghi|jkl||||||||||", L'|');

        EXPECT_WIDE_TOKENS_(tokens, L"abc", L"def", L"ghi", L"jkl");
    }

    {
        keep_t const tokens(L"a|", L'|');

        EXPECT_WIDE_TOKENS_(tokens, L"a");
    }

    {
        keep_t const tokens(L"|a||b", L'|');

        EXPECT_WIDE_TOKENS_(tokens, L"", L"a", L"", L"b");
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

