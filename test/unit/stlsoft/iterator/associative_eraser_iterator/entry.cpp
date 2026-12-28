/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterator/associative_eraser_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::assoc_eraser()`.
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

#include <stlsoft/iterator/associative_eraser_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/iterators/associative_select_iterator.hpp>
#include <stlsoft/iterators/string_concatenator_iterator.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>
#include <iterator>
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

    static void TEST_map_HITS_AND_MISSES();
    static void TEST_map_PLAIN();
    static void TEST_multimap_HITS_AND_MISSES();
    static void TEST_set_HITS();
    static void TEST_set_HITS_AND_MISSES();
    static void TEST_set_MISSES();
    static void TEST_set_PLAIN();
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
        XTESTS_RUN_CASE(TEST_map_HITS_AND_MISSES);
        XTESTS_RUN_CASE(TEST_map_PLAIN);
        XTESTS_RUN_CASE(TEST_multimap_HITS_AND_MISSES);
        XTESTS_RUN_CASE(TEST_set_HITS);
        XTESTS_RUN_CASE(TEST_set_HITS_AND_MISSES);
        XTESTS_RUN_CASE(TEST_set_MISSES);
        XTESTS_RUN_CASE(TEST_set_PLAIN);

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

    static char const* CONTAINED_STRINGS[] =
    {
        "abc",
        "def",
        "ghi",
        "jkl",
    };

    static char const* ERASED_STRINGS[] =
    {
        "abc",
        "ghi",
        "mno",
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

    void
    fill_set(
        std::set<string_t>& c
    )
    {
        std::copy(
            CONTAINED_STRINGS
        ,   CONTAINED_STRINGS + STLSOFT_NUM_ELEMENTS(CONTAINED_STRINGS)
        ,   std::inserter(c, c.end())
        );
    }

    void
    fill_erase_list(
        std::vector<string_t>& r
    )
    {
        std::copy(
            ERASED_STRINGS
        ,   ERASED_STRINGS + STLSOFT_NUM_ELEMENTS(ERASED_STRINGS)
        ,   std::inserter(r, r.end())
        );
    }


static void TEST_map_HITS_AND_MISSES()
{
    std::map<string_t, int> c;

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(CONTAINED_STRINGS); ++i)
    {
        c[CONTAINED_STRINGS[i]] = int(i);
    }}

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ(
        "abcdefghijkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    size_t hits;
    size_t misses;

    std::copy(r.begin(), r.end(), stlsoft::assoc_eraser(c, &hits, &misses));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ(
        "abcghijkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );
    TEST_INT_EQ(1u, hits);
    TEST_INT_EQ(1u, misses);
}

static void TEST_map_PLAIN()
{
    std::map<string_t, int> c;

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(CONTAINED_STRINGS); ++i)
    {
        c[CONTAINED_STRINGS[i]] = int(i);
    }}

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ(
        "abcdefghijkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    std::copy(
        r.begin()
    ,   r.end()
    ,   stlsoft::assoc_eraser(
            c
        ,   static_cast<size_t*>(0)
        ,   static_cast<size_t*>(0)
        )
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(3u, c.size()));
    TEST_MS_EQ(
        "abcghijkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );
}

static void TEST_multimap_HITS_AND_MISSES()
{
    std::multimap<string_t, int> c;

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(CONTAINED_STRINGS); ++i)
    {
        c.insert(std::make_pair(CONTAINED_STRINGS[i], int(i)));
        c.insert(std::make_pair(CONTAINED_STRINGS[i], int(i) + 1));
    }}

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(8u, c.size()));
    TEST_MS_EQ(
        "abcabcdefdefghighijkljkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );

    std::vector<string_t> r;

    r.push_back("def");
    r.push_back("mno");

    size_t hits;
    size_t misses;

    std::copy(r.begin(), r.end(), stlsoft::assoc_eraser(c, &hits, &misses));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(6u, c.size()));
    TEST_MS_EQ(
        "abcabcghighijkljkl"
    ,   cat(
            stlsoft::assoc_select_first(c.begin())
        ,   stlsoft::assoc_select_first(c.end())
        ).c_str()
    );
    TEST_INT_EQ(2u, hits);
    TEST_INT_EQ(1u, misses);
}

static void TEST_set_HITS()
{
    std::set<string_t> c;

    fill_set(c);

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    fill_erase_list(r);

    size_t hits;

    std::copy(
        r.begin()
    ,   r.end()
    ,   stlsoft::assoc_eraser(c, &hits, static_cast<size_t*>(0))
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(2u, c.size()));
    TEST_MS_EQ("defjkl", cat(c.begin(), c.end()).c_str());
    TEST_INT_EQ(2u, hits);
}

static void TEST_set_HITS_AND_MISSES()
{
    std::set<string_t> c;

    fill_set(c);

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    fill_erase_list(r);

    size_t hits;
    size_t misses;

    std::copy(r.begin(), r.end(), stlsoft::assoc_eraser(c, &hits, &misses));

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(2u, c.size()));
    TEST_MS_EQ("defjkl", cat(c.begin(), c.end()).c_str());
    TEST_INT_EQ(2u, hits);
    TEST_INT_EQ(1u, misses);
}

static void TEST_set_MISSES()
{
    std::set<string_t> c;

    fill_set(c);

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    fill_erase_list(r);

    size_t misses;

    std::copy(
        r.begin()
    ,   r.end()
    ,   stlsoft::assoc_eraser(c, static_cast<size_t*>(0), &misses)
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(2u, c.size()));
    TEST_MS_EQ("defjkl", cat(c.begin(), c.end()).c_str());
    TEST_INT_EQ(1u, misses);
}

static void TEST_set_PLAIN()
{
    std::set<string_t> c;

    fill_set(c);

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(4u, c.size()));
    TEST_MS_EQ("abcdefghijkl", cat(c.begin(), c.end()).c_str());

    std::vector<string_t> r;

    fill_erase_list(r);

    std::copy(
        r.begin()
    ,   r.end()
    ,   stlsoft::assoc_eraser(
            c
        ,   static_cast<size_t*>(0)
        ,   static_cast<size_t*>(0)
        )
    );

    TEST_BOOLEAN_FALSE(c.empty());
    REQUIRE(TEST_INT_EQ(2u, c.size()));
    TEST_MS_EQ("defjkl", cat(c.begin(), c.end()).c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

