/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/slice_functions/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::left_view()`, `right_view()`,
 *  `mid_view()`, `left()`, `right()`, and `mid()`.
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

#include <stlsoft/string/slice_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/string/simple_string.hpp>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_left_CONTAINERS();
    static void TEST_left_view_C_STRING();
    static void TEST_left_view_simple_string();
    static void TEST_left_view_simple_wstring();
    static void TEST_left_view_std_string();
    static void TEST_left_view_std_wstring();
    static void TEST_mid_CONTAINERS();
    static void TEST_mid_view();
    static void TEST_right_CONTAINERS();
    static void TEST_right_view();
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
        XTESTS_RUN_CASE(TEST_left_CONTAINERS);
        XTESTS_RUN_CASE(TEST_left_view_C_STRING);
        XTESTS_RUN_CASE(TEST_left_view_simple_string);
        XTESTS_RUN_CASE(TEST_left_view_simple_wstring);
        XTESTS_RUN_CASE(TEST_left_view_std_string);
        XTESTS_RUN_CASE(TEST_left_view_std_wstring);
        XTESTS_RUN_CASE(TEST_mid_CONTAINERS);
        XTESTS_RUN_CASE(TEST_mid_view);
        XTESTS_RUN_CASE(TEST_right_CONTAINERS);
        XTESTS_RUN_CASE(TEST_right_view);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

#define TEST_VIEW_A_(view, expected) \
    \
    do \
    { \
        TEST_INT_EQ( \
            static_cast<int>(strlen(expected)) \
        ,   static_cast<int>((view).size()) \
        ); \
        if (0 == (view).size()) \
        { \
            TEST_BOOLEAN_TRUE((view).empty()); \
        } \
        else \
        { \
            TEST_BOOLEAN_FALSE((view).empty()); \
        } \
        TEST_MS_EQ_N((expected), (view).data(), (view).size()); \
    } while (0)

#define TEST_VIEW_W_(view, expected) \
    \
    do \
    { \
        TEST_INT_EQ( \
            static_cast<int>(wcslen(expected)) \
        ,   static_cast<int>((view).size()) \
        ); \
        if (0 == (view).size()) \
        { \
            TEST_BOOLEAN_TRUE((view).empty()); \
        } \
        else \
        { \
            TEST_BOOLEAN_FALSE((view).empty()); \
        } \
        TEST_WS_EQ_N((expected), (view).data(), (view).size()); \
    } while (0)

#define TEST_LEFT_VIEW_A_LADDER_(source) \
    \
    do \
    { \
        TEST_VIEW_A_(stlsoft::left_view((source), 0u), ""); \
        TEST_VIEW_A_(stlsoft::left_view((source), 1u), "a"); \
        TEST_VIEW_A_(stlsoft::left_view((source), 2u), "ab"); \
        TEST_VIEW_A_(stlsoft::left_view((source), 3u), "abc"); \
        { for (size_t i_ = 4; i_ != 20; ++i_) \
        { \
            TEST_VIEW_A_(stlsoft::left_view((source), i_), "abc"); \
        }} \
    } while (0)

#define TEST_LEFT_VIEW_W_LADDER_(source) \
    \
    do \
    { \
        TEST_VIEW_W_(stlsoft::left_view((source), 0u), L""); \
        TEST_VIEW_W_(stlsoft::left_view((source), 1u), L"a"); \
        TEST_VIEW_W_(stlsoft::left_view((source), 2u), L"ab"); \
        TEST_VIEW_W_(stlsoft::left_view((source), 3u), L"abc"); \
        { for (size_t i_ = 4; i_ != 20; ++i_) \
        { \
            TEST_VIEW_W_(stlsoft::left_view((source), i_), L"abc"); \
        }} \
    } while (0)

static void TEST_left_CONTAINERS()
{
    TEST_MS_EQ("", stlsoft::left(std::string(), 0u).c_str());
    TEST_MS_EQ("", stlsoft::left(std::string("abc"), 0u).c_str());
    TEST_MS_EQ("a", stlsoft::left(std::string("abc"), 1u).c_str());
    TEST_MS_EQ("ab", stlsoft::left(std::string("abc"), 2u).c_str());
    TEST_MS_EQ("abc", stlsoft::left(std::string("abc"), 3u).c_str());
    TEST_MS_EQ("abc", stlsoft::left(std::string("abc"), 20u).c_str());

    TEST_MS_EQ("a", stlsoft::left("abc", 1u).c_str());
    TEST_MS_EQ("abc", stlsoft::left("abc", 20u).c_str());
    TEST_WS_EQ(L"ab", stlsoft::left(L"abc", 2u).c_str());
}

static void TEST_left_view_C_STRING()
{
    {
        char const source[] = "";

        TEST_VIEW_A_(stlsoft::left_view(source, 0u), "");
        TEST_VIEW_A_(stlsoft::left_view(static_cast<char const*>(source), 0u), "");
    }

    {
        char const source[] = "abc";

        TEST_LEFT_VIEW_A_LADDER_(source);
        TEST_LEFT_VIEW_A_LADDER_(static_cast<char const*>(source));
    }

    {
        wchar_t const source[] = L"abc";

        TEST_LEFT_VIEW_W_LADDER_(source);
        TEST_LEFT_VIEW_W_LADDER_(static_cast<wchar_t const*>(source));
    }
}

static void TEST_left_view_simple_string()
{
    TEST_VIEW_A_(stlsoft::left_view(stlsoft::simple_string(), 0u), "");
    TEST_LEFT_VIEW_A_LADDER_(stlsoft::simple_string("abc"));
}

static void TEST_left_view_simple_wstring()
{
    TEST_VIEW_W_(stlsoft::left_view(stlsoft::simple_wstring(), 0u), L"");
    TEST_LEFT_VIEW_W_LADDER_(stlsoft::simple_wstring(L"abc"));
}

static void TEST_left_view_std_string()
{
    TEST_VIEW_A_(stlsoft::left_view(std::string(), 0u), "");
    TEST_LEFT_VIEW_A_LADDER_(std::string("abc"));
}

static void TEST_left_view_std_wstring()
{
    TEST_VIEW_W_(stlsoft::left_view(std::wstring(), 0u), L"");
    TEST_LEFT_VIEW_W_LADDER_(std::wstring(L"abc"));
}

static void TEST_mid_CONTAINERS()
{
    TEST_MS_EQ("", stlsoft::mid(std::string("abc"), 0u, 0u).c_str());
    TEST_MS_EQ("a", stlsoft::mid(std::string("abc"), 0u, 1u).c_str());
    TEST_MS_EQ("bc", stlsoft::mid(std::string("abc"), 1u, 2u).c_str());
    TEST_MS_EQ("c", stlsoft::mid(std::string("abc"), 2u, 20u).c_str());
    TEST_MS_EQ("", stlsoft::mid(std::string("abc"), 20u, 1u).c_str());

    TEST_MS_EQ("bc", stlsoft::mid("abc", 1u, 2u).c_str());
    TEST_WS_EQ(L"bc", stlsoft::mid(L"abc", 1u, 2u).c_str());
}

static void TEST_mid_view()
{
    TEST_VIEW_A_(stlsoft::mid_view("abc", 0u, 0u), "");
    TEST_VIEW_A_(stlsoft::mid_view("abc", 0u, 1u), "a");
    TEST_VIEW_A_(stlsoft::mid_view("abc", 1u, 2u), "bc");
    TEST_VIEW_A_(stlsoft::mid_view("abc", 2u, 20u), "c");
    TEST_VIEW_A_(stlsoft::mid_view("abc", 20u, 1u), "");
    TEST_VIEW_A_(stlsoft::mid_view(std::string("abc"), 1u, 1u), "b");
    TEST_VIEW_W_(stlsoft::mid_view(L"abc", 1u, 2u), L"bc");
    TEST_VIEW_W_(stlsoft::mid_view(std::wstring(L"abc"), 0u, 2u), L"ab");
}

static void TEST_right_CONTAINERS()
{
    TEST_MS_EQ("", stlsoft::right(std::string("abc"), 0u).c_str());
    TEST_MS_EQ("c", stlsoft::right(std::string("abc"), 1u).c_str());
    TEST_MS_EQ("bc", stlsoft::right(std::string("abc"), 2u).c_str());
    TEST_MS_EQ("abc", stlsoft::right(std::string("abc"), 3u).c_str());
    TEST_MS_EQ("abc", stlsoft::right(std::string("abc"), 20u).c_str());

    TEST_MS_EQ("bc", stlsoft::right("abc", 2u).c_str());
    TEST_WS_EQ(L"c", stlsoft::right(L"abc", 1u).c_str());
}

static void TEST_right_view()
{
    TEST_VIEW_A_(stlsoft::right_view("", 0u), "");
    TEST_VIEW_A_(stlsoft::right_view("abc", 0u), "");
    TEST_VIEW_A_(stlsoft::right_view("abc", 1u), "c");
    TEST_VIEW_A_(stlsoft::right_view("abc", 2u), "bc");
    TEST_VIEW_A_(stlsoft::right_view("abc", 3u), "abc");
    TEST_VIEW_A_(stlsoft::right_view("abc", 20u), "abc");
    TEST_VIEW_A_(stlsoft::right_view(std::string("abc"), 2u), "bc");
    TEST_VIEW_W_(stlsoft::right_view(L"abc", 2u), L"bc");
    TEST_VIEW_W_(stlsoft::right_view(std::wstring(L"abc"), 1u), L"c");
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

