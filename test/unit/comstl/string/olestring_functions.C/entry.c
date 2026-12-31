/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/string/olestring_functions.C/entry.c
 *
 * Purpose: Unit-tests for `comstl_C_olestring_*` (ANSI / wide create,
 *          destroy, dup) — allocation size parity, content, NULL destroy.
 *
 * Created: 9th August 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/string/olestring_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>
#include <stlsoft/util/dimensionof.h>

#include <stdlib.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_comstl_C_olestring_create_a_NULL(void);
static void TEST_comstl_C_olestring_create_w_NULL(void);
static void TEST_comstl_C_olestring_create_a_CONTENT(void);
static void TEST_comstl_C_olestring_create_w_CONTENT(void);
static void TEST_comstl_C_olestring_create_a_ALLOC_SIZE_MATCHES_comstl_C_olestring_create_w(void);
static void TEST_comstl_C_olestring_dup_MATCHES_comstl_C_olestring_create_w(void);
static void TEST_comstl_C_olestring_destroy_NULL(void);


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
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_create_a_NULL);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_create_w_NULL);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_create_a_CONTENT);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_create_w_CONTENT);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_create_a_ALLOC_SIZE_MATCHES_comstl_C_olestring_create_w);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_dup_MATCHES_comstl_C_olestring_create_w);
        XTESTS_RUN_CASE(TEST_comstl_C_olestring_destroy_NULL);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_comstl_C_olestring_create_a_NULL(void)
{
    TEST_PTR_NULL(comstl_C_olestring_create_a(NULL));
}

static void TEST_comstl_C_olestring_create_w_NULL(void)
{
    TEST_PTR_NULL(comstl_C_olestring_create_w(NULL));
}

static void TEST_comstl_C_olestring_create_a_CONTENT(void)
{
    struct
    {
        char const*    a;
        wchar_t const* w;
    } const cases[] =
    {
        { "",    L""    },
        { "a",   L"a"   },
        { "abc", L"abc" },
        { "abcdefghijklmnopqrstuvwxyz", L"abcdefghijklmnopqrstuvwxyz" },
    };
    size_t i;

    for (i = 0; i != dimensionof(cases); ++i)
    {
        LPOLESTR const posz = comstl_C_olestring_create_a(cases[i].a);

        TEST_PTR_NOT_NULL(posz);
        TEST_WS_EQ(cases[i].w, posz);
        TEST_INT_EQ(wcslen(cases[i].w), wcslen(posz));

        comstl_C_olestring_destroy(posz);
    }
}

static void TEST_comstl_C_olestring_create_w_CONTENT(void)
{
    wchar_t const* const strings[] =
    {
        L"",
        L"a",
        L"abc",
        L"abcdefghijklmnopqrstuvwxyz",
    };
    size_t i;

    for (i = 0; i != dimensionof(strings); ++i)
    {
        LPOLESTR const posz = comstl_C_olestring_create_w(strings[i]);

        TEST_PTR_NOT_NULL(posz);
        TEST_WS_EQ(strings[i], posz);
        TEST_INT_EQ(wcslen(strings[i]), wcslen(posz));

        comstl_C_olestring_destroy(posz);
    }
}

static void TEST_comstl_C_olestring_create_a_ALLOC_SIZE_MATCHES_comstl_C_olestring_create_w(void)
{
    /* create_a must allocate the same CoTaskMem size as create_w for the
     * same character content. MultiByteToWideChar(-1) already counts the
     * NUL; allocating (cch + 1) after that is one OLECHAR too many.
     */
    struct
    {
        char const*    a;
        wchar_t const* w;
    } const cases[] =
    {
        { "",    L""    },
        { "a",   L"a"   },
        { "abc", L"abc" },
        { "abcdefghijklmnopqrstuvwxyz", L"abcdefghijklmnopqrstuvwxyz" },
    };
    size_t i;

    for (i = 0; i != dimensionof(cases); ++i)
    {
        LPOLESTR const posz_a = comstl_C_olestring_create_a(cases[i].a);
        LPOLESTR const posz_w = comstl_C_olestring_create_w(cases[i].w);
        cs_size_t const size_a = comstl_C_CoTaskMemGetSize(posz_a);
        cs_size_t const size_w = comstl_C_CoTaskMemGetSize(posz_w);
        cs_size_t const expect = sizeof(OLECHAR) * (wcslen(cases[i].w) + 1);

        TEST_PTR_NOT_NULL(posz_a);
        TEST_PTR_NOT_NULL(posz_w);
        TEST_INT_EQ(expect, size_w);
        TEST_INT_EQ(size_w, size_a);
        TEST_WS_EQ(posz_w, posz_a);

        comstl_C_olestring_destroy(posz_a);
        comstl_C_olestring_destroy(posz_w);
    }
}

static void TEST_comstl_C_olestring_dup_MATCHES_comstl_C_olestring_create_w(void)
{
    wchar_t const* const s = L"dup-me";
    LPOLESTR const       created = comstl_C_olestring_create_w(s);
    LPOLESTR const       duped   = comstl_C_olestring_dup(s);

    TEST_PTR_NOT_NULL(created);
    TEST_PTR_NOT_NULL(duped);
    TEST_WS_EQ(created, duped);
    TEST_INT_EQ(
        comstl_C_CoTaskMemGetSize(created)
    ,   comstl_C_CoTaskMemGetSize(duped)
    );

    comstl_C_olestring_destroy(created);
    comstl_C_olestring_destroy(duped);
}

static void TEST_comstl_C_olestring_destroy_NULL(void)
{
    /* CoTaskMemFree(NULL) is a no-op; destroy must accept NULL the same way
     * (no assert, no crash).
     */
    comstl_C_olestring_destroy(NULL);
}

/* ///////////////////////////// end of file //////////////////////////// */

