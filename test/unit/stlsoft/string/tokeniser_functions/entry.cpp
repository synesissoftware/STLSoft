/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/tokeniser_functions/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::find_next_token()`.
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

#include <stlsoft/string/tokeniser_functions.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stddef.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_find_next_token_BOUNDED_DELIMITERS();
    static void TEST_find_next_token_BOUNDED_TOKEN_SEQUENCES();
    static void TEST_find_next_token_NUL_DELIMITERS();
    static void TEST_find_next_token_NUL_TOKEN_SEQUENCES();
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
        XTESTS_RUN_CASE(TEST_find_next_token_BOUNDED_DELIMITERS);
        XTESTS_RUN_CASE(TEST_find_next_token_BOUNDED_TOKEN_SEQUENCES);
        XTESTS_RUN_CASE(TEST_find_next_token_NUL_DELIMITERS);
        XTESTS_RUN_CASE(TEST_find_next_token_NUL_TOKEN_SEQUENCES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_find_next_token_BOUNDED_DELIMITERS()
{
    {
        char const          str[]   =   "";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);
    }

    {
        char const          str[]   =   ",";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);
    }

    {
        char const          str[]   =   ",,";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_PTR_EQ(p0, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);
    }

    {
        char const          str[]   =   ",,,";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_PTR_EQ(p0, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(str + 2, p0);
        TEST_PTR_EQ(str + 2, p1);
        TEST_PTR_EQ(p0, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(p0, p);
    }

    {
        char const          str[]   =   "abc";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(0, static_cast<int>(p0 - str));
        TEST_INT_EQ(3, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(end, p);
    }

    {
        char const          str[]   =   "abc,";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(0, static_cast<int>(p0 - str));
        TEST_INT_EQ(3, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(end, p);
    }

    {
        char const          str[]   =   ",abc";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(1, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str + 1, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(4, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str + 1, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(end, p);
    }

    {
        char const          str[]   =   ",abc,";
        char const*         p0      =   str;
        char const*         p1      =   str;
        char const* const   end     =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        char const*         p;

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(1, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str + 1, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(4, static_cast<int>(p1 - str));
        TEST_PTR_EQ(str + 1, p);

        p = stlsoft::find_next_token(p0, p1, end, ',');

        TEST_PTR_EQ(end, p0);
        TEST_PTR_EQ(end, p1);
        TEST_PTR_EQ(end, p);
    }
}

static void TEST_find_next_token_BOUNDED_TOKEN_SEQUENCES()
{
    {
        char const  str[]       =   "abc";
        char const* tokens[]    =
        {
            "abc",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def";
        char const* tokens[]    =
        {
            "abc",
            "def",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def,ghi";
        char const* tokens[]    =
        {
            "abc",
            "def",
            "ghi",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def,ghi,jkl";
        char const* tokens[]    =
        {
            "abc",
            "def",
            "ghi",
            "jkl",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   ",abc,def,ghi,jkl,";
        char const* tokens[]    =
        {
            "",
            "abc",
            "def",
            "ghi",
            "jkl",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   ",abc,,def,ghi,,,jkl";
        char const* tokens[]    =
        {
            "",
            "abc",
            "",
            "def",
            "ghi",
            "",
            "",
            "jkl",
        };
        char const*         p0  =   str;
        char const*         p1  =   str;
        char const* const   end =   str + (STLSOFT_NUM_ELEMENTS(str) - 1);
        size_t              i   =   0;

        for (; end != stlsoft::find_next_token(p0, p1, end, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }
}

static void TEST_find_next_token_NUL_DELIMITERS()
{
    {
        char const  str[]   =   "";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 0, p0);
        TEST_PTR_EQ(str + 0, p1);
        TEST_BOOLEAN_FALSE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 0, p0);
        TEST_PTR_EQ(str + 0, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   ",";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   ",,";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 2, p0);
        TEST_PTR_EQ(str + 2, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 2, p0);
        TEST_PTR_EQ(str + 2, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   ",,,";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 1, p0);
        TEST_PTR_EQ(str + 1, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 2, p0);
        TEST_PTR_EQ(str + 2, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 3, p0);
        TEST_PTR_EQ(str + 3, p1);
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 3, p0);
        TEST_PTR_EQ(str + 3, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   "abc";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(0, static_cast<int>(p0 - str));
        TEST_INT_EQ(3, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 3, p0);
        TEST_PTR_EQ(str + 3, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   "abc,";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(0, static_cast<int>(p0 - str));
        TEST_INT_EQ(3, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 4, p0);
        TEST_PTR_EQ(str + 4, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   ",abc";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(1, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(4, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 4, p0);
        TEST_PTR_EQ(str + 4, p1);
        TEST_BOOLEAN_FALSE(b);
    }

    {
        char const  str[]   =   ",abc,";
        char const* p0      =   str;
        char const* p1      =   str;
        bool        b;

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(1, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_INT_EQ(1, static_cast<int>(p0 - str));
        TEST_INT_EQ(4, static_cast<int>(p1 - str));
        TEST_BOOLEAN_TRUE(b);

        b = stlsoft::find_next_token(p0, p1, ',');

        TEST_PTR_EQ(str + 5, p0);
        TEST_PTR_EQ(str + 5, p1);
        TEST_BOOLEAN_FALSE(b);
    }
}

static void TEST_find_next_token_NUL_TOKEN_SEQUENCES()
{
    {
        char const  str[]       =   "abc";
        char const* tokens[]    =
        {
            "abc",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def";
        char const* tokens[]    =
        {
            "abc",
            "def",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def,ghi";
        char const* tokens[]    =
        {
            "abc",
            "def",
            "ghi",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   "abc,def,ghi,jkl";
        char const* tokens[]    =
        {
            "abc",
            "def",
            "ghi",
            "jkl",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   ",abc,def,ghi,jkl,";
        char const* tokens[]    =
        {
            "",
            "abc",
            "def",
            "ghi",
            "jkl",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }

    {
        char const  str[]       =   ",abc,,def,ghi,,,jkl";
        char const* tokens[]    =
        {
            "",
            "abc",
            "",
            "def",
            "ghi",
            "",
            "",
            "jkl",
        };
        char const* p0  =   str;
        char const* p1  =   str;
        size_t      i   =   0;

        for (; stlsoft::find_next_token(p0, p1, ','); ++i)
        {
            TEST_MS_EQ_N(tokens[i], p0, (p1 - p0));
        }

        TEST_INT_EQ(
            static_cast<int>(STLSOFT_NUM_ELEMENTS(tokens))
        ,   static_cast<int>(i)
        );
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

