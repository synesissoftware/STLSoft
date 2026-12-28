/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterator/eraser_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::eraser()`.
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

#include <stlsoft/iterator/eraser_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/iterators/string_concatenator_iterator.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>
#include <deque>
#include <iterator>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_deque();
    static void TEST_list();
    static void TEST_map();
    static void TEST_set();
    static void TEST_vector();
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
        XTESTS_RUN_CASE(TEST_deque);
        XTESTS_RUN_CASE(TEST_list);
        XTESTS_RUN_CASE(TEST_map);
        XTESTS_RUN_CASE(TEST_set);
        XTESTS_RUN_CASE(TEST_vector);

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

    static char const* STRINGS[] =
    {
        "abc",
        "def",
        "ghi",
        "jkl",
    };

    template <typename I>
    string_t
    cat(
        I   from
    ,   I   to
    )
    {
        string_t r;

        std::copy(from, to, stlsoft::string_concatenator(r, ""));

        return r;
    }


static void TEST_deque()
{
    std::deque<string_t> c;

    std::copy(
        STRINGS
    ,   STRINGS + STLSOFT_NUM_ELEMENTS(STRINGS)
    ,   std::back_inserter(c)
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abc", c[0].c_str());
    TEST_MS_EQ("def", c[1].c_str());
    TEST_MS_EQ("ghi", c[2].c_str());
    TEST_MS_EQ("jkl", c[3].c_str());
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(r.begin(), r.end(), stlsoft::eraser(c));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ("abc", c[0].c_str());
    TEST_MS_EQ("ghi", c[1].c_str());
    TEST_MS_EQ("jkl", c[2].c_str());
    TEST_MS_EQ("abcghijkl", cat(c.begin(), c.end()).c_str());
}

static void TEST_list()
{
    std::list<string_t> c;

    std::copy(
        STRINGS
    ,   STRINGS + STLSOFT_NUM_ELEMENTS(STRINGS)
    ,   std::back_inserter(c)
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(r.begin(), r.end(), stlsoft::eraser(c));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ("abcghijkl", cat(c.begin(), c.end()).c_str());
}

static void TEST_map()
{
    std::map<string_t, string_t> c;

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(STRINGS); ++i)
    {
        c.insert(std::make_pair(STRINGS[i], STRINGS[i]));
    }}

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(r.begin(), r.end(), stlsoft::eraser(c));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_BOOLEAN_TRUE(c.end() != c.find("abc"));
    TEST_BOOLEAN_TRUE(c.end() == c.find("def"));
    TEST_BOOLEAN_TRUE(c.end() != c.find("ghi"));
    TEST_BOOLEAN_TRUE(c.end() != c.find("jkl"));
}

static void TEST_set()
{
    std::set<string_t> c;

    std::copy(
        STRINGS
    ,   STRINGS + STLSOFT_NUM_ELEMENTS(STRINGS)
    ,   std::inserter(c, c.end())
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(r.begin(), r.end(), stlsoft::eraser(c));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ("abcghijkl", cat(c.begin(), c.end()).c_str());
}

static void TEST_vector()
{
    std::vector<string_t> c;

    std::copy(
        STRINGS
    ,   STRINGS + STLSOFT_NUM_ELEMENTS(STRINGS)
    ,   std::back_inserter(c)
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abc", c[0].c_str());
    TEST_MS_EQ("def", c[1].c_str());
    TEST_MS_EQ("ghi", c[2].c_str());
    TEST_MS_EQ("jkl", c[3].c_str());
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(r.begin(), r.end(), stlsoft::eraser(c));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ("abc", c[0].c_str());
    TEST_MS_EQ("ghi", c[1].c_str());
    TEST_MS_EQ("jkl", c[2].c_str());
    TEST_MS_EQ("abcghijkl", cat(c.begin(), c.end()).c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

