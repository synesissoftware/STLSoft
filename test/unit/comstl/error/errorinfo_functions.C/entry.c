/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/error/errorinfo_functions.C/entry.c
 *
 * Purpose: Unit-tests for `comstl_C_set_error_info_*` (description,
 *          description+source, full help-bearing set).
 *
 * Created: 9th August 2026
 * Updated: 10th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

#include <comstl/error/errorinfo_functions.h>

#include <xtests/xtests.h>
#include <xtests/terse-api.h>

#include <stlsoft/stlsoft.h>

#include <stdlib.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

static void TEST_set_error_info_description_w(void);
static void TEST_set_error_info_description_a(void);
static void TEST_set_error_info_description_and_source_w(void);
static void TEST_set_error_info_description_source_and_guid_w(void);
static void TEST_set_error_info_w_WITH_HELP(void);


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char* argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    ::OleInitialize(NULL);

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER(__FILE__, verbosity))
    {
        XTESTS_RUN_CASE(TEST_set_error_info_description_w);
        XTESTS_RUN_CASE(TEST_set_error_info_description_a);
        XTESTS_RUN_CASE(TEST_set_error_info_description_and_source_w);
        XTESTS_RUN_CASE(TEST_set_error_info_description_source_and_guid_w);
        XTESTS_RUN_CASE(TEST_set_error_info_w_WITH_HELP);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    ::OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

static void clear_error_info_(void)
{
    SetErrorInfo(0, NULL);
}

static IErrorInfo* get_error_info_(void)
{
    IErrorInfo* pei = NULL;
    HRESULT const hr = GetErrorInfo(0, &pei);

    TEST_INT_EQ((int)S_OK, (int)hr);
    TEST_PTR_NOT_NULL(pei);

    return pei;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

static void TEST_set_error_info_description_w(void)
{
    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl_C_set_error_info_description_w(L"c-desc-w")
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetDescription(pei, &description));
        TEST_PTR_NOT_NULL(description);
        TEST_WS_EQ(L"c-desc-w", description);

        SysFreeString(description);
        pei->lpVtbl->Release(pei);
    }

    clear_error_info_();
}

static void TEST_set_error_info_description_a(void)
{
    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl_C_set_error_info_description_a("c-desc-a")
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetDescription(pei, &description));
        TEST_PTR_NOT_NULL(description);
        TEST_WS_EQ(L"c-desc-a", description);

        SysFreeString(description);
        pei->lpVtbl->Release(pei);
    }

    clear_error_info_();
}

static void TEST_set_error_info_description_and_source_w(void)
{
    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl_C_set_error_info_description_and_source_w(L"c-desc", L"c-src")
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;
        BSTR source = NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetDescription(pei, &description));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetSource(pei, &source));
        TEST_WS_EQ(L"c-desc", description);
        TEST_WS_EQ(L"c-src", source);

        SysFreeString(description);
        SysFreeString(source);
        pei->lpVtbl->Release(pei);
    }

    clear_error_info_();
}

static void TEST_set_error_info_description_source_and_guid_w(void)
{
    GUID const guid = IID_IErrorInfo;

    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl_C_set_error_info_description_source_and_guid_w(
            L"c-guid-desc"
        ,   L"c-guid-src"
        ,   guid
        )
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;
        BSTR source = NULL;
        GUID got = GUID_NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetDescription(pei, &description));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetSource(pei, &source));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetGUID(pei, &got));

        TEST_WS_EQ(L"c-guid-desc", description);
        TEST_WS_EQ(L"c-guid-src", source);
        TEST_BOOLEAN_TRUE(InlineIsEqualGUID(&guid, &got));

        SysFreeString(description);
        SysFreeString(source);
        pei->lpVtbl->Release(pei);
    }

    clear_error_info_();
}

static void TEST_set_error_info_w_WITH_HELP(void)
{
    /* Public C five-arg form requires a non-NULL help file. */
    GUID const guid = IID_IUnknown;

    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl_C_set_error_info_w(
            L"full-desc"
        ,   L"full-src"
        ,   guid
        ,   L"help.chm"
        ,   42
        )
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;
        BSTR source = NULL;
        BSTR helpFile = NULL;
        GUID got = GUID_NULL;
        DWORD helpContext = 0;

        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetDescription(pei, &description));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetSource(pei, &source));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetHelpFile(pei, &helpFile));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetGUID(pei, &got));
        TEST_INT_EQ((int)S_OK, (int)pei->lpVtbl->GetHelpContext(pei, &helpContext));

        TEST_WS_EQ(L"full-desc", description);
        TEST_WS_EQ(L"full-src", source);
        TEST_WS_EQ(L"help.chm", helpFile);
        TEST_BOOLEAN_TRUE(InlineIsEqualGUID(&guid, &got));
        TEST_INT_EQ(42u, helpContext);

        SysFreeString(description);
        SysFreeString(source);
        SysFreeString(helpFile);
        pei->lpVtbl->Release(pei);
    }

    clear_error_info_();
}


/* ///////////////////////////// end of file //////////////////////////// */
