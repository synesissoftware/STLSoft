/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterators/filter_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::filter()`.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/iterators/filter_iterator.hpp>


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <xtests/terse-api.h>
#include <xtests/xtests.h>

#include <stlsoft/stlsoft.h>

#include <string>
#include <vector>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_SKIP_COMMENT_LINES();
    static void TEST_SOURCE_SIZE();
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
        XTESTS_RUN_CASE(TEST_SKIP_COMMENT_LINES);
        XTESTS_RUN_CASE(TEST_SOURCE_SIZE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef std::string                 string_t;
    typedef std::vector<string_t>       strings_t;

    static char const* LINES[] =
    {
        "# title line",
        "abc",
        "def",
        "# comment line",
        "ghi",
        "jkl",
    };

    struct is_not_comment
    {
        bool operator ()(string_t const& line) const
        {
            return line.empty() || '#' != line[0];
        }
    };


static void TEST_SKIP_COMMENT_LINES()
{
    strings_t lines(LINES, LINES + STLSOFT_NUM_ELEMENTS(LINES));

    strings_t filteredLines(
        stlsoft::filter(lines.begin(), lines.end(), is_not_comment())
    ,   stlsoft::filter(lines.end(), lines.end(), is_not_comment())
    );

    TEST_INT_EQ(4u, filteredLines.size());
    TEST_MS_EQ("abc", filteredLines[0].c_str());
    TEST_MS_EQ("def", filteredLines[1].c_str());
    TEST_MS_EQ("ghi", filteredLines[2].c_str());
    TEST_MS_EQ("jkl", filteredLines[3].c_str());
}

static void TEST_SOURCE_SIZE()
{
    strings_t lines(LINES, LINES + STLSOFT_NUM_ELEMENTS(LINES));

    TEST_INT_EQ(6u, lines.size());
    TEST_MS_EQ("# title line", lines[0].c_str());
    TEST_MS_EQ("jkl", lines[5].c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


