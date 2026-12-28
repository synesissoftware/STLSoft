/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/string/BSTR_functions.C/entry.c
 *
 * Purpose: Scratch test for BSTR functions.
 *
 * Created: 31st May 2010
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#include <comstl/string/BSTR_functions.h>

/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/util/dimensionof.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_comstl_C_BSTR_create_w_NULL_AND_EMPTY(void);
static void TEST_comstl_C_BSTR_create_w_CONTENT(void);
static void TEST_comstl_C_BSTR_create_a_NULL_AND_EMPTY(void);
static void TEST_comstl_C_BSTR_create_a_CONTENT(void);
static void TEST_comstl_C_BSTR_create_len_w(void);
static void TEST_comstl_C_BSTR_create_len_a(void);
static void TEST_comstl_C_BSTR_compare(void);
static void TEST_comstl_C_BSTR_compare_EMPTY(void);
static void TEST_comstl_C_BSTR_compare_EMBEDDED_NUL(void);
static void TEST_comstl_C_BSTR_compare_PREFIX_LENGTH(void);


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char **argv)
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.comstl.string.BSTR_functions.C", verbosity))
    {
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_w_NULL_AND_EMPTY);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_w_CONTENT);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_a_NULL_AND_EMPTY);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_a_CONTENT);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_len_w);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_create_len_a);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_compare);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_compare_EMPTY);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_compare_EMBEDDED_NUL);
        XTESTS_RUN_CASE(TEST_comstl_C_BSTR_compare_PREFIX_LENGTH);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static wchar_t const* m2w(char const* s)
{
    static wchar_t w[1001];

    MultiByteToWideChar(0, 0, s, -1, w, dimensionof(w));

    return w;
}



// NOTE: These are not true unit-tests, since we could be out of memory
// to allocate the BSTR. In practice, however, this'll never happen
// (unless we drive the system in/close to out-of-memory conditions).

static void TEST_comstl_C_BSTR_create_w_NULL_AND_EMPTY(void)
{
    {
        BSTR s = comstl_C_BSTR_create_w(NULL);

        TEST_PTR_NULL(s);
        TEST_INT_EQ(0u, SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));
    }

    {
        BSTR s = comstl_C_BSTR_create_w(L"");

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(0u, SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));

        comstl_C_BSTR_destroy(s);
    }
}

static void TEST_comstl_C_BSTR_create_w_CONTENT(void)
{
    wchar_t const* const strings[] =
    {
            L""
        ,   L"a"
        ,   L"abc"
        ,   L"abcdefghijklmnopqrstuvwxyz"
        ,   L"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
    };

    { size_t i; for (i = 0; i != dimensionof(strings); ++i)
    {
        BSTR const s = comstl_C_BSTR_create_w(strings[i]);

        TEST_WS_EQ(strings[i], s);
        TEST_INT_EQ(wcslen(strings[i]), SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));

        comstl_C_BSTR_destroy(s);
    }}
}

static void TEST_comstl_C_BSTR_create_a_NULL_AND_EMPTY(void)
{
    {
        BSTR s = comstl_C_BSTR_create_a(NULL);

        TEST_PTR_NULL(s);
    }

    {
        BSTR s = comstl_C_BSTR_create_a("");

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(0u, SysStringLen(s));

        comstl_C_BSTR_destroy(s);
    }
}

static void TEST_comstl_C_BSTR_create_a_CONTENT(void)
{
    char const* const strings[] =
    {
            ""
        ,   "a"
        ,   "abc"
        ,   "abcdefghijklmnopqrstuvwxyz"
        ,   "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
    };

    { size_t i; for (i = 0; i != dimensionof(strings); ++i)
    {
        BSTR const s = comstl_C_BSTR_create_a(strings[i]);

        TEST_WS_EQ(m2w(strings[i]), s);
        TEST_INT_EQ(strlen(strings[i]), SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));

        comstl_C_BSTR_destroy(s);
    }}
}

static void TEST_comstl_C_BSTR_create_len_w(void)
{
    wchar_t const alphabet[] = L"abcdefghijklmnopqrstuvwxyz";

    { size_t i; for (i = 0; i != dimensionof(alphabet); ++i)
    {
        BSTR const s = comstl_C_BSTR_create_len_w(alphabet, i);

        TEST_WS_EQ_N(alphabet, s, (int)i);
        TEST_INT_EQ(i, SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));

        comstl_C_BSTR_destroy(s);
    }}
}

static void TEST_comstl_C_BSTR_create_len_a(void)
{
    char const alphabet[] = "abcdefghijklmnopqrstuvwxyz";

    { size_t i; for (i = 0; i != dimensionof(alphabet); ++i)
    {
        BSTR const s = comstl_C_BSTR_create_len_a(alphabet, i);

        TEST_WS_EQ_N(m2w(alphabet), s, (int)i);
        TEST_INT_EQ(i, SysStringLen(s));
        TEST_INT_EQ(SysStringLen(s), comstl_C_BSTR_len(s));

        comstl_C_BSTR_destroy(s);
    }}
}

static void TEST_comstl_C_BSTR_compare(void)
{
    BSTR    abc =   SysAllocString(L"abc");
    BSTR    def =   SysAllocString(L"def");

    TEST_INT_EQ(0, comstl_C_BSTR_compare(NULL, NULL));
    TEST_INT_EQ(0, comstl_C_BSTR_compare(abc, abc));
    TEST_INT_NE(0, comstl_C_BSTR_compare(abc, def));
    TEST_INT_NE(0, comstl_C_BSTR_compare(def, abc));

    TEST_INT_LT(0, comstl_C_BSTR_compare(NULL, abc));
    TEST_INT_GT(0, comstl_C_BSTR_compare(abc, NULL));
    TEST_INT_LT(0, comstl_C_BSTR_compare(NULL, def));
    TEST_INT_GT(0, comstl_C_BSTR_compare(def, NULL));
    TEST_INT_LT(0, comstl_C_BSTR_compare(abc, def));
    TEST_INT_GT(0, comstl_C_BSTR_compare(def, abc));

    comstl_C_BSTR_destroy(abc);
    comstl_C_BSTR_destroy(def);
}

static void TEST_comstl_C_BSTR_compare_EMPTY(void)
{
    BSTR const empty = comstl_C_BSTR_create_w(L"");
    BSTR const a = comstl_C_BSTR_create_w(L"a");

    TEST_PTR_NOT_NULL(empty);
    TEST_INT_EQ(0u, SysStringLen(empty));

    TEST_INT_EQ(0, comstl_C_BSTR_compare(empty, empty));
    TEST_INT_EQ(-1, comstl_C_BSTR_compare(NULL, empty));
    TEST_INT_EQ(1, comstl_C_BSTR_compare(empty, NULL));
    TEST_INT_LT(0, comstl_C_BSTR_compare(empty, a));
    TEST_INT_GT(0, comstl_C_BSTR_compare(a, empty));

    comstl_C_BSTR_destroy(empty);
    comstl_C_BSTR_destroy(a);
}

static void TEST_comstl_C_BSTR_compare_EMBEDDED_NUL(void)
{
    wchar_t const ax[] = { L'a', L'\0', L'x' };
    wchar_t const ay[] = { L'a', L'\0', L'y' };
    wchar_t const bx[] = { L'b', L'\0', L'x' };
    BSTR const s_ax = comstl_C_BSTR_create_len_w(ax, 3);
    BSTR const s_ay = comstl_C_BSTR_create_len_w(ay, 3);
    BSTR const s_bx = comstl_C_BSTR_create_len_w(bx, 3);

    TEST_INT_EQ(3u, SysStringLen(s_ax));
    TEST_INT_EQ(0, comstl_C_BSTR_compare(s_ax, s_ay));
    TEST_INT_GT(0, comstl_C_BSTR_compare(s_bx, s_ax));

    comstl_C_BSTR_destroy(s_ax);
    comstl_C_BSTR_destroy(s_ay);
    comstl_C_BSTR_destroy(s_bx);
}

static void TEST_comstl_C_BSTR_compare_PREFIX_LENGTH(void)
{
    wchar_t const abc[] = L"abc";
    BSTR const ab = comstl_C_BSTR_create_len_w(abc, 2);
    BSTR const ab_full = comstl_C_BSTR_create_w(L"ab");
    BSTR const abc_full = comstl_C_BSTR_create_w(L"abc");

    TEST_INT_EQ(2u, SysStringLen(ab));
    TEST_INT_EQ(0, comstl_C_BSTR_compare(ab, ab_full));
    TEST_INT_LT(0, comstl_C_BSTR_compare(ab, abc_full));
    TEST_INT_GT(0, comstl_C_BSTR_compare(abc_full, ab));

    comstl_C_BSTR_destroy(ab);
    comstl_C_BSTR_destroy(ab_full);
    comstl_C_BSTR_destroy(abc_full);
}

/* ///////////////////////////// end of file //////////////////////////// */

