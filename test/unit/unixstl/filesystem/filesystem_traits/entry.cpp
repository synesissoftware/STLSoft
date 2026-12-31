/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/unixstl/filesystem/filesystem_traits/entry.cpp
 *
 * Purpose: Unit-tests for `unixstl::filesystem_traits` resizeable-buffer
 *          `ensure_dir_end` / `remove_dir_end` (C2 empty-`""` behaviour;
 *          buffer size after remove; G3 strip-all trailing separators);
 *          and wide path classification / separator finders (Win-hosted
 *          absolute/UNC expects follow `_WIN32` traits rules);
 *          `get_full_path_name(..., ppFile)` — when `*ppFile` is
 *          non-`nullptr` it must address the basename, not the last
 *          path-name separator; with a trailing separator it must
 *          address the terminating NUL. The `wchar_t` overload is
 *          declared but not defined, so it is not instantiated here.
 *
 * Created: 15th October 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <unixstl/filesystem/filesystem_traits.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/memory/auto_buffer.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <vector>

/* Standard C header files */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ensure_dir_end_EMPTY_STAYS_EMPTY();
    static void TEST_ensure_dir_end_APPENDS_SEPARATOR();
    static void TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ENOMEM();
    static void TEST_remove_dir_end_SHRINKS_BUFFER();
    static void TEST_remove_dir_end_STRIPS_ALL_TRAILING_SEPARATORS();
    static void TEST_REMOVE_THEN_ENSURE_ROUND_TRIP();

    static void TEST_PATH_SEPARATORS();
    static void TEST_path_is_rooted_FROM_CLASSIFICATION();
    static void TEST_starts_with_dots();
    static void TEST_ensure_dir_end_AND_remove_dir_end_CSTRING();

    static void TEST_FIND_PATH_NAME_SEPARATORS_W();
    static void TEST_PATH_CLASSIFICATION_W();
    static void TEST_PATH_CLASSIFICATION_M_MATCHES_W();

    static void TEST_get_full_path_name_ppFile_IS_BASENAME();
    static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR();
    static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.unixstl.filesystem.filesystem_traits", verbosity))
    {
        XTESTS_RUN_CASE(TEST_ensure_dir_end_EMPTY_STAYS_EMPTY);
        XTESTS_RUN_CASE(TEST_ensure_dir_end_APPENDS_SEPARATOR);
        XTESTS_RUN_CASE(TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ENOMEM);
        XTESTS_RUN_CASE(TEST_remove_dir_end_SHRINKS_BUFFER);
        XTESTS_RUN_CASE(TEST_remove_dir_end_STRIPS_ALL_TRAILING_SEPARATORS);
        XTESTS_RUN_CASE(TEST_REMOVE_THEN_ENSURE_ROUND_TRIP);

        XTESTS_RUN_CASE(TEST_PATH_SEPARATORS);
        XTESTS_RUN_CASE(TEST_path_is_rooted_FROM_CLASSIFICATION);
        XTESTS_RUN_CASE(TEST_starts_with_dots);
        XTESTS_RUN_CASE(TEST_ensure_dir_end_AND_remove_dir_end_CSTRING);

        XTESTS_RUN_CASE(TEST_FIND_PATH_NAME_SEPARATORS_W);
        XTESTS_RUN_CASE(TEST_PATH_CLASSIFICATION_W);
        XTESTS_RUN_CASE(TEST_PATH_CLASSIFICATION_M_MATCHES_W);

        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_BASENAME);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR);
        XTESTS_RUN_CASE(TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef unixstl::filesystem_traits<char>                traits_m_t;
    typedef unixstl::filesystem_traits<wchar_t>             traits_w_t;
    typedef stlsoft::auto_buffer<char>                      ab_m_t;
    typedef std::vector<char>                               vec_m_t;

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


static void TEST_ensure_dir_end_EMPTY_STAYS_EMPTY()
{
    /* C-string empty: exercise the sized overload with an explicit
     * capacity. Calling the one-arg form on a tiny stack array such as
     * `char dirname[] = "\0"` makes GCC -Warray-bounds / -Wstringop-
     * overflow treat the capacity-0 append path as writing past the
     * object under -Werror, even when an empty early-out is present.
     */
    {
        char        dirname[8] = { 0 };
        size_t      n = 0;
        char*       r = traits_m_t::ensure_dir_end(
                            dirname
                        ,   0
                        ,   STLSOFT_NUM_ELEMENTS(dirname)
                        ,   &n
                        );

        TEST_MS_EQ("", dirname);
        TEST_INT_EQ(0, n);
        TEST_PTR_EQ(dirname + 0, r);
    }

#if __cplusplus >= 201103L

    {
        ab_m_t          buff = { '\0' };
        size_t const    r = traits_m_t::ensure_dir_end(buff);

        TEST_MS_EQ("", buff.data());
        TEST_INT_EQ(0, r);
        TEST_INT_EQ(1, buff.size());
    }
#endif

    {
        vec_m_t         buff(0);
        size_t const    r = traits_m_t::ensure_dir_end(buff);

        TEST_MS_EQ("", buff.data());
        TEST_INT_EQ(0, r);
        TEST_INT_EQ(0, buff.size());
    }

    {
        vec_m_t         buff(1, '\0');
        size_t const    r = traits_m_t::ensure_dir_end(buff);

        TEST_MS_EQ("", buff.data());
        TEST_INT_EQ(0, r);
        TEST_INT_EQ(1, buff.size());
    }
}

static void TEST_ensure_dir_end_APPENDS_SEPARATOR()
{
#if __cplusplus >= 201103L

    {
        ab_m_t          buff = { 'a', 'b', 'c', '\0' };
        size_t const    r = traits_m_t::ensure_dir_end(buff);

        TEST_MS_EQ("abc/", buff.data());
        TEST_INT_EQ(4, r);
        TEST_INT_EQ(5, buff.size());
    }
#endif

    {
        vec_m_t         buff;
        buff.push_back('a');
        buff.push_back('b');
        buff.push_back('c');
        buff.push_back('\0');

        size_t const    r = traits_m_t::ensure_dir_end(buff);

        TEST_MS_EQ("abc/", buff.data());
        TEST_INT_EQ(4, r);
        TEST_INT_EQ(5, buff.size());
    }
}

static void TEST_ensure_dir_end_RESIZE_FAILURE_SETS_ENOMEM()
{
    fail_resize_buffer  rb;

    rb.storage.push_back('a');
    rb.storage.push_back('b');
    rb.storage.push_back('c');
    rb.storage.push_back('\0');

    traits_m_t::set_last_error(0);

    size_t const        n = traits_m_t::ensure_dir_end(rb);

    TEST_INT_EQ(0, n);
    TEST_INT_EQ(4, rb.size());
    TEST_INT_EQ(ENOMEM, traits_m_t::get_last_error());
}

static void TEST_remove_dir_end_SHRINKS_BUFFER()
{
#if __cplusplus >= 201103L

    {
        ab_m_t          buff = { 'a', 'b', 'c', '/', '\0' };
        size_t const    r = traits_m_t::remove_dir_end(buff);

        TEST_MS_EQ("abc", buff.data());
        TEST_INT_EQ(3, r);
        TEST_INT_EQ(4, buff.size());
    }
#endif

    {
        vec_m_t         buff;
        buff.push_back('a');
        buff.push_back('b');
        buff.push_back('c');
        buff.push_back('/');
        buff.push_back('\0');

        size_t const    r = traits_m_t::remove_dir_end(buff);

        TEST_MS_EQ("abc", buff.data());
        TEST_INT_EQ(3, r);
        TEST_INT_EQ(4, buff.size());
    }
}

static void TEST_remove_dir_end_STRIPS_ALL_TRAILING_SEPARATORS()
{
    {
        char        dirname[] = "abc///";
        char*       r = traits_m_t::remove_dir_end(dirname);

        TEST_MS_EQ("abc", dirname);
        TEST_PTR_EQ(dirname + 0, r);
    }

#if __cplusplus >= 201103L

    {
        ab_m_t          buff = { 'a', 'b', 'c', '/', '/', '/', '\0' };
        size_t const    r = traits_m_t::remove_dir_end(buff);

        TEST_MS_EQ("abc", buff.data());
        TEST_INT_EQ(3, r);
        TEST_INT_EQ(4, buff.size());
    }
#endif

    {
        vec_m_t         buff;
        buff.push_back('a');
        buff.push_back('b');
        buff.push_back('c');
        buff.push_back('/');
        buff.push_back('/');
        buff.push_back('/');
        buff.push_back('\0');

        size_t const    r = traits_m_t::remove_dir_end(buff);

        TEST_MS_EQ("abc", buff.data());
        TEST_INT_EQ(3, r);
        TEST_INT_EQ(4, buff.size());
    }
}

static void TEST_REMOVE_THEN_ENSURE_ROUND_TRIP()
{
    vec_m_t         buff;
    buff.push_back('a');
    buff.push_back('b');
    buff.push_back('c');
    buff.push_back('/');
    buff.push_back('\0');

    size_t const    n_remove = traits_m_t::remove_dir_end(buff);

    TEST_INT_EQ(3, n_remove);
    TEST_INT_EQ(4, buff.size());
    TEST_MS_EQ("abc", buff.data());

    size_t const    n_ensure = traits_m_t::ensure_dir_end(buff);

    TEST_INT_EQ(4, n_ensure);
    TEST_INT_EQ(5, buff.size());
    TEST_MS_EQ("abc/", buff.data());
}

static unixstl::path_classification_t classify_m_(char const* path)
{
    unixstl::path_classification_results_m_t results = {};

    return traits_m_t::path_classify(
        path
    ,   ::strlen(path)
    ,   UNIXSTL_PATH_CLASSIFY_F_NONE
    ,   &results
    );
}

static void TEST_PATH_SEPARATORS()
{
    TEST_CHAR_EQ('/', traits_m_t::path_name_separator());
    TEST_CHAR_EQ(':', traits_m_t::path_separator());
}

static void TEST_path_is_rooted_FROM_CLASSIFICATION()
{
    TEST_BOOLEAN_TRUE(traits_m_t::path_is_rooted(classify_m_("/")));
    TEST_BOOLEAN_TRUE(traits_m_t::path_is_rooted(classify_m_("/usr")));
    TEST_BOOLEAN_FALSE(traits_m_t::path_is_rooted(classify_m_("relative")));
}

static void TEST_starts_with_dots()
{
    TEST_BOOLEAN_TRUE(traits_m_t::starts_with_dots("."));
    TEST_BOOLEAN_TRUE(traits_m_t::starts_with_dots(".."));
    TEST_BOOLEAN_FALSE(traits_m_t::starts_with_dots("file"));
}

static void TEST_ensure_dir_end_AND_remove_dir_end_CSTRING()
{
    char buf1[8] = "dir";

    traits_m_t::ensure_dir_end(buf1);

    TEST_CHAR_EQ('/', buf1[3]);
    TEST_CHAR_EQ('\0', buf1[4]);

    char buf2[] = "dir/";

    traits_m_t::remove_dir_end(buf2);

    TEST_MS_EQ("dir", buf2);
}

static void TEST_FIND_PATH_NAME_SEPARATORS_W()
{
    {
        wchar_t const* const path = L"/usr/local/bin";
        wchar_t const* const last = traits_w_t::find_last_path_name_separator(path);
        wchar_t const* const next = traits_w_t::find_next_path_name_separator(path);

        TEST_PTR_NOT_NULL(last);
        TEST_PTR_NOT_NULL(next);
        TEST_PTR_EQ(path + 0, next);
        TEST_PTR_EQ(path + 10, last);
        TEST_PTR_EQ(last, traits_w_t::find_last_path_name_separator(path, ::wcslen(path)));
        TEST_PTR_EQ(next, traits_w_t::find_next_path_name_separator(path, ::wcslen(path)));
    }

    {
        wchar_t const* const path = L"relative";

        TEST_PTR_NULL(traits_w_t::find_last_path_name_separator(path));
        TEST_PTR_NULL(traits_w_t::find_next_path_name_separator(path));
        TEST_PTR_NULL(traits_w_t::find_last_path_name_separator(path, 0));
        TEST_PTR_NULL(traits_w_t::find_next_path_name_separator(path, 0));
    }
}

static void TEST_PATH_CLASSIFICATION_W()
{
    TEST_BOOLEAN_TRUE(traits_w_t::path_is_rooted(L"/"));
    TEST_BOOLEAN_TRUE(traits_w_t::path_is_rooted(L"/tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_rooted(L"tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_rooted(L"", 0));

    TEST_BOOLEAN_FALSE(traits_w_t::path_is_absolute(L"tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_absolute(L"", 0));

#ifdef _WIN32

    /* Win-hosted UNIXSTL: slash-rooted is not absolute; "\\" is UNC. */
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_absolute(L"/tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_UNC(L"/tmp"));
    TEST_BOOLEAN_TRUE(traits_w_t::path_is_UNC(L"\\\\server\\share"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_UNC(L"/tmp", 4));
#else /* ? _WIN32 */

    /* Native Unix: absolute ≡ rooted; UNC always false. */
    TEST_BOOLEAN_TRUE(traits_w_t::path_is_absolute(L"/tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_UNC(L"/tmp"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_UNC(L"\\\\server\\share"));
    TEST_BOOLEAN_FALSE(traits_w_t::path_is_UNC(L"/tmp", 4));
#endif /* _WIN32 */
}

static void TEST_PATH_CLASSIFICATION_M_MATCHES_W()
{
    char const* const paths_m[] =
    {
        "/",
        "/tmp",
        "tmp",
        "a/b",
        "",
    };
    wchar_t const* const paths_w[] =
    {
        L"/",
        L"/tmp",
        L"tmp",
        L"a/b",
        L"",
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(paths_m); ++i)
    {
        size_t const len_m = ::strlen(paths_m[i]);
        size_t const len_w = ::wcslen(paths_w[i]);

        TEST_BOOLEAN_EQ(
            traits_m_t::path_is_rooted(paths_m[i])
        ,   traits_w_t::path_is_rooted(paths_w[i])
        );
        TEST_BOOLEAN_EQ(
            traits_m_t::path_is_rooted(paths_m[i], len_m)
        ,   traits_w_t::path_is_rooted(paths_w[i], len_w)
        );
        TEST_BOOLEAN_EQ(
            traits_m_t::path_is_absolute(paths_m[i])
        ,   traits_w_t::path_is_absolute(paths_w[i])
        );
        TEST_BOOLEAN_EQ(
            traits_m_t::path_is_absolute(paths_m[i], len_m)
        ,   traits_w_t::path_is_absolute(paths_w[i], len_w)
        );
        TEST_BOOLEAN_EQ(
            traits_m_t::path_is_UNC(paths_m[i])
        ,   traits_w_t::path_is_UNC(paths_w[i])
        );
    }}
}

static void TEST_get_full_path_name_ppFile_IS_BASENAME()
{
#ifdef _WIN32

    char const* const   fileName    =   "C:\\dir\\name.ext";
#else

    char const* const   fileName    =   "/dir/name.ext";
#endif
    char*               pFileProbe  =   NULL;
    size_t const        need        =   traits_m_t::get_full_path_name(
                                            fileName
                                        ,   0
                                        ,   static_cast<char*>(NULL)
                                        ,   &pFileProbe
                                        );

    XTESTS_REQUIRE(TEST_INT_GT(1, need));

    stlsoft::auto_buffer<char>  buff(need);
    char*                       pFile   =   NULL;
    size_t const                n       =   traits_m_t::get_full_path_name(
                                                fileName
                                            ,   buff.size()
                                            ,   &buff[0]
                                            ,   &pFile
                                            );

    XTESTS_REQUIRE(TEST_INT_GT(0, n));
    XTESTS_REQUIRE(TEST_INT_GE(n + 1, buff.size()));

    char const* const   sep =   traits_m_t::find_last_path_name_separator(&buff[0]);

    XTESTS_REQUIRE(TEST_PTR_NOT_NULL(sep));
    TEST_PTR_NOT_NULL(pFile);
    TEST_PTR_EQ(sep + 1, pFile);
    TEST_PTR_NE(sep, pFile);

    if (NULL != pFile)
    {
        TEST_BOOLEAN_FALSE(traits_m_t::is_path_name_separator(*pFile));
        TEST_MS_EQ("name.ext", pFile);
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
        size_t const    need_       =   traits_t_::get_full_path_name(              \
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
        size_t const    n_          =   traits_t_::get_full_path_name(              \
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

static void TEST_get_full_path_name_ppFile_IS_EMPTY_BASENAME_WHEN_TRAILING_SEPARATOR()
{
#ifdef _WIN32

    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_m_t, char, "C:\\");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_m_t, char, "C:\\dir\\name\\");
#else

    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_m_t, char, "/");
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_m_t, char, "/dir/name/");
#endif
    TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_(traits_m_t, char, "name/");
}

#undef TRAILING_SEPARATOR_EXPECT_EMPTY_BASENAME_

static void TEST_get_full_path_name_ppFile_IS_NULL_WHEN_PATH_NOT_WRITTEN()
{
    /* size probe */
    {
        char            sentinel;
        char*           pFile   =   &sentinel;
        size_t const n  =   traits_m_t::get_full_path_name(
                                        "/dir/name.ext"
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

        traits_m_t::get_full_path_name(
                                        "/dir/name.ext"
                                    ,   6
                                    ,   buff
                                    ,   &pFile
                                    );

        TEST_PTR_NULL(pFile);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

