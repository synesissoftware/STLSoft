/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/winstl/filesystem/filesystem_traits/entry.cpp
 *
 * Purpose: Unit-tests for `winstl::filesystem_traits` (incl. R9 traits vs
 *          classify UNC coarseness; Finding 10 string vs pc agreement);
 *          `get_full_path_name(..., ppFile)` — when `*ppFile` is
 *          non-`nullptr` it must address the basename, not the last
 *          path-name separator; with a trailing separator it must address
 *          the terminating NUL (or, for a quoted path, the closing quote).
 *
 * Created: 31st December 2008
 * Updated: 2nd January 2027
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/filesystem/filesystem_traits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/memory/auto_buffer.hpp>

/* Standard C++ header files */
#include <vector>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>

/* Coarse is_path_* coverage is intentional. */
#include <stlsoft/internal/warnings/push/suppress_deprecation_.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_basename_is_dots(); // => `basename_is_dots()` => `basename_is_dots()`
    static void TEST_starts_with_dots();

    static void TEST_ensure_dir_end(); // TODO: rename to `dirname_ensure_pns()`
    static void TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ERROR_OUTOFMEMORY();

    static void TEST_has_dir_end();

    static void TEST_remove_dir_end();
    static void TEST_REMOVE_THEN_ENSURE_ROUND_TRIP();

    static void TEST_find_last_path_name_separator();
    static void TEST_find_next_path_name_separator();

    static void TEST_path_is_rooted_C_STRING();
    static void TEST_path_is_rooted_COUNTED();
    //static void TEST_path_is_rooted_3();
    static void TEST_path_is_absolute_C_STRING();
    static void TEST_path_is_absolute_COUNTED();
    static void TEST_is_path_UNC_C_STRING();
    static void TEST_is_path_UNC_COUNTED();
    static void TEST_TRAITS_VS_CLASSIFY_UNC_COARSENESS();
    static void TEST_path_is_string_vs_pc();

    static void TEST_is_path_name_separator();
    static void TEST_is_root_designator();
    static void TEST_path_separator();
    static void TEST_path_name_separator();
    static void TEST_path_max();
    static void TEST_pattern_all();
    static void TEST_patterns_all();

    static void TEST_pathComparisonIsCaseSensitive();

    static void TEST_str_fs_compare();

    static void TEST_get_full_path_name_ppFile_IS_BASENAME_m();
    static void TEST_get_full_path_name_ppFile_IS_BASENAME_w();
    static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m();
    static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w();
    static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m();
    static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w();
    static void TEST_get_full_path_name_ppFile_WHEN_QUOTED_m();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char *argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSE_HELP_OR_VERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.winstl.filesystem.filesystem_traits", verbosity))
    {
        XTESTS_RUN_CASE(TEST_basename_is_dots);
        XTESTS_RUN_CASE(TEST_starts_with_dots);

        XTESTS_RUN_CASE(TEST_ensure_dir_end);
        XTESTS_RUN_CASE(TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ERROR_OUTOFMEMORY);

        XTESTS_RUN_CASE(TEST_has_dir_end);

        XTESTS_RUN_CASE(TEST_remove_dir_end);
        XTESTS_RUN_CASE(TEST_REMOVE_THEN_ENSURE_ROUND_TRIP);

        XTESTS_RUN_CASE(TEST_path_is_absolute_C_STRING);
        XTESTS_RUN_CASE(TEST_path_is_absolute_COUNTED);

        XTESTS_RUN_CASE(TEST_find_last_path_name_separator);
        XTESTS_RUN_CASE(TEST_find_next_path_name_separator);

        XTESTS_RUN_CASE(TEST_path_is_rooted_C_STRING);
        XTESTS_RUN_CASE(TEST_path_is_rooted_COUNTED);

        XTESTS_RUN_CASE(TEST_is_path_UNC_C_STRING);
        XTESTS_RUN_CASE(TEST_is_path_UNC_COUNTED);
        XTESTS_RUN_CASE(TEST_TRAITS_VS_CLASSIFY_UNC_COARSENESS);
        XTESTS_RUN_CASE(TEST_path_is_string_vs_pc);

        XTESTS_RUN_CASE(TEST_is_path_name_separator);
        XTESTS_RUN_CASE(TEST_is_root_designator);
        XTESTS_RUN_CASE(TEST_path_separator);
        XTESTS_RUN_CASE(TEST_path_name_separator);
        XTESTS_RUN_CASE(TEST_path_max);
        XTESTS_RUN_CASE(TEST_pattern_all);
        XTESTS_RUN_CASE(TEST_patterns_all);

        XTESTS_RUN_CASE(TEST_pathComparisonIsCaseSensitive);

        XTESTS_RUN_CASE(TEST_str_fs_compare);

        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_BASENAME_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_BASENAME_w);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_WHEN_QUOTED_m);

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
    typedef winstl::filesystem_traits<char>                 filesystem_traits_m_t;
    typedef winstl::filesystem_traits<wchar_t>              filesystem_traits_w_t;

    /* Resizeable-buffer model whose resize() always fails — used to lock
     * C5 OOM reporting without exhausting the process heap.
     */
    struct fail_resize_buffer
    {
        typedef char                                        value_type;
        typedef size_t                                      size_type;

        std::vector<char>                                   storage;

        size_type
        size() const
        {
            return storage.size();
        }

        bool
        empty() const
        {
            return storage.empty();
        }

        char&
        operator [](size_type i)
        {
            return storage[i];
        }

        char const&
        operator [](size_type i) const
        {
            return storage[i];
        }

        bool
        resize(size_type /* n */)
        {
            return false;
        }
    };


static void TEST_basename_is_dots()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots("a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::basename_is_dots("."));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::basename_is_dots(".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots("./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots("../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::basename_is_dots("../abc"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L"a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::basename_is_dots(L"."));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::basename_is_dots(L".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L"./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L"../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L"./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::basename_is_dots(L"../abc"));
    }
}

static void TEST_starts_with_dots()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots(""));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("a."));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots("."));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots("./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots(".a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots("./a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots(".."));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots("../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("..a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::starts_with_dots("../a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("..."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots(".../"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("...."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::starts_with_dots("..../"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L""));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"a."));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L"."));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L"./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L".a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L"./a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L".."));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L"../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"..a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::starts_with_dots(L"../a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"..."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L".../"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"...."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::starts_with_dots(L"..../"));
    }
}

static void TEST_ensure_dir_end()
{
    // empty string
    {
        /* C-string empty: exercise the sized overload with an explicit
         * capacity. Calling the one-arg form on a tiny stack array such as
         * `char dirname[] = "\0"` makes GCC -Warray-bounds / -Wstringop-
         * overflow treat the capacity-0 append path as writing past the
         * object under -Werror, even when an empty early-out is present.
         */

        // passing character array (char)
        {
            char        dirname[8] = { 0 };
            ss_size_t   n = 0;
            char*       r = filesystem_traits_m_t::ensure_dir_end(
                                dirname
                            ,   0
                            ,   STLSOFT_NUM_ELEMENTS(dirname)
                            ,   &n
                            );

            TEST_MS_EQ("", dirname);
            TEST_INT_EQ(0, n);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[8] = { 0 };
            ss_size_t   n = 0;
            wchar_t*    r = filesystem_traits_w_t::ensure_dir_end(
                                dirname
                            ,   0
                            ,   STLSOFT_NUM_ELEMENTS(dirname)
                            ,   &n
                            );

            TEST_WS_EQ(L"", dirname);
            TEST_INT_EQ(0, n);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("", buff.data());
            TEST_INT_EQ(0, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"", buff.data());
            TEST_INT_EQ(0, r);
        }
#endif

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_m_t         buff(0);
                ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

                TEST_MS_EQ("", buff.data());
                TEST_INT_EQ(0, r);
            }

            {
                vec_m_t         buff(1);
                ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

                TEST_MS_EQ("", buff.data());
                TEST_INT_EQ(0, r);
            }
        }

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_w_t         buff(0);
                ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

                TEST_WS_EQ(L"", buff.data());
                TEST_INT_EQ(0, r);
            }

            {
                vec_w_t         buff(1);
                ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

                TEST_WS_EQ(L"", buff.data());
                TEST_INT_EQ(0, r);
            }
        }
    }

    // needs a slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\0";
            char*       r = filesystem_traits_m_t::ensure_dir_end(dirname);

            TEST_MS_EQ("abc\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\0";
            wchar_t*    r = filesystem_traits_w_t::ensure_dir_end(dirname);

            TEST_WS_EQ(L"abc\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }
#endif
    }

    // does not need a slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\\";
            char*       r = filesystem_traits_m_t::ensure_dir_end(dirname);

            TEST_MS_EQ("abc\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\\";
            wchar_t*    r = filesystem_traits_w_t::ensure_dir_end(dirname);

            TEST_WS_EQ(L"abc\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\", buff.data());
            TEST_INT_EQ(4, r);
        }
#endif
    }

    // has excess slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\\\\";
            char*       r = filesystem_traits_m_t::ensure_dir_end(dirname);

            TEST_MS_EQ("abc\\\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\\\\";
            wchar_t*    r = filesystem_traits_w_t::ensure_dir_end(dirname);

            TEST_WS_EQ(L"abc\\\\", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\\\", buff.data());
            TEST_INT_EQ(5, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\\\", buff.data());
            TEST_INT_EQ(5, r);
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::ensure_dir_end(buff);

            TEST_MS_EQ("abc\\\\", buff.data());
            TEST_INT_EQ(5, r);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::ensure_dir_end(buff);

            TEST_WS_EQ(L"abc\\\\", buff.data());
            TEST_INT_EQ(5, r);
        }
#endif
    }
}

static void TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ERROR_OUTOFMEMORY()
{
    fail_resize_buffer  rb;

    rb.storage.push_back('a');
    rb.storage.push_back('b');
    rb.storage.push_back('c');
    rb.storage.push_back('\0');

    filesystem_traits_m_t::set_last_error(ERROR_SUCCESS);

    ss_size_t const     n = filesystem_traits_m_t::ensure_dir_end(rb);

    TEST_INT_EQ(0, n);
    TEST_INT_EQ(4, rb.size());
    TEST_INT_EQ(ERROR_OUTOFMEMORY, filesystem_traits_m_t::get_last_error());
}

static void TEST_has_dir_end()
{
    // empty string
    {
        // passing character array (char)
        {
            char    dirname[] = "\0";

            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(dirname));
        }

        // passing character array (wchar_t)
        {
            wchar_t dirname[] = L"\0";

            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(dirname));
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t  buff = { '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t  buff = { '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(buff));
        }
#endif

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_m_t buff(0);

                TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(buff));
            }

            {
                vec_m_t buff(1);

                TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(buff));
            }
        }

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_w_t buff(0);

                TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(buff));
            }

            {
                vec_w_t buff(1);

                TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(buff));
            }
        }
    }

    // needs a slash
    {
        // passing character array (char)
        {
            char    dirname[] = "abc\0";

            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(dirname));
        }

        // passing character array (wchar_t)
        {
            wchar_t dirname[] = L"abc\0";

            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(dirname));
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t  buff = { 'a', 'b', 'c', '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t  buff = { 'a', 'b', 'c', '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t buff = { 'a', 'b', 'c', '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t buff = { 'a', 'b', 'c', '\0' };

            TEST_BOOLEAN_FALSE(filesystem_traits_w_t::has_dir_end(buff));
        }
#endif
    }

    // does not need a slash
    {
        // passing character array (char)
        {
            char    dirname[] = "abc\\";

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(dirname));
        }

        // passing character array (wchar_t)
        {
            wchar_t dirname[] = L"abc\\";

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(dirname));
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t  buff = { 'a', 'b', 'c', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t  buff = { 'a', 'b', 'c', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t buff = { 'a', 'b', 'c', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t buff = { 'a', 'b', 'c', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(buff));
        }
#endif
    }

    // has excess slash
    {
        // passing character array (char)
        {
            char    dirname[] = "abc\\\\";

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(dirname));
        }

        // passing character array (wchar_t)
        {
            wchar_t dirname[] = L"abc\\\\";

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(dirname));
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t  buff = { 'a', 'b', 'c', '\\', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t  buff = { 'a', 'b', 'c', '\\', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t buff = { 'a', 'b', 'c', '\\', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_m_t::has_dir_end(buff));
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t buff = { 'a', 'b', 'c', '\\', '\\', '\0' };

            TEST_BOOLEAN_TRUE(filesystem_traits_w_t::has_dir_end(buff));
        }
#endif
    }
}

static void TEST_remove_dir_end()
{
    // empty string
    {
        // passing character array (char)
        {
            char        dirname[] = "\0";
            char*       r = filesystem_traits_m_t::remove_dir_end(dirname);

            TEST_MS_EQ("", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"\0";
            wchar_t*    r = filesystem_traits_w_t::remove_dir_end(dirname);

            TEST_WS_EQ(L"", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("", buff.data());
            TEST_INT_EQ(0, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"", buff.data());
            TEST_INT_EQ(0, r);
        }
#endif

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_m_t         buff(0);
                ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

                TEST_MS_EQ("", buff.data());
                TEST_INT_EQ(0, r);
            }

            {
                vec_m_t         buff(1);
                ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

                TEST_MS_EQ("", buff.data());
                TEST_INT_EQ(0, r);
            }
        }

        // passing resizeable buffer (vector<char>)
        {
            {
                vec_w_t         buff(0);
                ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

                TEST_WS_EQ(L"", buff.data());
                TEST_INT_EQ(0, r);
            }

            {
                vec_w_t         buff(1);
                ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

                TEST_WS_EQ(L"", buff.data());
                TEST_INT_EQ(0, r);
            }
        }
    }

    // needs a slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\0";
            char*       r = filesystem_traits_m_t::remove_dir_end(dirname);

            TEST_MS_EQ("abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\0";
            wchar_t*    r = filesystem_traits_w_t::remove_dir_end(dirname);

            TEST_WS_EQ(L"abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
        }
#endif
    }

    // does not need a slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\\";
            char*       r = filesystem_traits_m_t::remove_dir_end(dirname);

            TEST_MS_EQ("abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\\";
            wchar_t*    r = filesystem_traits_w_t::remove_dir_end(dirname);

            TEST_WS_EQ(L"abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }
#endif
    }

    // has excess slash
    {
        // passing character array (char)
        {
            char        dirname[] = "abc\\\\";
            char*       r = filesystem_traits_m_t::remove_dir_end(dirname);

            TEST_MS_EQ("abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

        // passing character array (wchar_t)
        {
            wchar_t     dirname[] = L"abc\\\\";
            wchar_t*    r = filesystem_traits_w_t::remove_dir_end(dirname);

            TEST_WS_EQ(L"abc", dirname);
            TEST_PTR_EQ(dirname + 0, r);
        }

#if __cplusplus >= 201103L

        // passing resizeable buffer (auto_buffer<char>)
        {
            ab_m_t          buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (auto_buffer<wchar_t>)
        {
            ab_w_t          buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (vector<char>)
        {
            vec_m_t         buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_m_t::remove_dir_end(buff);

            TEST_MS_EQ("abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }

        // passing resizeable buffer (vector<wchar_t>)
        {
            vec_w_t         buff = { 'a', 'b', 'c', '\\', '\\', '\0' };
            ss_size_t const r = filesystem_traits_w_t::remove_dir_end(buff);

            TEST_WS_EQ(L"abc", buff.data());
            TEST_INT_EQ(3, r);
            TEST_INT_EQ(4, buff.size());
        }
#endif
    }
}

static void TEST_REMOVE_THEN_ENSURE_ROUND_TRIP()
{
    vec_m_t         buff;
    buff.push_back('a');
    buff.push_back('b');
    buff.push_back('c');
    buff.push_back('\\');
    buff.push_back('\0');

    ss_size_t const n_remove = filesystem_traits_m_t::remove_dir_end(buff);

    TEST_INT_EQ(3, n_remove);
    TEST_INT_EQ(4, buff.size());
    TEST_MS_EQ("abc", buff.data());

    ss_size_t const n_ensure = filesystem_traits_m_t::ensure_dir_end(buff);

    TEST_INT_EQ(4, n_ensure);
    TEST_INT_EQ(5, buff.size());
    TEST_MS_EQ("abc\\", buff.data());
}

static void TEST_path_is_absolute_C_STRING()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/./a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\.\\a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\./a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("z:\\"));

        /* R10: non-ASCII lead byte is not a drive letter. */
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\xC0:\\a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\./a"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/./a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\.\\a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\./a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"z:\\"));

        /* R10: non-ASCII letter is not a drive letter. */
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\u00C0:\\a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\./a"));
    }
}

static void TEST_path_is_absolute_COUNTED()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(".", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(".", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("..", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("..", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("..", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/./a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("/./a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\.\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\.\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\.\\a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("H:\\a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute("H:\\./a"));

        /* Truncated UNC prefixes: complete path_is_* false; coarse is_* true. */
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share\\a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share\\a", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\./a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\./a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute("\\\\svr\\share\\./a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share\\./a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute("\\\\svr\\share\\./a", 3));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L".", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L".", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"..", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"..", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"..", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/./a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"/./a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\.\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\.\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\.\\a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"H:\\a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::path_is_absolute(L"H:\\./a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share\\a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share\\a", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\./a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\./a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::path_is_absolute(L"\\\\svr\\share\\./a", 3));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share\\./a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_absolute(L"\\\\svr\\share\\./a", 3));
    }
}

static void TEST_find_last_path_name_separator()
{
    {
        TEST_PTR_NULL(filesystem_traits_m_t::find_last_path_name_separator(""));
        TEST_PTR_NULL(filesystem_traits_m_t::find_last_path_name_separator("abc"));
        TEST_PTR_NULL(filesystem_traits_m_t::find_last_path_name_separator("abc_"));

        {
            char const input[] = "\\";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "/";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "\\abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "/abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc/";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc/def\\";

            TEST_PTR_EQ(input + 7, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc\\def/";

            TEST_PTR_EQ(input + 7, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc/def\\ghi";

            TEST_PTR_EQ(input + 7, filesystem_traits_m_t::find_last_path_name_separator(input));
        }

        {
            char const input[] = "abc\\def/ghi";

            TEST_PTR_EQ(input + 7, filesystem_traits_m_t::find_last_path_name_separator(input));
        }
    }

    {
        TEST_PTR_NULL(filesystem_traits_w_t::find_last_path_name_separator(L""));
        TEST_PTR_NULL(filesystem_traits_w_t::find_last_path_name_separator(L"abc"));
        TEST_PTR_NULL(filesystem_traits_w_t::find_last_path_name_separator(L"abc_"));

        {
            wchar_t const input[] = L"\\";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"/";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"\\abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"/abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/def\\";

            TEST_PTR_EQ(input + 7, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\def/";

            TEST_PTR_EQ(input + 7, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/def\\ghi";

            TEST_PTR_EQ(input + 7, filesystem_traits_w_t::find_last_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\def/ghi";

            TEST_PTR_EQ(input + 7, filesystem_traits_w_t::find_last_path_name_separator(input));
        }
    }
}

static void TEST_find_next_path_name_separator()
{
    {
        TEST_PTR_NULL(filesystem_traits_m_t::find_next_path_name_separator(""));
        TEST_PTR_NULL(filesystem_traits_m_t::find_next_path_name_separator("abc"));
        TEST_PTR_NULL(filesystem_traits_m_t::find_next_path_name_separator("abc_"));

        {
            char const input[] = "\\";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "/";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "\\abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "/abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc/";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc/def\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc\\def/";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc/def\\ghi";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }

        {
            char const input[] = "abc\\def/ghi";

            TEST_PTR_EQ(input + 3, filesystem_traits_m_t::find_next_path_name_separator(input));
        }
    }

    {
        TEST_PTR_NULL(filesystem_traits_w_t::find_next_path_name_separator(L""));
        TEST_PTR_NULL(filesystem_traits_w_t::find_next_path_name_separator(L"abc"));
        TEST_PTR_NULL(filesystem_traits_w_t::find_next_path_name_separator(L"abc_"));

        {
            wchar_t const input[] = L"\\";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"/";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"\\abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"/abc";

            TEST_PTR_EQ(input + 0, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/def\\";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\def/";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc/def\\ghi";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }

        {
            wchar_t const input[] = L"abc\\def/ghi";

            TEST_PTR_EQ(input + 3, filesystem_traits_w_t::find_next_path_name_separator(input));
        }
    }
}

static void TEST_path_is_rooted_C_STRING()
{
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(""));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("a"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("."));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(".."));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./abc"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../abc"));

    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/a"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/./a"));

    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\a"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\.\\a"));

    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\a"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\./a"));

    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\a"));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\./a"));
}

static void TEST_path_is_rooted_COUNTED()
{
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("a", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("a", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(".", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(".", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("..", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("..", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("..", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../", 3));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./abc"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("./abc"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../abc"));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("../abc"));

    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("/", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("/a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/a", 1));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/a", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("/./a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/./a", 1));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("/./a", 4));

    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\a", 1));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\a", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\.\\a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\.\\a", 1));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\.\\a", 4));

    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\", 2));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\", 3));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\a", 0));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\a", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("H:\\a", 2));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\a", 3));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("H:\\./a"));

    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share", 1)); /* single sep */
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share", 2)); /* incomplete */
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share", 3));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share", 2));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share", 3));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\a", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\a", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\a", 3));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share\\a", 2));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share\\a", 3));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\./a", 0));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\./a", 1));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\./a", 2));
    TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted("\\\\svr\\share\\./a", 3));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share\\./a", 2));
    TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted("\\\\svr\\share\\./a", 3));
}

static void TEST_is_path_UNC_C_STRING()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC(".."));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/./a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\.\\a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\a"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\./a"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\a"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\./a"));
    }
}

static void TEST_is_path_UNC_COUNTED()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC(".", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC(".", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("..", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("..", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("..", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("./abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("../abc"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/./a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("/./a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\.\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\.\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\.\\a", 4));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\a", 1));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\a", 2));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\a", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("H:\\./a"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share", 1));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\a", 1));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\a", 3));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\./a", 0));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\./a", 1));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\./a", 2));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC("\\\\svr\\share\\./a", 3));
    }
}

/* R9 revised: is_path_* = coarse (deprecated); path_is_* = complete
 * classification.
 */
static void TEST_TRAITS_VS_CLASSIFY_UNC_COARSENESS()
{
    filesystem_traits_m_t::path_classification_results_type results;

    /* Incomplete host-only: coarse is_* true; complete path_is_* false. */
    {
        char const* const path = "\\\\svr";

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_UNC(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(path));

        filesystem_traits_m_t::path_classification_type const pc =
            filesystem_traits_m_t::path_classify(path, 5u, 0, &results);

        TEST_INT_EQ(int(winstl_C_PathType_UncIncomplete), int(pc));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(pc));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_rooted(pc));
    }

    /* Complete root: coarse and complete agree. */
    {
        char const* const path = "\\\\svr\\share";

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_UNC(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_UNC(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_absolute(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute(path));

        filesystem_traits_m_t::path_classification_type const pc =
            filesystem_traits_m_t::path_classify(path, 11u, 0, &results);

        TEST_INT_EQ(int(winstl_C_PathType_UncRooted), int(pc));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_absolute(pc));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted(pc));
    }

    /* Slash-rooted: not absolute; rooted on both string families. */
    {
        char const* const path = "\\foo";

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_UNC(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_UNC(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_absolute(path));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_rooted(path));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted(path));

        filesystem_traits_m_t::path_classification_type const pc =
            filesystem_traits_m_t::path_classify(path, 4u, 0, &results);

        TEST_INT_EQ(int(winstl_C_PathType_SlashRooted), int(pc));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::path_is_absolute(pc));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::path_is_rooted(pc));
    }
}

/* Finding 10: systematic string vs path_is_*(pc) cross-check.
 *
 * Complete string path_is_absolute / path_is_rooted agree with the pc
 * predicates. Coarse is_path_UNC still over-accepts incomplete / Invalid
 * \\\\-prefixed forms. Rows below lock that split.
 */
#define TRAITS_STRING_VS_PC_(                                                   \
    path                                                                        \
,   expected_kind                                                               \
,   str_unc                                                                     \
,   str_abs                                                                     \
,   str_rt                                                                      \
,   pc_abs                                                                      \
,   pc_rt                                                                       \
)                                                                               \
                                                                                \
    do                                                                          \
    {                                                                           \
        char const* const                                       path_   =       \
            (path);                                                             \
        size_t const                                            cch_    =       \
            strlen(path_);                                                      \
        filesystem_traits_m_t::path_classification_results_type results_;       \
        filesystem_traits_m_t::path_classification_type const   pc_     =       \
            filesystem_traits_m_t::path_classify(                               \
                path_, cch_, 0, &results_                                       \
            );                                                                  \
                                                                                \
        TEST_INT_EQ(                                                            \
            (str_unc) ? 1 : 0                                                   \
        ,   filesystem_traits_m_t::is_path_UNC(path_) ? 1 : 0                   \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (str_abs) ? 1 : 0                                                   \
        ,   filesystem_traits_m_t::path_is_absolute(path_) ? 1 : 0              \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (str_rt) ? 1 : 0                                                    \
        ,   filesystem_traits_m_t::path_is_rooted(path_) ? 1 : 0                \
        );                                                                      \
        TEST_INT_EQ(int(expected_kind), int(pc_));                              \
        TEST_INT_EQ(                                                            \
            (pc_abs) ? 1 : 0                                                    \
        ,   filesystem_traits_m_t::path_is_absolute(pc_) ? 1 : 0                \
        );                                                                      \
        TEST_INT_EQ(                                                            \
            (pc_rt) ? 1 : 0                                                     \
        ,   filesystem_traits_m_t::path_is_rooted(pc_) ? 1 : 0                  \
        );                                                                      \
    } while (0)

static void TEST_path_is_string_vs_pc()
{
    /* Portable / drive — string and pc agree. */
    TRAITS_STRING_VS_PC_(
        "", winstl_C_PathType_Empty, 0, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "file.txt", winstl_C_PathType_Relative, 0, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\foo", winstl_C_PathType_SlashRooted, 0, 0, 1, 0, 1
    );
    TRAITS_STRING_VS_PC_(
        "C:foo", winstl_C_PathType_DriveLetterRelative, 0, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "C:\\", winstl_C_PathType_DriveLetterRooted, 0, 1, 1, 1, 1
    );
    TRAITS_STRING_VS_PC_(
        "C:\\a\\b", winstl_C_PathType_DriveLetterRooted, 0, 1, 1, 1, 1
    );

    /* Complete classic UNC — string and pc agree (absolute + rooted). */
    TRAITS_STRING_VS_PC_(
        "\\\\svr\\share", winstl_C_PathType_UncRooted, 1, 1, 1, 1, 1
    );
    TRAITS_STRING_VS_PC_(
        "\\\\svr\\share\\", winstl_C_PathType_UncRooted, 1, 1, 1, 1, 1
    );
    TRAITS_STRING_VS_PC_(
        "\\\\svr\\share\\a", winstl_C_PathType_UncRooted, 1, 1, 1, 1, 1
    );
    TRAITS_STRING_VS_PC_(
        "\\\\a\\b", winstl_C_PathType_UncRooted, 1, 1, 1, 1, 1
    );

    /* Incomplete / bare UNC — coarse is_path_UNC over-accepts; complete
     * string path_is_* agree with pc (not absolute / rooted).
     */
    TRAITS_STRING_VS_PC_(
        "\\\\", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\a", winstl_C_PathType_UncIncomplete, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\ab", winstl_C_PathType_UncIncomplete, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\svr", winstl_C_PathType_UncIncomplete, 1, 0, 0, 0, 0
    );

    /* Long-path FS — absolute agrees; is_path_UNC is prefix-coarse. */
    TRAITS_STRING_VS_PC_(
        "\\\\?\\C:\\a", winstl_C_PathType_DriveLetterRooted, 1, 1, 1, 1, 1
    );
    TRAITS_STRING_VS_PC_(
        "\\\\?\\UNC\\h\\s", winstl_C_PathType_UncRooted, 1, 1, 1, 1, 1
    );

    /* Long-path / device Invalid — coarse is_path_UNC over-accepts;
     * complete string path_is_* agree with pc (not absolute / rooted).
     */
    TRAITS_STRING_VS_PC_(
        "\\\\?\\C:", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\?\\C:foo", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\?\\UNC", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\?\\foo\\bar", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
    TRAITS_STRING_VS_PC_(
        "\\\\.\\PhysicalDrive0", winstl_C_PathType_Invalid, 1, 0, 0, 0, 0
    );
}

static void TEST_is_path_name_separator()
{
    {
        for (int ch = '\0'; 256 != ch; ++ch)
        {
            switch (ch)
            {
            case '/':
            case '\\':

                TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_path_name_separator(char(ch)));
                break;
            default:

                TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_name_separator(char(ch)));
                break;
            }
        }
    }

    {
        for (int ch = L'\0'; 256 != ch; ++ch)
        {
            switch (ch)
            {
            case L'/':
            case L'\\':

                TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_path_name_separator(wchar_t(ch)));
                break;
            default:

                TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_name_separator(wchar_t(ch)));
                break;
            }
        }
    }
}

static void TEST_is_root_designator()
{
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator(""));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator("abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator("abc/def"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_root_designator("/"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_root_designator("\\"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator("C:"));

        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_root_designator("C:/"));
        TEST_BOOLEAN_TRUE(filesystem_traits_m_t::is_root_designator("C:\\"));

        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator("C:/abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_root_designator("C:\\abc"));
    }

    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L""));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L"abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L"abc/def"));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_root_designator(L"/"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_root_designator(L"\\"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L"C:"));

        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_root_designator(L"C:/"));
        TEST_BOOLEAN_TRUE(filesystem_traits_w_t::is_root_designator(L"C:\\"));

        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L"C:/abc"));
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_root_designator(L"C:\\abc"));
    }
}

static void TEST_path_separator()
{
    {
        TEST_CHAR_EQ(';', filesystem_traits_m_t::path_separator());
    }

    {
        TEST_CHAR_EQ(L';', filesystem_traits_w_t::path_separator());
    }
}

static void TEST_path_name_separator()
{
    {
        TEST_CHAR_EQ('\\', filesystem_traits_m_t::path_name_separator());
    }

    {
        TEST_CHAR_EQ(L'\\', filesystem_traits_w_t::path_name_separator());
    }
}

static void TEST_path_max()
{
    {
        TEST_INT_EQ(_MAX_PATH, filesystem_traits_m_t::path_max());
    }

    {
        TEST_INT_EQ(32771, filesystem_traits_w_t::path_max());
    }
}

static void TEST_pattern_all()
{
    {
        TEST_MS_EQ("*.*", filesystem_traits_m_t::pattern_all());
    }

    {
        TEST_WS_EQ(L"*.*", filesystem_traits_w_t::pattern_all());
    }
}

static void TEST_patterns_all()
{
    {
        {
            auto const pa = filesystem_traits_m_t::patterns_all();

            TEST_MS_EQ("*.*", pa[0]);
            TEST_PTR_NULL(pa[1]);
        }

        {
            auto const pa = filesystem_traits_w_t::patterns_all();

            TEST_WS_EQ(L"*.*", pa[0]);
            TEST_PTR_NULL(pa[1]);
        }
    }

    {
        {
            ss_size_t   n;
            auto const  pa = filesystem_traits_m_t::patterns_all(&n);

            TEST_INT_EQ(1, n);
            TEST_MS_EQ("*.*", pa[0]);
            TEST_PTR_NULL(pa[1]);
        }

        {
            ss_size_t   n;
            auto const  pa = filesystem_traits_w_t::patterns_all(&n);

            TEST_INT_EQ(1, n);
            TEST_WS_EQ(L"*.*", pa[0]);
            TEST_PTR_NULL(pa[1]);
        }
    }
}

static void TEST_pathComparisonIsCaseSensitive()
{
    TEST_ENUM_EQ(0, filesystem_traits_m_t::pathComparisonIsCaseSensitive);
}

static void TEST_str_fs_compare()
{
    // char
    {
        // case agnostic
        {
            TEST_INT_EQ(0, filesystem_traits_m_t::str_fs_compare("", ""));

        }

        // same case
        {
            TEST_INT_EQ(0, filesystem_traits_m_t::str_fs_compare("abc", "abc"));
            TEST_INT_LT(0, filesystem_traits_m_t::str_fs_compare("abc", "abd"));
            TEST_INT_GT(0, filesystem_traits_m_t::str_fs_compare("abd", "abc"));

            TEST_INT_EQ(0, filesystem_traits_m_t::str_fs_compare("C:\\dir\\file.ext", "C:\\dir\\file.ext"));
        }

        // mixed case
        {
            TEST_INT_EQ(0, filesystem_traits_m_t::str_fs_compare("abc", "ABc"));
            TEST_INT_LT(0, filesystem_traits_m_t::str_fs_compare("aBC", "abD"));
            TEST_INT_GT(0, filesystem_traits_m_t::str_fs_compare("aBD", "Abc"));

            TEST_INT_EQ(0, filesystem_traits_m_t::str_fs_compare("C:\\DIR\\FILE.EXT", "c:\\dir\\file.ext"));
        }
    }

    {
        // case agnostic
        {
            TEST_INT_EQ(0, filesystem_traits_w_t::str_fs_compare(L"", L""));

        }

        // same case
        {
            TEST_INT_EQ(0, filesystem_traits_w_t::str_fs_compare(L"abc", L"abc"));
            TEST_INT_LT(0, filesystem_traits_w_t::str_fs_compare(L"abc", L"abd"));
            TEST_INT_GT(0, filesystem_traits_w_t::str_fs_compare(L"abd", L"abc"));

            TEST_INT_EQ(0, filesystem_traits_w_t::str_fs_compare(L"C:\\dir\\file.ext", L"C:\\dir\\file.ext"));
        }

        // mixed case
        {
            TEST_INT_EQ(0, filesystem_traits_w_t::str_fs_compare(L"abc", L"ABc"));
            TEST_INT_LT(0, filesystem_traits_w_t::str_fs_compare(L"aBC", L"abD"));
            TEST_INT_GT(0, filesystem_traits_w_t::str_fs_compare(L"aBD", L"Abc"));

            TEST_INT_EQ(0, filesystem_traits_w_t::str_fs_compare(L"C:\\DIR\\FILE.EXT", L"c:\\dir\\file.ext"));
        }
    }
}

static void TEST_get_full_path_name_ppFile_IS_BASENAME_m()
{
    char const* const   fileName    =   "C:\\dir\\name.ext";
    char*               pFileProbe  =   NULL;
    ss_size_t const     need        =   filesystem_traits_m_t::get_full_path_name(
                                            fileName
                                        ,   0
                                        ,   static_cast<char*>(NULL)
                                        ,   &pFileProbe
                                        );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    ab_m_t          buff(need);
    char*           pFile   =   NULL;
    ss_size_t const n       =   filesystem_traits_m_t::get_full_path_name(
                                    fileName
                                ,   buff.size()
                                ,   &buff[0]
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    char const* const   sep =   filesystem_traits_m_t::find_last_path_name_separator(&buff[0]);

    XTESTS_REQUIRE(TEST_PTR_NOT_NULL(sep));
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ(sep + 1, pFile);
    TEST_PTR_NE(sep, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_m_t::is_path_name_separator(*pFile));
        TEST_MS_EQ("name.ext", pFile);
    }
}

static void TEST_get_full_path_name_ppFile_IS_BASENAME_w()
{
    wchar_t const* const    fileName    =   L"C:\\dir\\name.ext";
    wchar_t*                pFileProbe  =   NULL;
    ss_size_t const         need        =   filesystem_traits_w_t::get_full_path_name(
                                                fileName
                                            ,   0
                                            ,   static_cast<wchar_t*>(NULL)
                                            ,   &pFileProbe
                                            );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    ab_w_t          buff(need);
    wchar_t*        pFile   =   NULL;
    ss_size_t const n       =   filesystem_traits_w_t::get_full_path_name(
                                    fileName
                                ,   buff.size()
                                ,   &buff[0]
                                ,   &pFile
                                );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    wchar_t const* const    sep =   filesystem_traits_w_t::find_last_path_name_separator(&buff[0]);

    XTESTS_REQUIRE(TEST_PTR_NOT_NULL(sep));
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ(sep + 1, pFile);
    TEST_PTR_NE(sep, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(filesystem_traits_w_t::is_path_name_separator(*pFile));
        TEST_WS_EQ(L"name.ext", pFile);
    }
}

/* A path with a trailing separator has an empty basename, so `*ppFile`
 * must be non-NULL and address the terminating NUL.
 *
 * This is a macro so that failures are reported at the invoking line.
 */
#define TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_t_, char_t_, path_)        \
                                                                                    \
    do                                                                              \
    {                                                                               \
        char_t_*        pFileProbe_ =   NULL;                                       \
        ss_size_t const need_       =   traits_t_::get_full_path_name(              \
                                            (path_)                                 \
                                        ,   0                                       \
                                        ,   static_cast<char_t_*>(NULL)             \
                                        ,   &pFileProbe_                            \
                                        );                                          \
                                                                                    \
        XTESTS_REQUIRE(TEST_INT_GT(1, need_));                                      \
                                                                                    \
        stlsoft::auto_buffer<char_t_>   buff_(need_);                               \
        char_t_*        pFile_      =   NULL;                                       \
        ss_size_t const n_          =   traits_t_::get_full_path_name(              \
                                            (path_)                                 \
                                        ,   buff_.size()                            \
                                        ,   &buff_[0]                               \
                                        ,   &pFile_                                 \
                                        );                                          \
                                                                                    \
        XTESTS_REQUIRE(TEST_INT_GT(0, n_));                                         \
        XTESTS_REQUIRE(TEST_INT_GE(n_ + 1, buff_.size()));                          \
        TEST_BOOLEAN_TRUE(traits_t_::is_path_name_separator(buff_[n_ - 1]));        \
                                                                                    \
        TEST_PTR_NOT_NULL(pFile_);                                                  \
        TEST_PTR_EQ(&buff_[0] + n_, pFile_);                                        \
        if (NULL != pFile_)                                                         \
        {                                                                           \
            TEST_CHAR_EQ(static_cast<char_t_>('\0'), *pFile_);                      \
        }                                                                           \
    } while (0)

static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_m()
{
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "C:\\");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "C:\\dir\\name\\");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "C:/dir/name/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_m_t, char, "name\\");
}

static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR_w()
{
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"C:\\");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"C:\\dir\\name\\");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"C:/dir/name/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(filesystem_traits_w_t, wchar_t, L"name\\");
}

#undef TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_

/* The multibyte form retains surrounding quotes, so the closing quote
 * follows the basename: it is the one case in which an empty basename is
 * not addressed as a NUL.
 */
static void TEST_get_full_path_name_ppFile_WHEN_QUOTED_m()
{
    {
        char            buff[64];
        char*           pFile   =   NULL;
        ss_size_t const n       =   filesystem_traits_m_t::get_full_path_name(
                                        "\"C:\\dir\\name.ext\""
                                    ,   STLSOFT_NUM_ELEMENTS(buff)
                                    ,   buff
                                    ,   &pFile
                                    );

        XTESTS_REQUIRE(TEST_INT_GT(0, n));
        TEST_MS_EQ("\"C:\\dir\\name.ext\"", buff);
        TEST_PTR_NOT_NULL(pFile);
        if (NULL != pFile)
        {
            TEST_MS_EQ("name.ext\"", pFile);
        }
    }

    {
        char            buff[64];
        char*           pFile   =   NULL;
        ss_size_t const n       =   filesystem_traits_m_t::get_full_path_name(
                                        "\"C:\\dir\\name\\\""
                                    ,   STLSOFT_NUM_ELEMENTS(buff)
                                    ,   buff
                                    ,   &pFile
                                    );

        XTESTS_REQUIRE(TEST_INT_GT(0, n));
        TEST_MS_EQ("\"C:\\dir\\name\\\"", buff);
        TEST_PTR_NOT_NULL(pFile);
        TEST_PTR_EQ(&buff[0] + (n - 1), pFile);
        if (NULL != pFile)
        {
            TEST_MS_EQ("\"", pFile);
        }
    }
}

static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_m()
{
    /* size probe */
    {
        char            sentinel;
        char*           pFile   =   &sentinel;
        ss_size_t const n =   filesystem_traits_m_t::get_full_path_name(
                                        "C:\\dir\\name.ext"
                                    ,   0
                                    ,   static_cast<char*>(NULL)
                                    ,   &pFile
                                    );

        TEST_INT_GT(0, n);
        TEST_PTR_NULL(pFile);
    }

    /* insufficient buffer; zeroed so that it is always NUL-terminated */
    {
        char            sentinel;
        char            buff[64] =  { 0 };
        char*           pFile   =   &sentinel;

        filesystem_traits_m_t::get_full_path_name(
                                        "C:\\dir\\name.ext"
                                    ,   6
                                    ,   buff
                                    ,   &pFile
                                    );

        TEST_PTR_NULL(pFile);
    }
}

static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN_w()
{
    /* size probe */
    {
        wchar_t         sentinel;
        wchar_t*        pFile   =   &sentinel;
        ss_size_t const n =   filesystem_traits_w_t::get_full_path_name(
                                        L"C:\\dir\\name.ext"
                                    ,   0
                                    ,   static_cast<wchar_t*>(NULL)
                                    ,   &pFile
                                    );

        TEST_INT_GT(0, n);
        TEST_PTR_NULL(pFile);
    }

    /* insufficient buffer; zeroed so that it is always NUL-terminated */
    {
        wchar_t         sentinel;
        wchar_t         buff[64] =  { 0 };
        wchar_t*        pFile   =   &sentinel;

        filesystem_traits_w_t::get_full_path_name(
                                        L"C:\\dir\\name.ext"
                                    ,   6
                                    ,   buff
                                    ,   &pFile
                                    );

        TEST_PTR_NULL(pFile);
    }
}
} // anonymous namespace

#include <stlsoft/internal/warnings/pop/suppress_deprecation_.h>

/* ///////////////////////////// end of file //////////////////////////// */

