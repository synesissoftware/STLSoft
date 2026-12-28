/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterators/transform_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::transform_iterator`.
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

#include <stlsoft/iterators/transform_iterator.hpp>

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
#include <list>
#include <map>
#include <numeric>
#include <string>
#include <vector>

/* Standard C header files */
#include <stdio.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_deque();
    static void TEST_list();
    static void TEST_map();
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

    using stlsoft::uint64_t;

    struct int_to_int
    {
        typedef int result_type;

        int operator ()(int i) const
        {
            return i;
        }
    };

    struct int_to_long
    {
        typedef long result_type;

        long operator ()(int i) const
        {
            return i;
        }
    };

    struct int_to_ulonglong
    {
        typedef uint64_t result_type;

        uint64_t operator ()(int i) const
        {
            return static_cast<uint64_t>(i);
        }
    };

    struct int_to_string
    {
        typedef string_t result_type;

        string_t operator ()(int i) const
        {
            char sz[21];

            ::snprintf(sz, STLSOFT_NUM_ELEMENTS(sz), "%d", i);

            return string_t(sz);
        }
    };

    struct int_string_pair_first_to_int
    {
        typedef int result_type;

        int operator ()(std::pair<int, string_t> const& i) const
        {
            return i.first;
        }
    };

    struct int_string_pair_first_to_string
    {
        typedef string_t result_type;

        string_t operator ()(std::pair<int, string_t> const& i) const
        {
            return int_to_string()(i.first);
        }
    };


static void TEST_deque()
{
    std::deque<int> c;

    { for (int i = 0; i != 10; ++i)
    {
        c.push_back(i);
    }}

    {
        int result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_int())
        ,   stlsoft::transformer(c.end(), int_to_int())
        ,   int(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        long result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_long())
        ,   stlsoft::transformer(c.end(), int_to_long())
        ,   long(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        uint64_t result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_ulonglong())
        ,   stlsoft::transformer(c.end(), int_to_ulonglong())
        ,   uint64_t(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        string_t result;

        std::copy(
            stlsoft::transformer(c.begin(), int_to_string())
        ,   stlsoft::transformer(c.end(), int_to_string())
        ,   stlsoft::string_concatenator(result, "")
        );

        TEST_MS_EQ("0123456789", result.c_str());
    }
}

static void TEST_list()
{
    std::list<int> c;

    { for (int i = 0; i != 10; ++i)
    {
        c.push_back(i);
    }}

    {
        int result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_int())
        ,   stlsoft::transformer(c.end(), int_to_int())
        ,   int(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        long result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_long())
        ,   stlsoft::transformer(c.end(), int_to_long())
        ,   long(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        uint64_t result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_ulonglong())
        ,   stlsoft::transformer(c.end(), int_to_ulonglong())
        ,   uint64_t(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        string_t result;

        std::copy(
            stlsoft::transformer(c.begin(), int_to_string())
        ,   stlsoft::transformer(c.end(), int_to_string())
        ,   stlsoft::string_concatenator(result, "")
        );

        TEST_MS_EQ("0123456789", result.c_str());
    }
}

static void TEST_map()
{
    std::map<int, string_t> c;

    { for (int i = 0; i != 10; ++i)
    {
        c.insert(std::make_pair(i, int_to_string()(i)));
    }}

    {
        int result = std::accumulate(
            stlsoft::transformer(c.begin(), int_string_pair_first_to_int())
        ,   stlsoft::transformer(c.end(), int_string_pair_first_to_int())
        ,   int(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        string_t result;

        std::copy(
            stlsoft::transformer(c.begin(), int_string_pair_first_to_string())
        ,   stlsoft::transformer(c.end(), int_string_pair_first_to_string())
        ,   stlsoft::string_concatenator(result, "")
        );

        TEST_MS_EQ("0123456789", result.c_str());
    }
}

static void TEST_vector()
{
    std::vector<int> c;

    { for (int i = 0; i != 10; ++i)
    {
        c.push_back(i);
    }}

    {
        int result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_int())
        ,   stlsoft::transformer(c.end(), int_to_int())
        ,   int(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        long result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_long())
        ,   stlsoft::transformer(c.end(), int_to_long())
        ,   long(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        uint64_t result = std::accumulate(
            stlsoft::transformer(c.begin(), int_to_ulonglong())
        ,   stlsoft::transformer(c.end(), int_to_ulonglong())
        ,   uint64_t(0)
        );

        TEST_INT_EQ(45, result);
    }

    {
        string_t result;

        std::copy(
            stlsoft::transformer(c.begin(), int_to_string())
        ,   stlsoft::transformer(c.end(), int_to_string())
        ,   stlsoft::string_concatenator(result, "")
        );

        TEST_MS_EQ("0123456789", result.c_str());
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


