/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/shims/access/string/LSA_UNICODE_STRING/entry.cpp
 *
 * Purpose: Unit-tests for `shims/access/string/LSA_UNICODE_STRING`.
 *
 * Created: 9th August 2026
 * Updated: 6th December 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

/* The component header requires <ntsecapi.h> to have been included
 * already.
 */
#include <windows.h>
#include <ntsecapi.h>
#include <winstl/shims/access/string/LSA_UNICODE_STRING.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_compile(void);
    static void TEST_STREAM_INSERTION(void);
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
        XTESTS_RUN_CASE(test_compile);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void test_compile(void)
{
    TEST_PASSED();
}

static void TEST_STREAM_INSERTION()
{
    wchar_t             text[] = L"ab";
    LSA_UNICODE_STRING  us;

    us.Length = 4;
    us.MaximumLength = static_cast<USHORT>(sizeof(text));
    us.Buffer = text;

    std::wostringstream stm;

    stm << stlsoft::c_str_ptr_w(us);

    TEST_WS_EQ(L"ab", stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

