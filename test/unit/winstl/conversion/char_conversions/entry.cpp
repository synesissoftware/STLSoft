/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/conversion/char_conversions/entry.cpp
 *
 * Purpose: Unit-tests for `conversion`.
 *
 * Created: 9th August 2026
 * Updated: 15th November 2026
 * Note:    Auto-generated on 9th August 2026 (test initiative); regenerate via test/scripts/ rather than hand-editing layout.
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/conversion/char_conversions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/shims/access/string.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <sstream>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_MULTIBYTE2WIDE_ROUNDTRIP();
    static void TEST_WIDE2MULTIBYTE_ROUNDTRIP();
    static void TEST_STREAM_INSERTION();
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
        XTESTS_RUN_CASE(TEST_MULTIBYTE2WIDE_ROUNDTRIP);
        XTESTS_RUN_CASE(TEST_WIDE2MULTIBYTE_ROUNDTRIP);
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

static void TEST_MULTIBYTE2WIDE_ROUNDTRIP()
{
    char const mb[] = "hello";
    winstl::multibyte2wide<64> conv(mb);

    TEST_PTR_NE(NULL, stlsoft::c_str_ptr(conv));
    TEST_INT_EQ(5, static_cast<int>(stlsoft::c_str_len(conv)));
    TEST_BOOLEAN_TRUE(0 == ::wcscmp(L"hello", stlsoft::c_str_ptr_w(conv)));
}

static void TEST_WIDE2MULTIBYTE_ROUNDTRIP()
{
    wchar_t const w[] = L"world";
    winstl::wide2multibyte<64> conv(w);

    TEST_PTR_NE(NULL, stlsoft::c_str_ptr(conv));
    TEST_INT_EQ(5, static_cast<int>(stlsoft::c_str_len(conv)));
    TEST_MS_EQ("world", stlsoft::c_str_ptr_a(conv));
}

static void TEST_STREAM_INSERTION()
{
    winstl::multibyte2wide<64> const    wide("hello");
    winstl::wide2multibyte<64> const    narrow(L"world");
    std::wostringstream                 wstm;
    std::ostringstream                  nstm;

    wstm << wide;
    nstm << narrow;

    TEST_WS_EQ(wide.c_str(), wstm.str().c_str());
    TEST_MS_EQ(narrow.c_str(), nstm.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

