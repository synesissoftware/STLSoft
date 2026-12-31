/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/path_functions/entry.cpp
 *
 * Purpose: Component tests for `winstl/filesystem/path_functions.hpp`.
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

#include <winstl/filesystem/path_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_AGGREGATE_INCLUDES_PATH_CLASSIFY();
    static void TEST_AGGREGATE_INCLUDES_PATH_PARSE();
    static void TEST_PATH_SQUEEZE_DRIVE_PATH();
    static void TEST_PATH_SQUEEZE_FILENAME();
    static void TEST_PATH_SQUEEZE_SHORT_FILE();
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
        XTESTS_RUN_CASE(TEST_AGGREGATE_INCLUDES_PATH_CLASSIFY);
        XTESTS_RUN_CASE(TEST_AGGREGATE_INCLUDES_PATH_PARSE);
        XTESTS_RUN_CASE(TEST_PATH_SQUEEZE_DRIVE_PATH);
        XTESTS_RUN_CASE(TEST_PATH_SQUEEZE_FILENAME);
        XTESTS_RUN_CASE(TEST_PATH_SQUEEZE_SHORT_FILE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

#define TEST_PATH_SQUEEZE_NULL_(input, expected_cch) \
    \
    do \
    { \
        size_t const cch = winstl::path_squeeze((input), static_cast<char*>(NULL), 0); \
        \
        TEST_INT_EQ((expected_cch), cch); \
    } while (0)

#define TEST_PATH_SQUEEZE_ZERO_BUFFER_(input) \
    \
    do \
    { \
        char            buffer[32]; \
        size_t const    cch = winstl::path_squeeze((input), &buffer[0], 0); \
        \
        TEST_INT_EQ(0u, cch); \
    } while (0)

#define TEST_PATH_SQUEEZE_(input, cchBuffer, expected_cch, expected) \
    \
    do \
    { \
        char            buffer[32]; \
        size_t const    cch = winstl::path_squeeze((input), &buffer[0], (cchBuffer)); \
        \
        TEST_INT_EQ((expected_cch), cch); \
        TEST_MS_EQ((expected), buffer); \
    } while (0)

static void TEST_AGGREGATE_INCLUDES_PATH_CLASSIFY()
{
    TEST_INT_EQ(
        static_cast<int>(winstl_C_PathType_Empty)
    ,   static_cast<int>(winstl_C_path_classify_m("", 0, 0, NULL))
    );
    TEST_INT_EQ(
        static_cast<int>(winstl_C_PathType_Relative)
    ,   static_cast<int>(winstl_C_path_classify_m("foo/bar", 7, 0, NULL))
    );
    TEST_INT_EQ(
        static_cast<int>(winstl_C_PathType_DriveLetterRooted)
    ,   static_cast<int>(winstl_C_path_classify_m("C:/windows", 10, 0, NULL))
    );
}

static void TEST_AGGREGATE_INCLUDES_PATH_PARSE()
{
    char const path[] = "H:/xyz/mno/abcdef.ghi";

    TEST_PTR_EQ(path + 2, winstl::find_first_path_name_separator(path));
    TEST_PTR_EQ(path + 10, winstl::find_last_path_name_separator(path));
}

static void TEST_PATH_SQUEEZE_DRIVE_PATH()
{
    char const* const input = "H:/xyz/mno/abcdef.ghi";

    TEST_PATH_SQUEEZE_NULL_(input, 22u);
    TEST_PATH_SQUEEZE_ZERO_BUFFER_(input);
    TEST_PATH_SQUEEZE_(input,  1u,  1u, "");
    TEST_PATH_SQUEEZE_(input,  2u,  2u, "a");
    TEST_PATH_SQUEEZE_(input,  3u,  3u, "ab");
    TEST_PATH_SQUEEZE_(input,  4u,  4u, "abc");
    TEST_PATH_SQUEEZE_(input,  5u,  5u, "abcd");
    TEST_PATH_SQUEEZE_(input,  6u,  6u, "a...i");
    TEST_PATH_SQUEEZE_(input,  7u,  7u, "a...hi");
    TEST_PATH_SQUEEZE_(input,  8u,  8u, "ab...hi");
    TEST_PATH_SQUEEZE_(input,  9u,  9u, "ab...ghi");
    TEST_PATH_SQUEEZE_(input, 10u, 10u, "abc...ghi");
    TEST_PATH_SQUEEZE_(input, 11u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 12u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 13u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 14u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 15u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 16u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 17u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 18u, 18u, "H:/.../abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 19u, 19u, "H:/x.../abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 20u, 20u, "H:/xy.../abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 21u, 21u, "H:/xyz.../abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 22u, 22u, "H:/xyz/mno/abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 23u, 22u, "H:/xyz/mno/abcdef.ghi");
}

static void TEST_PATH_SQUEEZE_FILENAME()
{
    char const* const input = "abcdef.ghi";

    TEST_PATH_SQUEEZE_NULL_(input, 11u);
    TEST_PATH_SQUEEZE_ZERO_BUFFER_(input);
    TEST_PATH_SQUEEZE_(input,  1u,  1u, "");
    TEST_PATH_SQUEEZE_(input,  2u,  2u, "a");
    TEST_PATH_SQUEEZE_(input,  3u,  3u, "ab");
    TEST_PATH_SQUEEZE_(input,  4u,  4u, "abc");
    TEST_PATH_SQUEEZE_(input,  5u,  5u, "abcd");
    TEST_PATH_SQUEEZE_(input,  6u,  6u, "a...i");
    TEST_PATH_SQUEEZE_(input,  7u,  7u, "a...hi");
    TEST_PATH_SQUEEZE_(input,  8u,  8u, "ab...hi");
    TEST_PATH_SQUEEZE_(input,  9u,  9u, "ab...ghi");
    TEST_PATH_SQUEEZE_(input, 10u, 10u, "abc...ghi");
    TEST_PATH_SQUEEZE_(input, 11u, 11u, "abcdef.ghi");
    TEST_PATH_SQUEEZE_(input, 12u, 11u, "abcdef.ghi");
}

static void TEST_PATH_SQUEEZE_SHORT_FILE()
{
    char const* const input = "H:/xyz/mno/x.y";

    TEST_PATH_SQUEEZE_NULL_(input, 15u);
    TEST_PATH_SQUEEZE_ZERO_BUFFER_(input);
    TEST_PATH_SQUEEZE_(input, 1u, 1u, "");
    TEST_PATH_SQUEEZE_(input, 2u, 2u, "x");
    TEST_PATH_SQUEEZE_(input, 3u, 3u, "x.");
    TEST_PATH_SQUEEZE_(input, 4u, 4u, "x.y");
    TEST_PATH_SQUEEZE_(input, 5u, 4u, "x.y");
    TEST_PATH_SQUEEZE_(input, 6u, 4u, "x.y");
    TEST_PATH_SQUEEZE_(input, 7u, 4u, "x.y");
    TEST_PATH_SQUEEZE_(input, 8u, 4u, "x.y");
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

