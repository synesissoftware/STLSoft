/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/error/errorinfo_functions/entry.cpp
 *
 * Purpose: Unit-tests for error-info helper functions (C++ overloads and
 *          description / source / GUID paths).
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

namespace {

    static void TEST_set_error_info_DESCRIPTION();
    static void TEST_set_error_info_DESCRIPTION_AND_SOURCE();
    static void TEST_set_error_info_DESCRIPTION_SOURCE_GUID();
    static void TEST_set_error_info_a_helper_NULL_INPUT();
} // anonymous namespace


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
        XTESTS_RUN_CASE(TEST_set_error_info_DESCRIPTION);
        XTESTS_RUN_CASE(TEST_set_error_info_DESCRIPTION_AND_SOURCE);
        XTESTS_RUN_CASE(TEST_set_error_info_DESCRIPTION_SOURCE_GUID);
        XTESTS_RUN_CASE(TEST_set_error_info_a_helper_NULL_INPUT);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    OleUninitialize();

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * helpers
 */

namespace {

static void clear_error_info_()
{
    ::SetErrorInfo(0, NULL);
}

static IErrorInfo* get_error_info_()
{
    IErrorInfo* pei = NULL;
    HRESULT const hr = ::GetErrorInfo(0, &pei);

    TEST_INT_EQ((int)S_OK, (int)hr);
    TEST_PTR_NE(NULL, pei);

    return pei;
}

} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_set_error_info_DESCRIPTION()
{
    clear_error_info_();

    TEST_INT_EQ((int)S_OK, (int)comstl::set_error_info(L"unit-test description"));

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->GetDescription(&description));
        TEST_PTR_NE(NULL, description);
        TEST_WS_EQ(L"unit-test description", description);

        ::SysFreeString(description);
        pei->Release();
    }

    clear_error_info_();
}

static void TEST_set_error_info_DESCRIPTION_AND_SOURCE()
{
    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl::set_error_info(L"desc-w", L"src-w")
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;
        BSTR source = NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->GetDescription(&description));
        TEST_INT_EQ((int)S_OK, (int)pei->GetSource(&source));
        TEST_WS_EQ(L"desc-w", description);
        TEST_WS_EQ(L"src-w", source);

        ::SysFreeString(description);
        ::SysFreeString(source);
        pei->Release();
    }

    clear_error_info_();
}

static void TEST_set_error_info_DESCRIPTION_SOURCE_GUID()
{
    /* C++ three-arg overload calls comstl_C_set_error_info_w_ / _a_ with a
     * NULL help file. There is no matching public C five-arg-free API yet
     * (step 23). Also locks that SetErrorInfo publishes only after the
     * setters; step 23 must preserve the first failing setter HRESULT rather
     * than letting a later success hide it.
     */
    GUID const guid = IID_IErrorInfo;

    clear_error_info_();

    TEST_INT_EQ(
        (int)S_OK
    ,   (int)comstl::set_error_info(L"guid-desc", L"guid-src", guid)
    );

    {
        IErrorInfo* const pei = get_error_info_();
        BSTR description = NULL;
        BSTR source = NULL;
        GUID got = GUID_NULL;

        TEST_INT_EQ((int)S_OK, (int)pei->GetDescription(&description));
        TEST_INT_EQ((int)S_OK, (int)pei->GetSource(&source));
        TEST_INT_EQ((int)S_OK, (int)pei->GetGUID(&got));

        TEST_WS_EQ(L"guid-desc", description);
        TEST_WS_EQ(L"guid-src", source);
        TEST_BOOLEAN_TRUE(InlineIsEqualGUID(guid, got));

        ::SysFreeString(description);
        ::SysFreeString(source);
        pei->Release();
    }

    clear_error_info_();
}

static void TEST_set_error_info_a_helper_NULL_INPUT()
{
    /* NULL input is S_FALSE and does not allocate. Convert failure after
     * alloc must free in step 23 (not synthetically forced here while
     * MultiByteToWideChar uses flags 0).
     */
    cs_char_w_t* pw = NULL;

    TEST_INT_EQ(
        (int)S_FALSE
    ,   (int)comstl::comstl_C_set_error_info_a_helper_(NULL, &pw)
    );
    TEST_PTR_EQ(NULL, pw);
}

} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */
