/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/replace_functions/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::replace()`.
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

#include <stlsoft/string/replace_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_replace_DELETE_FIND();
    static void TEST_replace_GROW_TO_LONGER();
    static void TEST_replace_GROW_TO_REPEATED_FIND();
    static void TEST_replace_MISSING_FIND();
    static void TEST_replace_PATH_SEPARATOR();
    static void TEST_replace_RETURNS_REFERENCE();
    static void TEST_replace_wchar_t();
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
        XTESTS_RUN_CASE(TEST_replace_DELETE_FIND);
        XTESTS_RUN_CASE(TEST_replace_GROW_TO_LONGER);
        XTESTS_RUN_CASE(TEST_replace_GROW_TO_REPEATED_FIND);
        XTESTS_RUN_CASE(TEST_replace_MISSING_FIND);
        XTESTS_RUN_CASE(TEST_replace_PATH_SEPARATOR);
        XTESTS_RUN_CASE(TEST_replace_RETURNS_REFERENCE);
        XTESTS_RUN_CASE(TEST_replace_wchar_t);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_replace_DELETE_FIND()
{
    std::string s = "abcabc";

    stlsoft::replace(s, "b", "");

    TEST_MS_EQ("acac", s.c_str());
}

static void TEST_replace_GROW_TO_LONGER()
{
    std::string s = "abcabc";

    stlsoft::replace(s, "b", "BB");

    TEST_MS_EQ("aBBcaBBc", s.c_str());
}

static void TEST_replace_GROW_TO_REPEATED_FIND()
{
    std::string s = "abcabc";

    stlsoft::replace(s, "b", "bb");

    TEST_MS_EQ("abbcabbc", s.c_str());
}

static void TEST_replace_MISSING_FIND()
{
    std::string s = "abcabc";

    stlsoft::replace(s, "x", "XXXX");

    TEST_MS_EQ("abcabc", s.c_str());
}

static void TEST_replace_PATH_SEPARATOR()
{
    std::string s = "*.h;*.i";

    stlsoft::replace(s, ";", "|");

    TEST_MS_EQ("*.h|*.i", s.c_str());
}

static void TEST_replace_RETURNS_REFERENCE()
{
    std::string  s = "abcabc";
    std::string& r = stlsoft::replace(s, "b", "B");

    TEST_PTR_EQ(&s, &r);
    TEST_MS_EQ("aBcaBc", s.c_str());
}

static void TEST_replace_wchar_t()
{
    std::wstring s = L"abcabc";

    stlsoft::replace(s, L"b", L"BB");

    TEST_WS_EQ(L"aBBcaBBc", s.c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

