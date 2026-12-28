/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterators/string_concatenator_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::string_concatenator()`.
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

#include <stlsoft/iterators/string_concatenator_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ALWAYS_SEPARATE_EMPTY();
    static void TEST_ALWAYS_SEPARATE_FIVE();
    static void TEST_ALWAYS_SEPARATE_INTERNAL_EMPTY();
    static void TEST_ALWAYS_SEPARATE_LEADING_AND_TRAILING_EMPTY();
    static void TEST_ALWAYS_SEPARATE_LEADING_EMPTY();
    static void TEST_ALWAYS_SEPARATE_SINGLE();
    static void TEST_ALWAYS_SEPARATE_TRAILING_EMPTY();
    static void TEST_ALWAYS_SEPARATE_TWO();
    static void TEST_SKIP_EMPTY_EMPTY();
    static void TEST_SKIP_EMPTY_FIVE();
    static void TEST_SKIP_EMPTY_INTERNAL_EMPTY();
    static void TEST_SKIP_EMPTY_LEADING_AND_TRAILING_EMPTY();
    static void TEST_SKIP_EMPTY_LEADING_EMPTY();
    static void TEST_SKIP_EMPTY_SINGLE();
    static void TEST_SKIP_EMPTY_TRAILING_EMPTY();
    static void TEST_SKIP_EMPTY_TWO();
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
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_EMPTY);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_FIVE);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_INTERNAL_EMPTY);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_LEADING_AND_TRAILING_EMPTY);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_LEADING_EMPTY);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_SINGLE);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_TRAILING_EMPTY);
        XTESTS_RUN_CASE(TEST_ALWAYS_SEPARATE_TWO);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_EMPTY);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_FIVE);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_INTERNAL_EMPTY);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_LEADING_AND_TRAILING_EMPTY);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_LEADING_EMPTY);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_SINGLE);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_TRAILING_EMPTY);
        XTESTS_RUN_CASE(TEST_SKIP_EMPTY_TWO);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef std::string string_t;


static void TEST_ALWAYS_SEPARATE_EMPTY()
{
    char const* const strings[] =
    {
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_FIVE()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "d",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("a|b|c|d|e", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_INTERNAL_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "",
        "",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("a|b|||e", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_LEADING_AND_TRAILING_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "b",
        "c",
        "d",
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("|b|c|d|", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_LEADING_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "",
        "c",
        "d",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("||c|d|e", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_SINGLE()
{
    char const* const strings[] =
    {
        "a",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("a", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_TRAILING_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "",
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("a|b|c||", r.c_str());
}

static void TEST_ALWAYS_SEPARATE_TWO()
{
    char const* const strings[] =
    {
        "a",
        "b",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|", 1)
    );

    TEST_MS_EQ("a|b", r.c_str());
}

static void TEST_SKIP_EMPTY_EMPTY()
{
    char const* const strings[] =
    {
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("", r.c_str());
}

static void TEST_SKIP_EMPTY_FIVE()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "d",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("a|b|c|d|e", r.c_str());
}

static void TEST_SKIP_EMPTY_INTERNAL_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "",
        "",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("a|b|e", r.c_str());
}

static void TEST_SKIP_EMPTY_LEADING_AND_TRAILING_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "b",
        "c",
        "d",
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("b|c|d", r.c_str());
}

static void TEST_SKIP_EMPTY_LEADING_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "",
        "c",
        "d",
        "e",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("c|d|e", r.c_str());
}

static void TEST_SKIP_EMPTY_SINGLE()
{
    char const* const strings[] =
    {
        "a",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("a", r.c_str());
}

static void TEST_SKIP_EMPTY_TRAILING_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "",
        "",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("a|b|c", r.c_str());
}

static void TEST_SKIP_EMPTY_TWO()
{
    char const* const strings[] =
    {
        "a",
        "b",
    };
    string_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_concatenator(r, "|")
    );

    TEST_MS_EQ("a|b", r.c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


