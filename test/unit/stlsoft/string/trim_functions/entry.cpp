/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/trim_functions/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::trim_left()`, `trim_right()`,
 *  `trim_all()`, and `remove_all()`.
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

#include <stlsoft/string/trim_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/string/simple_string.hpp>
#include <stlsoft/string/string_view.hpp>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CUSTOM_TRIM_CHARS();
    static void TEST_DEFAULT_WHITESPACE_KINDS();
    static void TEST_RETURN_REFERENCE();
    static void TEST_WHITESPACE_ONLY();
    static void TEST_remove_all_CUSTOM();
    static void TEST_remove_all_DEFAULT();
    static void TEST_simple_string_DEFAULT_WHITESPACE();
    static void TEST_std_string_CRLF();
    static void TEST_std_string_DEFAULT_WHITESPACE();
    static void TEST_string_view_C_STRING();
    static void TEST_string_view_EMBEDDED();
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
        XTESTS_RUN_CASE(TEST_CUSTOM_TRIM_CHARS);
        XTESTS_RUN_CASE(TEST_DEFAULT_WHITESPACE_KINDS);
        XTESTS_RUN_CASE(TEST_RETURN_REFERENCE);
        XTESTS_RUN_CASE(TEST_WHITESPACE_ONLY);
        XTESTS_RUN_CASE(TEST_remove_all_CUSTOM);
        XTESTS_RUN_CASE(TEST_remove_all_DEFAULT);
        XTESTS_RUN_CASE(TEST_simple_string_DEFAULT_WHITESPACE);
        XTESTS_RUN_CASE(TEST_std_string_CRLF);
        XTESTS_RUN_CASE(TEST_std_string_DEFAULT_WHITESPACE);
        XTESTS_RUN_CASE(TEST_string_view_C_STRING);
        XTESTS_RUN_CASE(TEST_string_view_EMBEDDED);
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
typedef stlsoft::simple_string                                  simple_string_t;
typedef stlsoft::string_view                                    view_t;


#define TEST_TRIM_STD_(input, e_left, e_right, e_all) \
    \
    do \
    { \
        string_t left_((input)); \
        string_t right_((input)); \
        string_t all_((input)); \
        \
        stlsoft::trim_left(left_); \
        stlsoft::trim_right(right_); \
        stlsoft::trim_all(all_); \
        \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_left)) \
        ,   static_cast<int>(left_.size()) \
        ); \
        TEST_MS_EQ((e_left), left_.c_str()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_right)) \
        ,   static_cast<int>(right_.size()) \
        ); \
        TEST_MS_EQ((e_right), right_.c_str()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_all)) \
        ,   static_cast<int>(all_.size()) \
        ); \
        TEST_MS_EQ((e_all), all_.c_str()); \
    } while (0)

#define TEST_TRIM_SIMPLE_(input, e_left, e_right, e_all) \
    \
    do \
    { \
        simple_string_t left_((input)); \
        simple_string_t right_((input)); \
        simple_string_t all_((input)); \
        \
        stlsoft::trim_left(left_); \
        stlsoft::trim_right(right_); \
        stlsoft::trim_all(all_); \
        \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_left)) \
        ,   static_cast<int>(left_.size()) \
        ); \
        TEST_MS_EQ((e_left), left_.c_str()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_right)) \
        ,   static_cast<int>(right_.size()) \
        ); \
        TEST_MS_EQ((e_right), right_.c_str()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_all)) \
        ,   static_cast<int>(all_.size()) \
        ); \
        TEST_MS_EQ((e_all), all_.c_str()); \
    } while (0)

#define TEST_TRIM_VIEW_(view, e_left, e_right, e_all) \
    \
    do \
    { \
        view_t left_((view)); \
        view_t right_((view)); \
        view_t all_((view)); \
        \
        stlsoft::trim_left(left_); \
        stlsoft::trim_right(right_); \
        stlsoft::trim_all(all_); \
        \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_left)) \
        ,   static_cast<int>(left_.size()) \
        ); \
        TEST_MS_EQ_N((e_left), left_.data(), left_.size()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_right)) \
        ,   static_cast<int>(right_.size()) \
        ); \
        TEST_MS_EQ_N((e_right), right_.data(), right_.size()); \
        TEST_INT_EQ( \
            static_cast<int>(strlen(e_all)) \
        ,   static_cast<int>(all_.size()) \
        ); \
        TEST_MS_EQ_N((e_all), all_.data(), all_.size()); \
    } while (0)


static void TEST_CUSTOM_TRIM_CHARS()
{
    string_t s("xxabxcx");

    stlsoft::trim_left(s, "x");
    TEST_MS_EQ("abxcx", s.c_str());

    s = "xxabxcx";
    stlsoft::trim_right(s, "x");
    TEST_MS_EQ("xxabxc", s.c_str());

    s = "xxabxcx";
    stlsoft::trim_all(s, "x");
    TEST_MS_EQ("abxc", s.c_str());

    s = "**hello**";
    stlsoft::trim_all(s, "*");
    TEST_MS_EQ("hello", s.c_str());
}

static void TEST_DEFAULT_WHITESPACE_KINDS()
{
    TEST_TRIM_STD_("\nabc\n", "abc\n", "\nabc", "abc");
    TEST_TRIM_STD_("\rabc\r", "abc\r", "\rabc", "abc");
    TEST_TRIM_STD_("\tabc\t", "abc\t", "\tabc", "abc");
    TEST_TRIM_STD_("\vabc\v", "abc\v", "\vabc", "abc");
    TEST_TRIM_STD_(" \nabc\r\t", "abc\r\t", " \nabc", "abc");
}

static void TEST_RETURN_REFERENCE()
{
    string_t s(" abc ");
    string_t* const p = &s;

    TEST_BOOLEAN_TRUE(p == &stlsoft::trim_left(s));
    TEST_MS_EQ("abc ", s.c_str());

    s = " abc ";
    TEST_BOOLEAN_TRUE(p == &stlsoft::trim_right(s));
    TEST_MS_EQ(" abc", s.c_str());

    s = " abc ";
    TEST_BOOLEAN_TRUE(p == &stlsoft::trim_all(s));
    TEST_MS_EQ("abc", s.c_str());

    s = "a b c";
    TEST_BOOLEAN_TRUE(p == &stlsoft::remove_all(s));
    TEST_MS_EQ("abc", s.c_str());
}

static void TEST_WHITESPACE_ONLY()
{
    TEST_TRIM_STD_("", "", "", "");
    TEST_TRIM_STD_(" ", "", "", "");
    TEST_TRIM_STD_("\t\n\r\v ", "", "", "");
    TEST_TRIM_SIMPLE_(" ", "", "", "");
    TEST_TRIM_VIEW_(view_t(" "), "", "", "");
}

static void TEST_remove_all_CUSTOM()
{
    string_t s("xaxbxcxx");

    stlsoft::remove_all(s, "x");
    TEST_INT_EQ(3, static_cast<int>(s.size()));
    TEST_MS_EQ("abc", s.c_str());

    simple_string_t ss("xaxbxcxx");

    stlsoft::remove_all(ss, "x");
    TEST_INT_EQ(3, static_cast<int>(ss.size()));
    TEST_MS_EQ("abc", ss.c_str());
}

static void TEST_remove_all_DEFAULT()
{
    string_t s(" a\tb\nc ");

    stlsoft::remove_all(s);
    TEST_INT_EQ(3, static_cast<int>(s.size()));
    TEST_MS_EQ("abc", s.c_str());

    simple_string_t ss(" a\tb\nc ");

    stlsoft::remove_all(ss);
    TEST_INT_EQ(3, static_cast<int>(ss.size()));
    TEST_MS_EQ("abc", ss.c_str());

    string_t empty("");

    stlsoft::remove_all(empty);
    TEST_INT_EQ(0, static_cast<int>(empty.size()));
    TEST_MS_EQ("", empty.c_str());
}

static void TEST_simple_string_DEFAULT_WHITESPACE()
{
    TEST_TRIM_SIMPLE_("", "", "", "");
    TEST_TRIM_SIMPLE_("abc", "abc", "abc", "abc");
    TEST_TRIM_SIMPLE_("abc \t", "abc \t", "abc", "abc");
    TEST_TRIM_SIMPLE_(" \tabc", "abc", " \tabc", "abc");
    TEST_TRIM_SIMPLE_("abc def", "abc def", "abc def", "abc def");
    TEST_TRIM_SIMPLE_("\tabc def ", "abc def ", "\tabc def", "abc def");
}

static void TEST_std_string_CRLF()
{
    TEST_TRIM_STD_("\t abc", "abc", "\t abc", "abc");
    TEST_TRIM_STD_("abc\r\n ", "abc\r\n ", "abc", "abc");
    TEST_TRIM_STD_("\t abc\r\n ", "abc\r\n ", "\t abc", "abc");
}

static void TEST_std_string_DEFAULT_WHITESPACE()
{
    TEST_TRIM_STD_("", "", "", "");
    TEST_TRIM_STD_("abc", "abc", "abc", "abc");
    TEST_TRIM_STD_("abc \t", "abc \t", "abc", "abc");
    TEST_TRIM_STD_(" \tabc", "abc", " \tabc", "abc");
    TEST_TRIM_STD_("abc def", "abc def", "abc def", "abc def");
    TEST_TRIM_STD_("\tabc def ", "abc def ", "\tabc def", "abc def");
}

static void TEST_string_view_C_STRING()
{
    TEST_TRIM_VIEW_(view_t(""), "", "", "");
    TEST_TRIM_VIEW_(view_t("abc"), "abc", "abc", "abc");
    TEST_TRIM_VIEW_(view_t("abc \t"), "abc \t", "abc", "abc");
    TEST_TRIM_VIEW_(view_t(" \tabc"), "abc", " \tabc", "abc");
    TEST_TRIM_VIEW_(view_t("abc def"), "abc def", "abc def", "abc def");
    TEST_TRIM_VIEW_(
        view_t("\tabc def ")
    ,   "abc def "
    ,   "\tabc def"
    ,   "abc def"
    );
}

static void TEST_string_view_EMBEDDED()
{
    {
        static char const s_characters[] = "0123401234";
        view_t const str0(&s_characters[5], view_t::size_type(0));

        TEST_TRIM_VIEW_(str0, "", "", "");
    }

    {
        static char const s_characters[] = "01234abc01234";
        view_t const str0(&s_characters[5], view_t::size_type(3));

        TEST_TRIM_VIEW_(str0, "abc", "abc", "abc");
    }

    {
        static char const s_characters[] = "01234abc \t01234";
        view_t const str0(&s_characters[5], view_t::size_type(5));

        TEST_TRIM_VIEW_(str0, "abc \t", "abc", "abc");
    }

    {
        static char const s_characters[] = "01234\tabc01234";
        view_t const str0(&s_characters[5], view_t::size_type(4));

        TEST_TRIM_VIEW_(str0, "abc", "\tabc", "abc");
    }

    {
        static char const s_characters[] = "01234abc def01234";
        view_t const str0(&s_characters[5], view_t::size_type(7));

        TEST_TRIM_VIEW_(str0, "abc def", "abc def", "abc def");
    }

    {
        static char const s_characters[] = "01234\tabc def 01234";
        view_t const str0(&s_characters[5], view_t::size_type(9));

        TEST_TRIM_VIEW_(str0, "abc def ", "\tabc def", "abc def");
    }

    {
        static char const s_characters[] = "01234\t\t\t\t// Line 101234";
        view_t const str0(&s_characters[5], view_t::size_type(13));

        TEST_TRIM_VIEW_(str0, "// Line 1", "\t\t\t\t// Line 1", "// Line 1");
    }
}

static void TEST_wchar_t()
{
    {
        wstring_t left(L" \tabc ");
        wstring_t right(L" \tabc ");
        wstring_t all(L" \tabc ");

        stlsoft::trim_left(left);
        stlsoft::trim_right(right);
        stlsoft::trim_all(all);

        TEST_WS_EQ(L"abc ", left.c_str());
        TEST_WS_EQ(L" \tabc", right.c_str());
        TEST_WS_EQ(L"abc", all.c_str());
    }

    {
        wstring_t s(L" a b ");

        stlsoft::remove_all(s);
        TEST_WS_EQ(L"ab", s.c_str());
    }

    {
        wstring_t s(L"xxabcxx");

        stlsoft::trim_all(s, L"x");
        TEST_WS_EQ(L"abc", s.c_str());
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

