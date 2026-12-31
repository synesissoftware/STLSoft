/* /////////////////////////////////////////////////////////////////////////
 * File:    test/component/winstl/filesystem/path/entry.cpp
 *
 * Purpose: Component tests for `winstl::basic_path`.
 *
 * Created: 9th August 2026
 * Updated: 29th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */



/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <winstl/filesystem/path.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <winstl/exception/winstl_exception.hpp>

/* Standard C++ header files */
#include <sstream>
#include <string>

/* Standard C header files */
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ASSIGNMENT_C_STRING();
    static void TEST_ASSIGNMENT_COPY();
    static void TEST_ASSIGNMENT_SAS();
    static void TEST_CANONICALISE();
    static void TEST_CONSTRUCT_C_STRING();
    static void TEST_CONSTRUCT_C_STRING_N();
    static void TEST_CONSTRUCT_COPY();
    static void TEST_CONSTRUCT_DEFAULT();
    static void TEST_CONSTRUCT_EMPTY();
    static void TEST_CONSTRUCT_NULL();
    static void TEST_CONSTRUCT_SAS();
    static void TEST_COPY_BUFFER();
    static void TEST_EXISTS_AND_ABSOLUTE();
    static void TEST_JOIN();
    static void TEST_MAKE_ABSOLUTE_INVALID_CHARACTER();
    static void TEST_POP();
    static void TEST_POP_EXT();
    static void TEST_POP_FILE();
    static void TEST_PUSH();
    static void TEST_PUSH_ABSOLUTE();
    static void TEST_PUSH_SEP();
    static void TEST_ROOT();
    static void TEST_STREAM_INSERTION();
    static void TEST_WIDE_CONSTRUCT_AND_PUSH();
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
        XTESTS_RUN_CASE(TEST_ASSIGNMENT_C_STRING);
        XTESTS_RUN_CASE(TEST_ASSIGNMENT_COPY);
        XTESTS_RUN_CASE(TEST_ASSIGNMENT_SAS);
        XTESTS_RUN_CASE(TEST_CANONICALISE);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_C_STRING);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_C_STRING_N);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_COPY);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_DEFAULT);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_EMPTY);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_NULL);
        XTESTS_RUN_CASE(TEST_CONSTRUCT_SAS);
        XTESTS_RUN_CASE(TEST_COPY_BUFFER);
        XTESTS_RUN_CASE(TEST_EXISTS_AND_ABSOLUTE);
        XTESTS_RUN_CASE(TEST_JOIN);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_MAKE_ABSOLUTE_INVALID_CHARACTER, winstl::winstl_exception);
        XTESTS_RUN_CASE(TEST_POP);
        XTESTS_RUN_CASE(TEST_POP_EXT);
        XTESTS_RUN_CASE(TEST_POP_FILE);
        XTESTS_RUN_CASE(TEST_PUSH);
        XTESTS_RUN_CASE(TEST_PUSH_ABSOLUTE);
        XTESTS_RUN_CASE(TEST_PUSH_SEP);
        XTESTS_RUN_CASE(TEST_ROOT);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);
        XTESTS_RUN_CASE(TEST_WIDE_CONSTRUCT_AND_PUSH);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

typedef winstl::basic_path<char>        path_m_t;
typedef winstl::basic_path<wchar_t>     path_w_t;

#define TEST_PATH_SLICE_EQ_(expected, slice) \
    \
    do \
    { \
        TEST_INT_EQ(strlen(expected), (slice).len); \
        if (0u != (slice).len) \
        { \
            TEST_MS_EQ_N((expected), (slice).ptr, static_cast<int>((slice).len)); \
        } \
    } while (0)

#define TEST_PATH_CONTENTS_(path, expected, expected_file, expected_ext) \
    \
    do \
    { \
        TEST_BOOLEAN_FALSE((path).empty()); \
        TEST_INT_EQ(strlen(expected), (path).size()); \
        TEST_INT_EQ(strlen(expected), (path).length()); \
        TEST_MS_EQ((expected), (path).c_str()); \
        TEST_PATH_SLICE_EQ_((expected_file), (path).get_file()); \
        TEST_PATH_SLICE_EQ_((expected_ext), (path).get_ext()); \
        TEST_BOOLEAN_TRUE((path) == (expected)); \
        TEST_BOOLEAN_TRUE((expected) == (path)); \
        TEST_BOOLEAN_TRUE((path) == (path)); \
        TEST_BOOLEAN_TRUE((path) != "abc"); \
        TEST_BOOLEAN_TRUE("abc" != (path)); \
    } while (0)

#define TEST_PATH_EMPTY_(path) \
    \
    do \
    { \
        TEST_BOOLEAN_TRUE((path).empty()); \
        TEST_INT_EQ(0u, (path).size()); \
        TEST_INT_EQ(0u, (path).length()); \
        TEST_MS_EQ("", (path).c_str()); \
        TEST_PATH_SLICE_EQ_("", (path).get_file()); \
        TEST_PATH_SLICE_EQ_("", (path).get_ext()); \
        TEST_BOOLEAN_TRUE((path) == ""); \
        TEST_BOOLEAN_TRUE("" == (path)); \
        TEST_BOOLEAN_TRUE((path) == (path)); \
        TEST_BOOLEAN_TRUE((path) != "XX"); \
        TEST_BOOLEAN_TRUE("XX" != (path)); \
    } while (0)

static void TEST_ASSIGNMENT_C_STRING()
{
    {
        path_m_t path;

        path = "abc.def";

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path;

        path = "H:\\abc.def";

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path;

        path = "H:\\mno\\abc.def";

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_ASSIGNMENT_COPY()
{
    {
        path_m_t path_("abc.def");
        path_m_t path;

        path = path_;

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path_("H:\\abc.def");
        path_m_t path;

        path = path_;

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path_("H:\\mno\\abc.def");
        path_m_t path;

        path = path_;

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_ASSIGNMENT_SAS()
{
    {
        path_m_t path;

        path = std::string("abc.def");

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path;

        path = std::string("H:\\abc.def");

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path;

        path = std::string("H:\\mno\\abc.def");

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_CANONICALISE()
{
    struct canonicalisation_pair
    {
        char const* pre;
        char const* post;
    };

    static canonicalisation_pair const pairs[] =
    {
        {   "abc",                                                                  NULL,       },
        {   "../abc",                                                               "..\\abc",  },
        {   ".././abc",                                                             "..\\abc",  },
        {   "./abc",                                                                "abc",      },
        {   "../../abc",                                                            "..\\..\\abc", },
        {   "../../abc/..",                                                         "..\\..",   },
        {   "././././././././././abc/././././././././././././././././././",         "abc",      },
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(pairs); ++i)
    {
        char const* const   pre     =   pairs[i].pre;
        char const* const   post    =   (NULL != pairs[i].post) ? pairs[i].post : pairs[i].pre;
        path_m_t            path(pre);

        path.canonicalise();

        TEST_MS_EQ(post, path.c_str());
    }
}

static void TEST_CONSTRUCT_C_STRING()
{
    {
        path_m_t path("abc.def");

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path("H:\\abc.def");

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path("H:\\mno\\abc.def");

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_CONSTRUCT_C_STRING_N()
{
    {
        path_m_t path("abc.def", 7);

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path("H:\\abc.def", 10);

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path("H:\\mno\\abc.def", 14);

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_CONSTRUCT_COPY()
{
    {
        path_m_t path_("abc.def");
        path_m_t path(path_);

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path_("H:\\abc.def");
        path_m_t path(path_);

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path_("H:\\mno\\abc.def");
        path_m_t path(path_);

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_CONSTRUCT_DEFAULT()
{
    path_m_t path;

    TEST_PATH_EMPTY_(path);
}

static void TEST_CONSTRUCT_EMPTY()
{
    {
        path_m_t path("");

        TEST_PATH_EMPTY_(path);
    }

    {
        path_m_t path0("");
        path_m_t path(path0);

        TEST_PATH_EMPTY_(path);
    }
}

static void TEST_CONSTRUCT_NULL()
{
    {
        path_m_t path(static_cast<char const*>(0));

        TEST_PATH_EMPTY_(path);
    }

    {
        path_m_t path(static_cast<char const*>(0), 0u);

        TEST_PATH_EMPTY_(path);
    }
}

static void TEST_CONSTRUCT_SAS()
{
    {
        path_m_t path(std::string("abc.def"));

        TEST_PATH_CONTENTS_(path, "abc.def", "abc.def", ".def");
    }

    {
        path_m_t path(std::string("H:\\abc.def"));

        TEST_PATH_CONTENTS_(path, "H:\\abc.def", "abc.def", ".def");
    }

    {
        path_m_t path(std::string("H:\\mno\\abc.def"));

        TEST_PATH_CONTENTS_(path, "H:\\mno\\abc.def", "abc.def", ".def");
    }
}

static void TEST_COPY_BUFFER()
{
    {
        path_m_t path;

        TEST_INT_EQ(path.size(), path.copy(NULL, 0));
    }

    {
        path_m_t    path("/");
        char        buff[101];

        TEST_INT_EQ(path.size(), path.copy(NULL, 0));

        for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(buff); ++i)
        {
            size_t const cch = path.copy(&buff[0], i);

            if (i <= path.size())
            {
                TEST_INT_EQ(i, cch);
                TEST_MS_EQ_N(path.c_str(), buff, static_cast<int>(i));
            }
            else
            {
                TEST_INT_EQ(path.size(), cch);
                TEST_MS_EQ(path.c_str(), buff);
            }
        }
    }

    {
        path_m_t    path("H:\\xyz\\mno\\abc.def");
        char        buff[101];

        TEST_INT_EQ(path.size(), path.copy(NULL, 0));

        for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(buff); ++i)
        {
            size_t const cch = path.copy(&buff[0], i);

            if (i <= path.size())
            {
                TEST_INT_EQ(i, cch);
                TEST_MS_EQ_N(path.c_str(), buff, static_cast<int>(i));
            }
            else
            {
                TEST_INT_EQ(path.size(), cch);
                TEST_MS_EQ(path.c_str(), buff);
            }
        }
    }
}

static void TEST_EXISTS_AND_ABSOLUTE()
{
    path_m_t empty;
    path_m_t relative("abc.def");
    path_m_t drive_absolute("H:\\abc.def");
    path_m_t unc_absolute("\\\\server\\share\\abc.def");
    path_m_t rooted("/xyz");

    TEST_BOOLEAN_FALSE(empty.exists());
    TEST_BOOLEAN_FALSE(relative.is_absolute());
    TEST_BOOLEAN_FALSE(relative.is_rooted());
    TEST_BOOLEAN_TRUE(drive_absolute.is_absolute());
    TEST_BOOLEAN_TRUE(drive_absolute.is_rooted());
    TEST_BOOLEAN_TRUE(unc_absolute.is_absolute());
    TEST_BOOLEAN_TRUE(unc_absolute.is_rooted());
    TEST_BOOLEAN_TRUE(rooted.is_rooted());
    TEST_BOOLEAN_FALSE(drive_absolute.has_sep());
    TEST_BOOLEAN_TRUE(path_m_t("H:\\").has_sep());
}

static void TEST_JOIN()
{
    winstl::path p("C:/temp");

    p.push("file.txt");

    TEST_MS_EQ("C:/temp/file.txt", stlsoft::c_str_ptr_a(p));
}

static void TEST_MAKE_ABSOLUTE_INVALID_CHARACTER()
{
    path_m_t path("|");

    path.make_absolute();
}

static void TEST_POP()
{
    {
        path_m_t path1;
        path_m_t path2;

        path1.pop();

        TEST_MS_EQ(path2.c_str(), path1.c_str());
    }

    {
        path_m_t path1;
        path_m_t path2;

        path1.pop(false);

        TEST_MS_EQ(path2.c_str(), path1.c_str());
    }

    {
        path_m_t path1("abc.def");
        path_m_t path2;

        path1.pop();

        TEST_MS_EQ(path2.c_str(), path1.c_str());
    }

    {
        path_m_t path("H:\\abc.def");

        path.pop();

        TEST_MS_EQ_APPROX("H:\\", path.c_str());
    }

    {
        path_m_t path("H:\\xyz\\mno\\abc.def");

        path.pop();
        TEST_MS_EQ_APPROX("H:\\xyz\\mno", path.c_str());
        path.pop();
        TEST_MS_EQ_APPROX("H:\\xyz", path.c_str());
        path.pop();
        TEST_MS_EQ_APPROX("H:\\", path.c_str());
        path.pop();
        TEST_MS_EQ_APPROX("H:\\", path.c_str());
    }

    {
        path_m_t path("H:\\xyz\\mno\\abc.def");

        path.pop(false);
        TEST_MS_EQ_APPROX("H:\\xyz\\mno\\", path.c_str());
        path.pop(false);
        TEST_MS_EQ_APPROX("H:\\xyz\\", path.c_str());
        path.pop(false);
        TEST_MS_EQ_APPROX("H:\\", path.c_str());
        path.pop(false);
        TEST_MS_EQ_APPROX("H:\\", path.c_str());
    }

    {
        path_m_t path("\\\\server\\share\\xyz\\mno\\abc.def");

        path.pop();
        TEST_MS_EQ("\\\\server\\share\\xyz\\mno", path.c_str());
        path.pop();
        TEST_MS_EQ("\\\\server\\share\\xyz", path.c_str());
        path.pop();
        TEST_MS_EQ("\\\\server\\share\\", path.c_str());
        path.pop();
        TEST_MS_EQ("\\\\server\\share\\", path.c_str());
    }

    {
        path_m_t path("/xyz/mno/abc.def");

        path.pop();
        TEST_MS_EQ("/xyz/mno", path.c_str());
        path.pop();
        TEST_MS_EQ("/xyz", path.c_str());
        path.pop();
        TEST_MS_EQ("/", path.c_str());
        path.pop();
        TEST_MS_EQ("/", path.c_str());
    }

    {
        path_m_t path("/xyz/mno/abc.def");

        path.pop(false);
        TEST_MS_EQ("/xyz/mno/", path.c_str());
        path.pop(false);
        TEST_MS_EQ("/xyz/", path.c_str());
        path.pop(false);
        TEST_MS_EQ("/", path.c_str());
        path.pop(false);
        TEST_MS_EQ("/", path.c_str());
    }
}

static void TEST_POP_EXT()
{
    {
        path_m_t path("H:\\xyz\\mno\\abc.def");

        path.pop_ext();
        TEST_MS_EQ("H:\\xyz\\mno\\abc", path.c_str());
        path.pop_ext();
        TEST_MS_EQ("H:\\xyz\\mno\\abc", path.c_str());
    }

    {
        path_m_t path("H:\\abc.def");

        path.pop_ext();
        TEST_MS_EQ("H:\\abc", path.c_str());
        path.pop_ext();
        TEST_MS_EQ("H:\\abc", path.c_str());
    }

    {
        path_m_t path("H:\\abc");

        path.pop_ext();
        TEST_MS_EQ("H:\\abc", path.c_str());
    }

    {
        path_m_t path("H:\\");

        path.pop_ext();
        TEST_MS_EQ("H:\\", path.c_str());
    }

    {
        path_m_t path("/");

        path.pop_ext();
        TEST_MS_EQ("/", path.c_str());
    }

    {
        path_m_t path("abc.def");

        path.pop_ext();
        TEST_MS_EQ("abc", path.c_str());
        path.pop_ext();
        TEST_MS_EQ("abc", path.c_str());
    }
}

static void TEST_POP_FILE()
{
    {
        path_m_t path("H:\\xyz\\mno\\abc.def");

        path.pop();
        TEST_MS_EQ("H:\\xyz\\mno", path.c_str());
        path.pop();
        TEST_MS_EQ("H:\\xyz", path.c_str());
    }

    {
        path_m_t path("H:\\abc.def");

        path.pop();
        TEST_MS_EQ("H:\\", path.c_str());
        path.pop();
        TEST_MS_EQ("H:\\", path.c_str());
    }

    {
        path_m_t path("H:\\abc\\");

        path.pop();
        TEST_MS_EQ("H:\\", path.c_str());
    }

    {
        path_m_t path("abc.def");

        path.pop();
        TEST_MS_EQ("", path.c_str());
        path.pop();
        TEST_MS_EQ("", path.c_str());
    }
}

static void TEST_PUSH()
{
    {
        path_m_t path;

        path.push("H:");
        TEST_MS_EQ("H:", path.c_str());
    }

    {
        path_m_t path;

        path.push("H:", true);
        TEST_MS_EQ("H:\\", path.c_str());
    }

    {
        path_m_t path;

        path.push("H:\\", false);
        TEST_MS_EQ("H:\\", path.c_str());
    }

    {
        path_m_t path;

        path.push("H:\\dir", false);
        TEST_MS_EQ("H:\\dir", path.c_str());
        path.clear();
        path.push("H:\\dir", true);
        TEST_MS_EQ("H:\\dir\\", path.c_str());
    }

    {
        path_m_t path;

        path.push("abc");
        TEST_MS_EQ("abc", path.c_str());
        path.clear();
        path.push("abc", true);
        TEST_MS_EQ("abc\\", path.c_str());
    }

    {
        path_m_t path;

        path.push("/");
        TEST_MS_EQ("/", path.c_str());
        path.clear();
        path.push("/", true);
        TEST_MS_EQ("/", path.c_str());
    }

    {
        path_m_t path;

        path.push("\\\\server\\share");
        TEST_MS_EQ("\\\\server\\share", path.c_str());
        path.clear();
        path.push("\\\\server\\share", true);
        TEST_MS_EQ("\\\\server\\share\\", path.c_str());
    }
}

static void TEST_PUSH_ABSOLUTE()
{
    path_m_t path;

    path /= "\\\\server\\share\\directory\\abc.def";
    TEST_MS_EQ("\\\\server\\share\\directory\\abc.def", path.c_str());

    path /= "\\\\server\\share\\directory\\abc.def";
    TEST_MS_EQ("\\\\server\\share\\directory\\abc.def", path.c_str());

    path.pop();
    TEST_MS_EQ("\\\\server\\share\\directory", path.c_str());

    path.push("dir2");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2", path.c_str());

    path.push("dir3");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3", path.c_str());

    path.push("abc.def");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.def", path.c_str());

    path.pop_ext();
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc", path.c_str());

    path.push_ext("DEF");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.DEF", path.c_str());

    path.push_ext("GHI");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.DEF.GHI", path.c_str());

    path.pop_ext();
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.DEF", path.c_str());

    path.pop_ext();
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc", path.c_str());

    path.pop_ext();
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc", path.c_str());

    path.push_ext(".def");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.def", path.c_str());

    path.pop_ext();
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc", path.c_str());

    path.push_ext(".");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc.", path.c_str());

    path.push_ext("def");
    TEST_MS_EQ("\\\\server\\share\\directory\\dir2\\dir3\\abc..def", path.c_str());
}

static void TEST_PUSH_SEP()
{
    path_m_t path("H:\\dir");

    path.push_sep();
    TEST_MS_EQ("H:\\dir\\", path.c_str());

    path.push_sep();
    TEST_MS_EQ("H:\\dir\\", path.c_str());

    path.pop_sep();
    TEST_MS_EQ("H:\\dir", path.c_str());
}

static void TEST_ROOT()
{
    path_m_t path = path_m_t::root("H:\\abc.def");

    TEST_MS_EQ("H:\\abc.def", path.c_str());
}

static void TEST_STREAM_INSERTION()
{
    winstl::path_a const    p("C:/temp/file.txt");
    std::ostringstream      stm;

    stm << p;

    TEST_MS_EQ(stlsoft::c_str_ptr_a(p), stm.str().c_str());
}

static void TEST_WIDE_CONSTRUCT_AND_PUSH()
{
    path_w_t path(L"H:\\abc.def");

    TEST_BOOLEAN_FALSE(path.empty());
    TEST_INT_EQ(10u, path.size());
    TEST_WS_EQ(L"H:\\abc.def", path.c_str());
    TEST_INT_EQ(7u, path.get_file().len);
    TEST_INT_EQ(4u, path.get_ext().len);

    path.pop();
    TEST_WS_EQ(L"H:\\", path.c_str());

    path.push(L"xyz");
    TEST_WS_EQ(L"H:\\xyz", path.c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

