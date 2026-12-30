/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/system/system_traits/entry.cpp
 *
 * Purpose: Unit-tests for `winstl::system_traits`;
 *          `get_current_process_path(..., ppFile)` — when `*ppFile` is
 *          non-`nullptr` it must address the basename, not the last
 *          path-name separator.
 *
 * Created: 22nd May 2025
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/system/system_traits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <platformstl/system/environment_variable_scope.hpp>
#include <stlsoft/limits/integral_limits.hpp>
#include <stlsoft/memory/auto_buffer.hpp>
#include <stlsoft/smartptr/scoped_handle.hpp>
#include <winstl/filesystem/filesystem_traits.hpp>

/* Standard C++ header files */
#include <vector>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_expand_environment_strings_EMPTY_INPUT();
    static void TEST_expand_environment_strings_NONEXISTING_VARIABLE();
    static void TEST_expand_environment_strings_SHORT_VALUE();
    static void TEST_expand_environment_strings_LONG_VALUE();
    static void TEST_expand_environment_strings_CASE_INSENSITIVITY();

    static void TEST_get_environment_variable();
    static void TEST_get_environment_variable_CASE_INSENSITIVITY();

    static void TEST_get_home_directory();
    static void TEST_get_home_directory_CASE_INSENSITIVITY();

    static void TEST_get_module_directory();

    static void TEST_get_module_filename();

    static void TEST_get_system_directory();

    static void TEST_get_windows_directory();

    static void TEST_get_current_process_path_ppFile_IS_BASENAME_m();
    static void TEST_get_current_process_path_ppFile_IS_BASENAME_w();
    static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME_m();
    static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME_w();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSE_HELP_OR_VERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.winstl.system.system_traits", verbosity))
    {
        XTESTS_RUN_CASE(TEST_expand_environment_strings_EMPTY_INPUT);
        XTESTS_RUN_CASE(TEST_expand_environment_strings_NONEXISTING_VARIABLE);
        XTESTS_RUN_CASE(TEST_expand_environment_strings_SHORT_VALUE);
        XTESTS_RUN_CASE(TEST_expand_environment_strings_LONG_VALUE);
        XTESTS_RUN_CASE(TEST_expand_environment_strings_CASE_INSENSITIVITY);

        XTESTS_RUN_CASE(TEST_get_environment_variable);
        XTESTS_RUN_CASE(TEST_get_environment_variable_CASE_INSENSITIVITY);

        XTESTS_RUN_CASE(TEST_get_home_directory);
        XTESTS_RUN_CASE(TEST_get_home_directory_CASE_INSENSITIVITY);

        XTESTS_RUN_CASE(TEST_get_module_directory);

        XTESTS_RUN_CASE(TEST_get_module_filename);

        XTESTS_RUN_CASE(TEST_get_system_directory);

        XTESTS_RUN_CASE(TEST_get_windows_directory);

        XTESTS_RUN_CASE(TEST_get_current_process_path_ppFile_IS_BASENAME_m);
        XTESTS_RUN_CASE(TEST_get_current_process_path_ppFile_IS_BASENAME_w);
        XTESTS_RUN_CASE(TEST_get_current_process_path_rb_ppFile_IS_BASENAME_m);
        XTESTS_RUN_CASE(TEST_get_current_process_path_rb_ppFile_IS_BASENAME_w);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    using stlsoft::ss_size_t;
    typedef std::vector<char>                               vec_m_t;
    typedef std::vector<wchar_t>                            vec_w_t;
    typedef stlsoft::auto_buffer<char>                      ab_m_t;
    typedef stlsoft::auto_buffer<wchar_t>                   ab_w_t;
    typedef winstl::system_traits<char>                     system_traits_m_t;
    typedef winstl::system_traits<wchar_t>                  system_traits_w_t;


static void TEST_expand_environment_strings_EMPTY_INPUT()
{
    // empty input string
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[2];
            ss_size_t const r = system_traits_m_t::expand_environment_strings("", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_MS_EQ("", buff);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[2];
            ss_size_t const r = system_traits_w_t::expand_environment_strings(L"", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_WS_EQ(L"", buff);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const r = system_traits_m_t::expand_environment_strings("", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_MS_EQ("", buff.data());
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const r = system_traits_w_t::expand_environment_strings(L"", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_WS_EQ(L"", buff.data());
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const r = system_traits_m_t::expand_environment_strings("", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_MS_EQ("", buff.data());
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const r = system_traits_w_t::expand_environment_strings(L"", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(1, r);
            TEST_WS_EQ(L"", buff.data());
        }
    }
}

static void TEST_expand_environment_strings_NONEXISTING_VARIABLE()
{
    {
        platformstl::environment_variable_scope scope_X("NONE", nullptr);

        // insufficient buffer
        {
            // passing character array (char)
            {
                ::SetLastError(ERROR_SUCCESS);

                char            buff[3] = { '~', '~', '~' };
                ss_size_t const r = system_traits_m_t::expand_environment_strings( "%NONE%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(8, r);
                TEST_MS_EQ("", buff);
            }

            // passing character array (wchar_t)
            {
                ::SetLastError(ERROR_SUCCESS);

                wchar_t         buff[3] = { '~', '~', '~' };
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_WS_EQ(L"", buff);
            }

            // passing resizeable buffer (auto_buffer<char>)
            {
                ::SetLastError(ERROR_SUCCESS);

                ab_m_t          buff(1);
                ss_size_t const r = system_traits_m_t::expand_environment_strings( "%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_MS_EQ("%NONE%", buff.data());
            }

            // passing resizeable buffer (auto_buffer<wchar_t>)
            {
                ::SetLastError(ERROR_SUCCESS);

                ab_w_t          buff(1);
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_WS_EQ(L"%NONE%", buff.data());
            }

            // passing resizeable buffer (vector<char>)
            {
                ::SetLastError(ERROR_SUCCESS);

                vec_m_t         buff(0);
                ss_size_t const r = system_traits_m_t::expand_environment_strings("%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_MS_EQ("%NONE%", buff.data());
            }

            // passing resizeable buffer (vector<wchar_t>)
            {
                ::SetLastError(ERROR_SUCCESS);

                vec_w_t         buff(0);
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_WS_EQ(L"%NONE%", buff.data());
            }
        }

        // sufficient buffer
        {
            // passing character array (char)
            {
                ::SetLastError(ERROR_SUCCESS);

                char            buff[8] = { '~', '~', '~', '~', '~', '~', '~', '~' };
                ss_size_t const r = system_traits_m_t::expand_environment_strings( "%NONE%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_MS_EQ("%NONE%", buff);
            }

            // passing character array (wchar_t)
            {
                ::SetLastError(ERROR_SUCCESS);

                wchar_t         buff[8] = { '~', '~', '~', '~', '~', '~', '~', '~' };
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_WS_EQ(L"%NONE%", buff);
            }

            // passing resizeable buffer (auto_buffer<char>)
            {
                ::SetLastError(ERROR_SUCCESS);

                ab_m_t          buff(8);
                ss_size_t const r = system_traits_m_t::expand_environment_strings( "%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_INT_EQ(8u, buff.size());
                TEST_MS_EQ("%NONE%", buff.data());
            }

            // passing resizeable buffer (auto_buffer<wchar_t>)
            {
                ::SetLastError(ERROR_SUCCESS);

                ab_w_t          buff(8);
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_INT_EQ(8u, buff.size());
                TEST_WS_EQ(L"%NONE%", buff.data());
            }

            // passing resizeable buffer (vector<char>)
            {
                ::SetLastError(ERROR_SUCCESS);

                vec_m_t         buff(8);
                ss_size_t const r = system_traits_m_t::expand_environment_strings("%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_INT_EQ(8u, buff.size());
                TEST_MS_EQ("%NONE%", buff.data());
            }

            // passing resizeable buffer (vector<wchar_t>)
            {
                ::SetLastError(ERROR_SUCCESS);

                vec_w_t         buff(8);
                ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%NONE%", buff);

                TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
                TEST_INT_EQ(7, r);
                TEST_INT_EQ(8u, buff.size());
                TEST_WS_EQ(L"%NONE%", buff.data());
            }
        }
    }
}

static void TEST_expand_environment_strings_SHORT_VALUE()
{
    {
        platformstl::environment_variable_scope scope_X("X", "x");

        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[3];
            ss_size_t const r = system_traits_m_t::expand_environment_strings("%X%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(2, r);
            TEST_MS_EQ("x", buff);
        }

        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[3];
            ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%X%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(2, r);
            TEST_WS_EQ(L"x", buff);
        }
    }
}

static void TEST_expand_environment_strings_LONG_VALUE()
{
    char const      ms_TempDir[] =  R"(C:\Users\MYUSER\AppData\Local\Temp)";
    wchar_t const   ws_TempDir[] = LR"(C:\Users\MYUSER\AppData\Local\Temp)";

    platformstl::environment_variable_scope scope_MYTEMP("MYTEMP", ms_TempDir);

    // passing character array (char)
    {
        // insufficient
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[35];
            ss_size_t const r = system_traits_m_t::expand_environment_strings( "%MYTEMP%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(36, r);
            TEST_MS_EQ("", buff);
        }

        // sufficient
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[36];
            ss_size_t const r = system_traits_m_t::expand_environment_strings( "%MYTEMP%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(35, r);
            TEST_MS_EQ(ms_TempDir, buff);
            TEST_CHAR_EQ('\0', buff[r - 1]);
            TEST_CHAR_NE('\0', buff[r - 2]);
        }
    }

    // passing character array (wchar_t)
    {
        ::SetLastError(ERROR_SUCCESS);

        wchar_t         buff[35];
        ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%MYTEMP%", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

        TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
        TEST_INT_EQ(35, r);
        TEST_WS_EQ(ws_TempDir, buff);
        TEST_CHAR_EQ(L'\0', buff[r - 1]);
        TEST_CHAR_NE(L'\0', buff[r - 2]);
    }

    // passing resizeable buffer (auto_buffer<char>)
    {
        ::SetLastError(ERROR_SUCCESS);

        ab_m_t          buff(1);
        ss_size_t const r = system_traits_m_t::expand_environment_strings( "%MYTEMP%", buff);

        TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
        TEST_INT_EQ(35, r);
        TEST_MS_EQ(ms_TempDir, buff.data());
        TEST_CHAR_EQ('\0', buff[r - 1]);
        TEST_CHAR_NE('\0', buff[r - 2]);
    }

    // passing resizeable buffer (auto_buffer<wchar_t>)
    {
        ::SetLastError(ERROR_SUCCESS);

        ab_w_t          buff(1);
        ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%MYTEMP%", buff);

        TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
        TEST_INT_EQ(35, r);
        TEST_WS_EQ(ws_TempDir, buff.data());
        TEST_CHAR_EQ(L'\0', buff[r - 1]);
        TEST_CHAR_NE(L'\0', buff[r - 2]);
    }

    // passing resizeable buffer (vector<char>)
    {
        ::SetLastError(ERROR_SUCCESS);

        vec_m_t         buff(0);
        ss_size_t const r = system_traits_m_t::expand_environment_strings("%MYTEMP%", buff);

        TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
        TEST_INT_EQ(35, r);
        TEST_MS_EQ(ms_TempDir, buff.data());
    }

    // passing resizeable buffer (vector<wchar_t>)
    {
        ::SetLastError(ERROR_SUCCESS);

        vec_w_t         buff(0);
        ss_size_t const r = system_traits_w_t::expand_environment_strings(L"%MYTEMP%", buff);

        TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
        TEST_INT_EQ(35, r);
        TEST_WS_EQ(ws_TempDir, buff.data());
    }
}

static void TEST_expand_environment_strings_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_ST", "Value-1");

    // passing character array (char)
    {
        char            buff[101];
        ss_size_t const r = system_traits_m_t::expand_environment_strings("<%stlsoft_test_winstl_st%|%StlSoft_Test_WinStl_St%>", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

        TEST_INT_EQ(18, r);
        TEST_MS_EQ("<Value-1|Value-1>", buff);
    }

    // passing character array (wchar_t)
    {
        wchar_t         buff[101];
        ss_size_t const r = system_traits_w_t::expand_environment_strings(L"<%stlsoft_test_winstl_st%|%StlSoft_Test_WinStl_St%>", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

        TEST_INT_EQ(18, r);
        TEST_WS_EQ(L"<Value-1|Value-1>", buff);
    }

    // passing resizeable buffer (auto_buffer<char>)
    {
        ab_m_t          buff(1);

        system_traits_m_t::expand_environment_strings("<%stlsoft_test_winstl_st%>", buff);

        TEST_MS_EQ("<Value-1>", buff.data());
    }

    // passing resizeable buffer (auto_buffer<wchar_t>)
    {
        ab_w_t          buff(1);

        system_traits_w_t::expand_environment_strings(L"<%stlsoft_test_winstl_st%>", buff);

        TEST_WS_EQ(L"<Value-1>", buff.data());
    }
}

static void TEST_get_environment_variable()
{
    platformstl::environment_variable_scope scope_X("XYZ", "xyz");

    // insufficient memory
    {
        // passing character array (char) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const r = system_traits_m_t::get_environment_variable("XYZ", &buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(4, r);
            TEST_CHAR_EQ('~', buff[0]);
        }

        // passing character array (wchar_t) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const r = system_traits_w_t::get_environment_variable(L"XYZ", &buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(4, r);
            TEST_CHAR_EQ(L'~', buff[0]);
        }

        // passing character array (char) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const r = system_traits_m_t::get_environment_variable("XYZ", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_EQ(4, r);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const r = system_traits_w_t::get_environment_variable(L"XYZ", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_EQ(4, r);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_environment_variable("XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
            TEST_MS_EQ("xyz", buff.data());
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const n = system_traits_w_t::get_environment_variable(L"XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
            TEST_WS_EQ(L"xyz", buff.data());
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t          buff(0);
            ss_size_t const n = system_traits_m_t::get_environment_variable("XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
            TEST_MS_EQ("xyz", buff.data());
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(0);
            ss_size_t const n = system_traits_w_t::get_environment_variable(L"XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
            TEST_WS_EQ(L"xyz", buff.data());
        }
    }

    // sufficient memory
    {
        // passing character array (char) - 4
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[4] = { '~' };
            ss_size_t const r = system_traits_m_t::get_environment_variable("XYZ", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(3, r);
            TEST_CHAR_EQ('\0', buff[r]);
            TEST_MS_EQ("xyz", buff);
        }

        // passing character array (wchar_t) - 4
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[4] = { '~' };
            ss_size_t const r = system_traits_w_t::get_environment_variable(L"XYZ", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_EQ(3, r);
            TEST_CHAR_EQ(L'\0', buff[r]);
            TEST_WS_EQ(L"xyz", buff);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(4);
            ss_size_t const n = system_traits_m_t::get_environment_variable("XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
            TEST_MS_EQ("xyz", buff.data());
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(4);
            ss_size_t const n = system_traits_w_t::get_environment_variable(L"XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
            TEST_WS_EQ(L"xyz", buff.data());
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(4);
            ss_size_t const n = system_traits_m_t::get_environment_variable("XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
            TEST_MS_EQ("xyz", buff.data());
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(4);
            ss_size_t const n = system_traits_w_t::get_environment_variable(L"XYZ", buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(3, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
            TEST_WS_EQ(L"xyz", buff.data());
        }
    }
}

static void TEST_get_environment_variable_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope("STLSOFT_TEST_WINSTL_ST", "Value-1");

    // passing character array (char)
    {
        char            buff[101];
        ss_size_t const r = system_traits_m_t::get_environment_variable("stlsoft_test_winstl_st", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

        REQUIRE(TEST_INT_EQ(7, r));
        TEST_MS_EQ("Value-1", buff);
    }

    // passing character array (wchar_t)
    {
        wchar_t         buff[101];
        ss_size_t const r = system_traits_w_t::get_environment_variable(L"stlsoft_test_winstl_st", &buff[0], STLSOFT_NUM_ELEMENTS(buff));

        REQUIRE(TEST_INT_EQ(7, r));
        TEST_WS_EQ(L"Value-1", buff);
    }

    // passing resizeable buffer (auto_buffer<char>)
    {
        ab_m_t          buff(1);
        ss_size_t const n = system_traits_m_t::get_environment_variable("StlSoft_Test_WinStl_St", buff);

        REQUIRE(TEST_INT_EQ(7, n));
        TEST_MS_EQ("Value-1", buff.data());
    }

    // passing resizeable buffer (auto_buffer<wchar_t>)
    {
        ab_w_t          buff(1);
        ss_size_t const n = system_traits_w_t::get_environment_variable(L"StlSoft_Test_WinStl_St", buff);

        REQUIRE(TEST_INT_EQ(7, n));
        TEST_WS_EQ(L"Value-1", buff.data());
    }
}

static void TEST_get_home_directory()
{
    // insufficient memory
    {
        // passing character array (char) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_home_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_CHAR_EQ('~', buff[0]);
        }

        // passing character array (wchar_t) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_home_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_CHAR_EQ(L'~', buff[0]);
        }

        // passing character array (char) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_home_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_home_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_home_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const n = system_traits_w_t::get_home_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const n = system_traits_m_t::get_home_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_home_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(8, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }

    // sufficient memory
    {
    }
}

/* The names the library uses are absent, so only a lookup that ignores case
 * can find the differently-cased names.
 */
static void TEST_get_home_directory_CASE_INSENSITIVITY()
{
    platformstl::environment_variable_scope const scope_HOMEDRIVE("HOMEDRIVE", NULL);
    platformstl::environment_variable_scope const scope_HOMEPATH("HOMEPATH", NULL);
    platformstl::environment_variable_scope const scope_USERPROFILE("USERPROFILE", NULL);
    platformstl::environment_variable_scope const scope_UserProfile("UserProfile", "X:\\Users\\me");

    // passing character array (char)
    {
        char            buff[101];
        ss_size_t const n = system_traits_m_t::get_home_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

        REQUIRE(TEST_INT_EQ(11, n));
        TEST_MS_EQ("X:\\Users\\me", buff);
    }

    // passing character array (wchar_t)
    {
        wchar_t         buff[101];
        ss_size_t const n = system_traits_w_t::get_home_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

        REQUIRE(TEST_INT_EQ(11, n));
        TEST_WS_EQ(L"X:\\Users\\me", buff);
    }
}

static void TEST_get_module_directory()
{
    // invalid handle
    {
        HMODULE hmInvalid = reinterpret_cast<HMODULE>(stlsoft::integral_limits<std::uintptr_t>::maximum());

        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[261]; buff[0] = buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = '~';
            ss_size_t const n = system_traits_m_t::get_module_directory(hmInvalid, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_CHAR_EQ('~', buff[n]);
            TEST_CHAR_EQ('~', buff[STLSOFT_NUM_ELEMENTS(buff) - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[261]; buff[0] = buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = '~';
            ss_size_t const n = system_traits_w_t::get_module_directory(hmInvalid, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_CHAR_EQ(L'~', buff[n]);
            TEST_CHAR_EQ(L'~', buff[STLSOFT_NUM_ELEMENTS(buff) - 1]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_module_directory(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_EQ(0, n);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_module_directory(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_EQ(0, n);
        }
    }

    HMODULE                         hmKernel    =   ::LoadLibraryA("kernel32");
    stlsoft::scoped_handle<HMODULE> scoper_Kernel(hmKernel, ::FreeLibrary);

    // insufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_module_directory(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_module_directory(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>) — grows then fills
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_module_directory(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>) — grows then fills
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_module_directory(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }

    // sufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1001];
            ss_size_t const n = system_traits_m_t::get_module_directory(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1001];
            ss_size_t const n = system_traits_w_t::get_module_directory(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1001);
            ss_size_t const n = system_traits_w_t::get_module_directory(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(1001, '\0');
            ss_size_t const n = system_traits_m_t::get_module_directory(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(13, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }
    }
}

static void TEST_get_module_filename()
{
    // invalid handle
    {
        HMODULE hmInvalid = reinterpret_cast<HMODULE>(stlsoft::integral_limits<std::uintptr_t>::maximum());

        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[261]; buff[0] = buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = '~';
            ss_size_t const n = system_traits_m_t::get_module_filename(hmInvalid, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_CHAR_EQ('~', buff[n]);
            TEST_CHAR_EQ('~', buff[STLSOFT_NUM_ELEMENTS(buff) - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[261]; buff[0] = buff[STLSOFT_NUM_ELEMENTS(buff) - 1] = '~';
            ss_size_t const n = system_traits_w_t::get_module_filename(hmInvalid, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_CHAR_EQ(L'~', buff[n]);
            TEST_CHAR_EQ(L'~', buff[STLSOFT_NUM_ELEMENTS(buff) - 1]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1); buff[0] = '~';
            ss_size_t const n = system_traits_m_t::get_module_filename(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_INT_EQ(1, buff.size());
            TEST_CHAR_EQ('~', buff[n]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1); buff[0] = '~';
            ss_size_t const n = system_traits_w_t::get_module_filename(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_INT_EQ(1, buff.size());
            TEST_CHAR_EQ(L'~', buff[n]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const n = system_traits_m_t::get_module_filename(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_INT_EQ(0, buff.size());
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_module_filename(hmInvalid, buff);

            TEST_INT_EQ(ERROR_MOD_NOT_FOUND, ::GetLastError());
            TEST_INT_GE(0, n);
            TEST_INT_EQ(0, buff.size());
        }
    }

    HMODULE                         hmKernel    =   ::LoadLibraryA("kernel32");
    stlsoft::scoped_handle<HMODULE> scoper_Kernel(hmKernel, ::FreeLibrary);

    // insufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }

    // sufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1001];
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1001];
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, &buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1001);
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1001);
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(1001);
            ss_size_t const n = system_traits_m_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(1001);
            ss_size_t const n = system_traits_w_t::get_module_filename(hmKernel, buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(15, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }
}

static void TEST_get_system_directory()
{
    // insufficient memory
    {
        // passing character array (char) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_system_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ('~', buff[0]);
        }

        // passing  character array (wchar_t) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_system_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ(L'~', buff[0]);
        }

        // passing character array (char) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1];
            ss_size_t const n = system_traits_m_t::get_system_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1];
            ss_size_t const n = system_traits_w_t::get_system_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const n = system_traits_w_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const n = system_traits_m_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }

    // sufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[265];
            ss_size_t const n = system_traits_m_t::get_system_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[265];
            ss_size_t const n = system_traits_w_t::get_system_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(265);
            ss_size_t const n = system_traits_m_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(265);
            ss_size_t const n = system_traits_w_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t          buff(265);
            ss_size_t const n = system_traits_m_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(265);
            ss_size_t const n = system_traits_w_t::get_system_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }
}

static void TEST_get_windows_directory()
{
    // insufficient memory
    {
        // passing character array (char) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1] = { '~' };
            ss_size_t const n = system_traits_m_t::get_windows_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ('~', buff[0]);
        }

        // passing character array (wchar_t) - 0
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1] = { '~' };
            ss_size_t const n = system_traits_w_t::get_windows_directory(&buff[0], 0);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ(L'~', buff[0]);
        }

        // passing character array (char) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[1];
            ss_size_t const n = system_traits_m_t::get_windows_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ('\0', buff[0]);
        }

        // passing character array (wchar_t) - 1
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[1];
            ss_size_t const n = system_traits_w_t::get_windows_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_INSUFFICIENT_BUFFER, ::GetLastError());
            TEST_INT_GE(11, n);
            TEST_CHAR_EQ(L'\0', buff[0]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(1);
            ss_size_t const n = system_traits_m_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(1);
            ss_size_t const n = system_traits_w_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(0);
            ss_size_t const n = system_traits_m_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(0);
            ss_size_t const n = system_traits_w_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(4, n);
            TEST_INT_GT(n, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }

    // sufficient memory
    {
        // passing character array (char)
        {
            ::SetLastError(ERROR_SUCCESS);

            char            buff[265];
            ss_size_t const n = system_traits_m_t::get_windows_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing character array (wchar_t)
        {
            ::SetLastError(ERROR_SUCCESS);

            wchar_t         buff[265];
            ss_size_t const n = system_traits_w_t::get_windows_directory(&buff[0], STLSOFT_NUM_ELEMENTS(buff));

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_m_t          buff(265);
            ss_size_t const n = system_traits_m_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            ab_w_t          buff(265);
            ss_size_t const n = system_traits_w_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<char>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_m_t         buff(265);
            ss_size_t const n = system_traits_m_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ('\0', buff[n]);
            TEST_CHAR_NE('\0', buff[n - 1]);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            ::SetLastError(ERROR_SUCCESS);

            vec_w_t         buff(265);
            ss_size_t const n = system_traits_w_t::get_windows_directory(buff);

            TEST_INT_EQ(ERROR_SUCCESS, ::GetLastError());
            TEST_INT_GE(10, n);
            TEST_INT_EQ(265, buff.size());
            TEST_CHAR_EQ(L'\0', buff[n]);
            TEST_CHAR_NE(L'\0', buff[n - 1]);
        }
    }
}

static void TEST_get_current_process_path_ppFile_IS_BASENAME_m()
{
    typedef winstl::filesystem_traits<char>                 fs_traits_m_t;

    ss_size_t const need    =   system_traits_m_t::get_current_process_path(
                                    0
                                ,   static_cast<char*>(NULL)
                                ,   static_cast<char**>(NULL)
                                );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    ab_m_t          buff(need);
    char*           pFile   =   NULL;
    ss_size_t const n       =   system_traits_m_t::get_current_process_path(
                                    buff.size()
                                ,   &buff[0]
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    char const* const   sep =   fs_traits_m_t::find_last_path_name_separator(&buff[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &buff[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_m_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE('\0', *pFile);
    }
}

static void TEST_get_current_process_path_ppFile_IS_BASENAME_w()
{
    typedef winstl::filesystem_traits<wchar_t>              fs_traits_w_t;

    ss_size_t const need    =   system_traits_w_t::get_current_process_path(
                                    0
                                ,   static_cast<wchar_t*>(NULL)
                                ,   static_cast<wchar_t**>(NULL)
                                );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    ab_w_t          buff(need);
    wchar_t*        pFile   =   NULL;
    ss_size_t const n       =   system_traits_w_t::get_current_process_path(
                                    buff.size()
                                ,   &buff[0]
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    wchar_t const* const    sep =   fs_traits_w_t::find_last_path_name_separator(&buff[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &buff[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_w_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE(L'\0', *pFile);
    }
}

static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME_m()
{
    typedef winstl::filesystem_traits<char>                 fs_traits_m_t;

    ab_m_t          rb(0);
    char*           pFile   =   NULL;
    ss_size_t const n       =   system_traits_m_t::get_current_process_path(rb, &pFile);

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, rb.size()));

    char const* const   sep =   fs_traits_m_t::find_last_path_name_separator(&rb[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &rb[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_m_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE('\0', *pFile);
    }
}

static void TEST_get_current_process_path_rb_ppFile_IS_BASENAME_w()
{
    typedef winstl::filesystem_traits<wchar_t>              fs_traits_w_t;

    ab_w_t          rb(0);
    wchar_t*        pFile   =   NULL;
    ss_size_t const n       =   system_traits_w_t::get_current_process_path(rb, &pFile);

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, rb.size()));

    wchar_t const* const    sep =   fs_traits_w_t::find_last_path_name_separator(&rb[0]);

    /* absent any separator, the whole path is the basename */
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ((NULL == sep) ? &rb[0] : sep + 1, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(fs_traits_w_t::is_path_name_separator(*pFile));
        TEST_CHAR_NE(L'\0', *pFile);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

