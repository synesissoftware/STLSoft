/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/string/bstr/entry.cpp
 *
 * Purpose: Unit-tests for `comstl::bstr`.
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

#include <comstl/string/bstr.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/shims/access/string.hpp>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void test_default_construction(void);
    static void test_construction_from_string(void);
    static void test_attach_detach(void);
    static void TEST_STREAM_INSERTION(void);
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    OleInitialize(NULL);

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(test_default_construction);
        XTESTS_RUN_CASE(test_construction_from_string);
        XTESTS_RUN_CASE(test_attach_detach);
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

static void test_default_construction(void)
{
    comstl::bstr  s;

    TEST_BOOLEAN_TRUE(s.empty());
    TEST_INT_EQ(0u, s.length());
}

static void test_construction_from_string(void)
{
    comstl::bstr  s(L"hello");

    TEST_BOOLEAN_FALSE(s.empty());
    TEST_INT_EQ(5u, s.length());
    TEST_INT_EQ(0, ::wcscmp(L"hello", stlsoft::c_str_ptr(s)));
}

static void test_attach_detach(void)
{
    BSTR          raw = ::SysAllocString(L"raw");
    comstl::bstr  s;

    s.attach(raw);
    TEST_PTR_EQ(raw, s.get());

    BSTR detached = s.detach();
    TEST_PTR_EQ(raw, detached);
    TEST_PTR_EQ(NULL, s.get());

    ::SysFreeString(detached);
}

static void TEST_STREAM_INSERTION()
{
    comstl::bstr const  s(L"hello");
    std::wostringstream stm;

    stm << s;

    TEST_WS_EQ(L"hello", stm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

