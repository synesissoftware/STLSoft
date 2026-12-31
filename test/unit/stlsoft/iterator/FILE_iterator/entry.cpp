/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterator/FILE_iterator/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::FILE_iterator`.
 *
 * Created: 24th March 2025
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/iterator/FILE_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/util/temp_file.hpp>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/filesystem/FILE_stream.hpp>
#include <platformstl/filesystem/file_lines.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <algorithm>
#include <vector>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_FILE_iterator_WRITES_DOUBLES();
    static void TEST_FILE_iterator_WRITES_INTEGERS();
    static void TEST_FILE_iterator_WRITES_STRINGS();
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
        XTESTS_RUN_CASE(TEST_FILE_iterator_WRITES_DOUBLES);
        XTESTS_RUN_CASE(TEST_FILE_iterator_WRITES_INTEGERS);
        XTESTS_RUN_CASE(TEST_FILE_iterator_WRITES_STRINGS);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    using stlsoft::FILE_iterator;

    using ::xtests::cpp::util::temp_file;

static void TEST_FILE_iterator_WRITES_DOUBLES()
{
    temp_file               f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen);
    std::vector<double>     values;

    values.push_back(0.102);
    values.push_back(123.456);
    values.push_back(-123.456);

    {
        platformstl::FILE_stream    stm(f.c_str(), "w");

        std::copy(
            values.begin()
        ,   values.end()
        ,   FILE_iterator<double>(stlsoft::get_FILE_ptr(stm), "\t%3.3f\n")
        );
    }

    {
        platformstl::file_lines     lines(f.c_str());

        TEST_INT_EQ(3u, lines.size());
        TEST_MS_EQ("\t0.102", lines[0]);
        TEST_MS_EQ("\t123.456", lines[1]);
        TEST_MS_EQ("\t-123.456", lines[2]);
    }
}

static void TEST_FILE_iterator_WRITES_INTEGERS()
{
    temp_file           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen);
    std::vector<int>    values;

    values.push_back(1);
    values.push_back(2);
    values.push_back(3);

    {
        platformstl::FILE_stream    stm(f.c_str(), "w");

        std::copy(
            values.begin()
        ,   values.end()
        ,   FILE_iterator<int>(stlsoft::get_FILE_ptr(stm), "\t%d\n")
        );
    }

    {
        platformstl::file_lines     lines(f.c_str());

        TEST_INT_EQ(3u, lines.size());
        TEST_MS_EQ("\t1", lines[0]);
        TEST_MS_EQ("\t2", lines[1]);
        TEST_MS_EQ("\t3", lines[2]);
    }
}

static void TEST_FILE_iterator_WRITES_STRINGS()
{
    temp_file           f(temp_file::DeleteOnClose | temp_file::EmptyOnOpen | temp_file::CloseOnOpen);
    char const* const   strings[] =
    {
        "abc",
        "",
        "jklmnopqrstuvwxyz",
    };

    {
        platformstl::FILE_stream    stm(f.c_str(), "w");

        std::copy(
            &strings[0]
        ,   &strings[0] + STLSOFT_NUM_ELEMENTS(strings)
        ,   FILE_iterator<char const*>(stlsoft::get_FILE_ptr(stm), "%s\n")
        );
    }

    {
        platformstl::file_lines     lines(f.c_str());

        TEST_INT_EQ(3u, lines.size());
        TEST_MS_EQ("abc", lines[0]);
        TEST_MS_EQ("", lines[1]);
        TEST_MS_EQ("jklmnopqrstuvwxyz", lines[2]);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

