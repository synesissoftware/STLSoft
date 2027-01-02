/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/inserters/mjust/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::mjust`.
 *
 * Created: 10th November 2026
 * Updated: 10th November 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <stlsoft/inserters/mjust.hpp>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <iomanip>
#include <sstream>
#include <string>

#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_EVEN_PADDING_IS_SPLIT();
    static void TEST_ODD_REMAINDER_GOES_TO_THE_RIGHT();
    static void TEST_SINGLE_PAD_GOES_TO_THE_RIGHT();
    static void TEST_EXACT_WIDTH_IS_UNCHANGED();
    static void TEST_OVERLONG_VALUE_IS_NOT_TRUNCATED();
    static void TEST_ZERO_WIDTH_INSERTS_THE_VALUE();
    static void TEST_EMPTY_STRING_IS_ALL_FILL();
    static void TEST_USES_STREAM_FILL_CHARACTER();
    static void TEST_WIDTH_APPLIES_ONLY_TO_THIS_INSERTION();
    static void TEST_STD_STRING();
    static void TEST_INTEGER_VALUE();
    static void TEST_WIDE_STREAM();
} /* anonymous namespace */


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.inserters.mjust", verbosity))
    {
        XTESTS_RUN_CASE(TEST_EVEN_PADDING_IS_SPLIT);
        XTESTS_RUN_CASE(TEST_ODD_REMAINDER_GOES_TO_THE_RIGHT);
        XTESTS_RUN_CASE(TEST_SINGLE_PAD_GOES_TO_THE_RIGHT);
        XTESTS_RUN_CASE(TEST_EXACT_WIDTH_IS_UNCHANGED);
        XTESTS_RUN_CASE(TEST_OVERLONG_VALUE_IS_NOT_TRUNCATED);
        XTESTS_RUN_CASE(TEST_ZERO_WIDTH_INSERTS_THE_VALUE);
        XTESTS_RUN_CASE(TEST_EMPTY_STRING_IS_ALL_FILL);
        XTESTS_RUN_CASE(TEST_USES_STREAM_FILL_CHARACTER);
        XTESTS_RUN_CASE(TEST_WIDTH_APPLIES_ONLY_TO_THIS_INSERTION);
        XTESTS_RUN_CASE(TEST_STD_STRING);
        XTESTS_RUN_CASE(TEST_INTEGER_VALUE);
        XTESTS_RUN_CASE(TEST_WIDE_STREAM);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_EVEN_PADDING_IS_SPLIT()
{
    std::stringstream stm;

    stm << stlsoft::mjust(6, "ab");

    TEST_MS_EQ("  ab  ", stm.str());
}

static void TEST_ODD_REMAINDER_GOES_TO_THE_RIGHT()
{
    std::stringstream stm;

    stm << stlsoft::mjust(5, "ab");

    TEST_MS_EQ(" ab  ", stm.str());
}

static void TEST_SINGLE_PAD_GOES_TO_THE_RIGHT()
{
    std::stringstream stm;

    stm << stlsoft::mjust(3, "ab");

    TEST_MS_EQ("ab ", stm.str());
}

static void TEST_EXACT_WIDTH_IS_UNCHANGED()
{
    std::stringstream stm;

    stm << stlsoft::mjust(2, "ab");

    TEST_MS_EQ("ab", stm.str());
}

static void TEST_OVERLONG_VALUE_IS_NOT_TRUNCATED()
{
    std::stringstream stm;

    stm << stlsoft::mjust(2, "abcd");

    TEST_MS_EQ("abcd", stm.str());
}

static void TEST_ZERO_WIDTH_INSERTS_THE_VALUE()
{
    std::stringstream stm;

    stm << stlsoft::mjust(0, "ab");

    TEST_MS_EQ("ab", stm.str());
}

static void TEST_EMPTY_STRING_IS_ALL_FILL()
{
    std::stringstream stm;

    stm << stlsoft::mjust(4, "");

    TEST_MS_EQ("    ", stm.str());
}

static void TEST_USES_STREAM_FILL_CHARACTER()
{
    std::stringstream stm;

    stm << std::setfill('*') << stlsoft::mjust(5, "ab");

    TEST_MS_EQ("*ab**", stm.str());
}

static void TEST_WIDTH_APPLIES_ONLY_TO_THIS_INSERTION()
{
    std::stringstream stm;

    stm << stlsoft::mjust(5, "ab") << "X";

    TEST_MS_EQ(" ab  X", stm.str());
}

static void TEST_STD_STRING()
{
    std::stringstream stm;
    std::string const value("ab");

    stm << stlsoft::mjust(6, value);

    TEST_MS_EQ("  ab  ", stm.str());
}

static void TEST_INTEGER_VALUE()
{
    std::stringstream stm;

    stm << stlsoft::mjust(5, 42);

    TEST_MS_EQ(" 42  ", stm.str());
}

static void TEST_WIDE_STREAM()
{
    std::wstringstream stm;

    stm << stlsoft::mjust(5, L"ab");

    TEST_WS_EQ(L" ab  ", stm.str());
}
} /* anonymous namespace */


/* ///////////////////////////// end of file //////////////////////////// */

