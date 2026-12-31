/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterator/string_insert_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::string_inserter()`.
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

#include <stlsoft/iterator/string_insert_iterator.hpp>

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
#include <set>
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_EMPTY_COPY();
    static void TEST_EMPTY_STRING();
    static void TEST_FIVE();
    static void TEST_INTERNAL_DUPLICATE_EMPTY();
    static void TEST_LEADING_AND_TRAILING_DUPLICATE_EMPTY();
    static void TEST_LEADING_DUPLICATE_EMPTY();
    static void TEST_SINGLE();
    static void TEST_TRAILING_DUPLICATE_EMPTY();
    static void TEST_TWO();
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
        XTESTS_RUN_CASE(TEST_EMPTY_COPY);
        XTESTS_RUN_CASE(TEST_EMPTY_STRING);
        XTESTS_RUN_CASE(TEST_FIVE);
        XTESTS_RUN_CASE(TEST_INTERNAL_DUPLICATE_EMPTY);
        XTESTS_RUN_CASE(TEST_LEADING_AND_TRAILING_DUPLICATE_EMPTY);
        XTESTS_RUN_CASE(TEST_LEADING_DUPLICATE_EMPTY);
        XTESTS_RUN_CASE(TEST_SINGLE);
        XTESTS_RUN_CASE(TEST_TRAILING_DUPLICATE_EMPTY);
        XTESTS_RUN_CASE(TEST_TWO);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef std::string         string_t;
    typedef std::set<string_t>  strings_t;


static void TEST_EMPTY_COPY()
{
    char const* const strings[] =
    {
        "",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + 0
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(0u, r.size()));
}

static void TEST_EMPTY_STRING()
{
    char const* const strings[] =
    {
        "",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(1u, r.size()));
    TEST_MS_EQ("", r.begin()->c_str());
}

static void TEST_FIVE()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "d",
        "e",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(5u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("a", i->c_str());
    ++i;
    TEST_MS_EQ("b", i->c_str());
    ++i;
    TEST_MS_EQ("c", i->c_str());
    ++i;
    TEST_MS_EQ("d", i->c_str());
    ++i;
    TEST_MS_EQ("e", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}

static void TEST_INTERNAL_DUPLICATE_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "",
        "",
        "e",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(4u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("", i->c_str());
    ++i;
    TEST_MS_EQ("a", i->c_str());
    ++i;
    TEST_MS_EQ("b", i->c_str());
    ++i;
    TEST_MS_EQ("e", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}

static void TEST_LEADING_AND_TRAILING_DUPLICATE_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "b",
        "c",
        "d",
        "",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(4u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("", i->c_str());
    ++i;
    TEST_MS_EQ("b", i->c_str());
    ++i;
    TEST_MS_EQ("c", i->c_str());
    ++i;
    TEST_MS_EQ("d", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}

static void TEST_LEADING_DUPLICATE_EMPTY()
{
    char const* const strings[] =
    {
        "",
        "",
        "c",
        "d",
        "e",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(4u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("", i->c_str());
    ++i;
    TEST_MS_EQ("c", i->c_str());
    ++i;
    TEST_MS_EQ("d", i->c_str());
    ++i;
    TEST_MS_EQ("e", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}

static void TEST_SINGLE()
{
    char const* const strings[] =
    {
        "a",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(1u, r.size()));
    TEST_MS_EQ("a", r.begin()->c_str());
}

static void TEST_TRAILING_DUPLICATE_EMPTY()
{
    char const* const strings[] =
    {
        "a",
        "b",
        "c",
        "",
        "",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(4u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("", i->c_str());
    ++i;
    TEST_MS_EQ("a", i->c_str());
    ++i;
    TEST_MS_EQ("b", i->c_str());
    ++i;
    TEST_MS_EQ("c", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}

static void TEST_TWO()
{
    char const* const strings[] =
    {
        "a",
        "b",
    };
    strings_t r;

    std::copy(
        &strings[0]
    ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
    ,   stlsoft::string_inserter(r)
    );

    REQUIRE(TEST_INT_EQ(2u, r.size()));
    strings_t::const_iterator i = r.begin();
    TEST_MS_EQ("a", i->c_str());
    ++i;
    TEST_MS_EQ("b", i->c_str());
    ++i;
    TEST_BOOLEAN_TRUE(stlsoft::apply_const(r).end() == i);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

