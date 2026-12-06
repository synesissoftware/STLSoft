/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/mfcstl/shims/access/string/cwnd/entry.cpp
 *
 * Purpose: Unit-tests for CWnd string-access shims.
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

#include <mfcstl/shims/access/string/cwnd.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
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

    static void TEST_null_hwnd_window(void);
    static void TEST_c_str_ptr_returns_empty_for_null_hwnd(void);
    static void TEST_STREAM_INSERTION(void);
    static void TEST_NON_NULL_WINDOW(void);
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
        XTESTS_RUN_CASE(TEST_null_hwnd_window);
        XTESTS_RUN_CASE(TEST_c_str_ptr_returns_empty_for_null_hwnd);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);
        XTESTS_RUN_CASE(TEST_NON_NULL_WINDOW);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_null_hwnd_window()
{
    CWnd w;

    TEST_PTR_EQ(NULL, w.m_hWnd);
    TEST_INT_EQ(0u, stlsoft::c_str_len(w));
    TEST_PTR_EQ(NULL, static_cast<LPCTSTR>(stlsoft::c_str_ptr_null(w)));
}

static void TEST_c_str_ptr_returns_empty_for_null_hwnd()
{
    CWnd w;

    TEST_INT_EQ(0, _tcslen(stlsoft::c_str_ptr(w)));
    TEST_INT_EQ(0, _tcslen(stlsoft::c_str_data(w)));
}

static void TEST_STREAM_INSERTION()
{
    CWnd                                                w;
    STLSOFT_NS_QUAL_STD(basic_ostringstream)<TCHAR>     stm;

    stm << stlsoft::c_str_ptr(w);

    TEST_MS_EQ(_T(""), stm.str().c_str());
}

static void TEST_NON_NULL_WINDOW()
{
    HWND const      hwnd    =   ::CreateWindowEx(0, _T("STATIC"), _T("MFC window"), WS_POPUP, 0, 0, 0, 0, NULL, NULL, ::GetModuleHandle(NULL), NULL);
    CWnd            w;

    TEST_PTR_NE(NULL, hwnd);

    if (NULL == hwnd)
    {
        return;
    }

    w.Attach(hwnd);

    TEST_PTR_EQ(hwnd, w.m_hWnd);
    TEST_INT_EQ(10u, stlsoft::c_str_len(w));
    TEST_MS_EQ(_T("MFC window"), static_cast<LPCTSTR>(stlsoft::c_str_ptr(w)));
    TEST_MS_EQ(_T("MFC window"), static_cast<LPCTSTR>(stlsoft::c_str_data(w)));
    TEST_MS_EQ(_T("MFC window"), static_cast<LPCTSTR>(stlsoft::c_str_ptr_null(w)));
    TEST_INT_EQ(10, _tcslen(stlsoft::c_str_ptr(w)));

    {
        STLSOFT_NS_QUAL_STD(basic_ostringstream)<TCHAR> stm;

        stm << stlsoft::c_str_ptr(w);

        TEST_MS_EQ(_T("MFC window"), stm.str().c_str());
    }

    w.Detach();
    ::DestroyWindow(hwnd);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

