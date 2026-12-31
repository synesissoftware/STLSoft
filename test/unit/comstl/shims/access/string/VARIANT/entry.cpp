/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/shims/access/string/VARIANT/entry.cpp
 *
 * Purpose: Unit tests for VARIANT string access shims.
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

#include <comstl/shims/access/string/VARIANT.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <comstl/string/BSTR_functions.h>
#include <comstl/util/variant.hpp>
#include <stlsoft/conversion/integer_to_string/integer_to_decimal_string.hpp>
#include <stlsoft/stlsoft.h>
#include <winstl/error/error_desc.hpp>
#include <winstl/shims/access/string/time.hpp>

/* Standard C++ header files */
#include <sstream>
#include <string>

/* Standard C header files */
#include <float.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CALLS_POSSIBLE();
    static void TEST_STREAM_INSERTION();
    static void TEST_VT_BOOL();
    static void TEST_VT_BSTR();
    static void TEST_VT_CY();
    static void TEST_VT_DATE();
    static void TEST_VT_DECIMAL();
    static void TEST_VT_EMPTY();
    static void TEST_VT_ERROR();
    static void TEST_VT_I1();
    static void TEST_VT_I2();
    static void TEST_VT_I4();
    static void TEST_VT_NULL();
    static void TEST_VT_R4();
    static void TEST_VT_R8();
    static void TEST_VT_UI1();
    static void TEST_VT_UI2();
    static void TEST_VT_UI4();
    static void TEST_VT_VARIANT();
} // anonymous namespace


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
        XTESTS_RUN_CASE(TEST_CALLS_POSSIBLE);
        XTESTS_RUN_CASE(TEST_STREAM_INSERTION);
        XTESTS_RUN_CASE(TEST_VT_BOOL);
        XTESTS_RUN_CASE(TEST_VT_BSTR);
        XTESTS_RUN_CASE(TEST_VT_CY);
        XTESTS_RUN_CASE(TEST_VT_DATE);
        XTESTS_RUN_CASE(TEST_VT_DECIMAL);
        XTESTS_RUN_CASE(TEST_VT_EMPTY);
        XTESTS_RUN_CASE(TEST_VT_ERROR);
        XTESTS_RUN_CASE(TEST_VT_I1);
        XTESTS_RUN_CASE(TEST_VT_I2);
        XTESTS_RUN_CASE(TEST_VT_I4);
        XTESTS_RUN_CASE(TEST_VT_NULL);
        XTESTS_RUN_CASE(TEST_VT_R4);
        XTESTS_RUN_CASE(TEST_VT_R8);
        XTESTS_RUN_CASE(TEST_VT_UI1);
        XTESTS_RUN_CASE(TEST_VT_UI2);
        XTESTS_RUN_CASE(TEST_VT_UI4);
        XTESTS_RUN_CASE(TEST_VT_VARIANT);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

#define TEST_VARIANT_EMPTY_SHIMS_(var) \
    \
    do \
    { \
        TEST_INT_EQ(0u, stlsoft::c_str_len_a(var)); \
        TEST_INT_EQ(0u, stlsoft::c_str_len_w(var)); \
        TEST_INT_EQ(0u, stlsoft::c_str_len(var)); \
        TEST_MS_EQ("", static_cast<char const*>(stlsoft::c_str_data_a(var))); \
        TEST_WS_EQ(L"", static_cast<wchar_t const*>(stlsoft::c_str_data_w(var))); \
        TEST_MS_EQ("", static_cast<char const*>(stlsoft::c_str_ptr_a(var))); \
        TEST_WS_EQ(L"", static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var))); \
        TEST_PTR_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var))); \
        TEST_PTR_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var))); \
    } while (0)

#define TEST_VARIANT_TEXT_SHIMS_(var, expected_a, expected_w) \
    \
    do \
    { \
        TEST_INT_EQ(strlen(expected_a), stlsoft::c_str_len_a(var)); \
        TEST_INT_EQ(wcslen(expected_w), stlsoft::c_str_len_w(var)); \
        TEST_MS_EQ((expected_a), static_cast<char const*>(stlsoft::c_str_data_a(var))); \
        TEST_WS_EQ((expected_w), static_cast<wchar_t const*>(stlsoft::c_str_data_w(var))); \
        TEST_MS_EQ((expected_a), static_cast<char const*>(stlsoft::c_str_ptr_a(var))); \
        TEST_WS_EQ((expected_w), static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var))); \
        TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var))); \
        TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var))); \
        TEST_MS_EQ((expected_a), static_cast<char const*>(stlsoft::c_str_ptr_null_a(var))); \
        TEST_WS_EQ((expected_w), static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var))); \
    } while (0)

static void TEST_CALLS_POSSIBLE()
{
    VARIANT var;

    ::VariantInit(&var);

    (void)stlsoft::c_str_data_a(var);
    (void)stlsoft::c_str_data_w(var);
    (void)stlsoft::c_str_data(var);
    (void)stlsoft::c_str_len_a(var);
    (void)stlsoft::c_str_len_w(var);
    (void)stlsoft::c_str_len(var);
    (void)stlsoft::c_str_ptr_a(var);
    (void)stlsoft::c_str_ptr_w(var);
    (void)stlsoft::c_str_ptr(var);
    (void)stlsoft::c_str_ptr_null_a(var);
    (void)stlsoft::c_str_ptr_null_w(var);
    (void)stlsoft::c_str_ptr_null(var);

    TEST_PASSED();
}

static void TEST_STREAM_INSERTION()
{
    VARIANT v;

    ::VariantInit(&v);
    v.vt = VT_BSTR;
    v.bstrVal = ::SysAllocString(L"abc");

    {
        std::ostringstream nstm;

        nstm << stlsoft::c_str_ptr_a(v);
        nstm << stlsoft::c_str_ptr_null_a(v);

        TEST_MS_EQ("abcabc", nstm.str().c_str());
    }

    {
        std::wostringstream wstm;

        wstm << stlsoft::c_str_ptr_w(v);
        wstm << stlsoft::c_str_ptr_null_w(v);

        TEST_WS_EQ(L"abcabc", wstm.str().c_str());
    }

    ::VariantClear(&v);
}

static void TEST_VT_BOOL()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_BOOL;

    var.boolVal = VARIANT_TRUE;

    TEST_INT_EQ(4u, stlsoft::c_str_len_a(var));
    TEST_INT_EQ(4u, stlsoft::c_str_len_w(var));
    TEST_MS_EQ_APPROX("true", static_cast<char const*>(stlsoft::c_str_data_a(var)));
    TEST_WS_EQ_APPROX(L"true", static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)));
    TEST_MS_EQ_APPROX("true", static_cast<char const*>(stlsoft::c_str_ptr_a(var)));
    TEST_WS_EQ_APPROX(L"true", static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)));
    TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
    TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));

    var.boolVal = VARIANT_FALSE;

    TEST_INT_EQ(5u, stlsoft::c_str_len_a(var));
    TEST_INT_EQ(5u, stlsoft::c_str_len_w(var));
    TEST_MS_EQ_APPROX("false", static_cast<char const*>(stlsoft::c_str_data_a(var)));
    TEST_WS_EQ_APPROX(L"false", static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)));
    TEST_MS_EQ_APPROX("false", static_cast<char const*>(stlsoft::c_str_ptr_a(var)));
    TEST_WS_EQ_APPROX(L"false", static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)));
    TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
    TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
}

static void TEST_VT_BSTR()
{
    static char const* const strings[] =
    {
        "",
        "a",
        "ab",
        "abc",
        "abcdefghijklmnopqrstuvwxyz",
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789",
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(strings); ++i)
    {
        VARIANT     var;
        wchar_t     wide[256];
        size_t      n = strlen(strings[i]);

        TEST_BOOLEAN_TRUE(n < STLSOFT_NUM_ELEMENTS(wide));

        for (size_t j = 0; j != n; ++j)
        {
            wide[j] = static_cast<wchar_t>(strings[i][j]);
        }
        wide[n] = L'\0';

        ::VariantInit(&var);
        var.vt = VT_BSTR;
        var.bstrVal = comstl::bstr_create_a(strings[i]);

        TEST_PTR_NOT_NULL(var.bstrVal);
        TEST_INT_EQ(n, stlsoft::c_str_len_a(var));
        TEST_INT_EQ(n, stlsoft::c_str_len_w(var));
        TEST_MS_EQ(strings[i], static_cast<char const*>(stlsoft::c_str_data_a(var)));
        TEST_WS_EQ(wide, static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)));
        TEST_MS_EQ(strings[i], static_cast<char const*>(stlsoft::c_str_ptr_a(var)));
        TEST_WS_EQ(wide, static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)));

        if (0u == n)
        {
            TEST_PTR_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
            TEST_PTR_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
        }
        else
        {
            TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
            TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
            TEST_MS_EQ(strings[i], static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
            TEST_WS_EQ(wide, static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
        }

        ::VariantClear(&var);
    }
}

static void TEST_VT_CY()
{
    VARIANT src;
    VARIANT var;

    ::VariantInit(&src);
    ::VariantInit(&var);
    src.vt = VT_R8;
    src.dblVal = -123.99;

    HRESULT const hr = ::VariantChangeTypeEx(&var, &src, LOCALE_USER_DEFAULT, 0, VT_CY);

    if (SUCCEEDED(hr))
    {
        TEST_INT_EQ(static_cast<int>(VT_CY), static_cast<int>(var.vt));
        TEST_VARIANT_TEXT_SHIMS_(var, "-123.99", L"-123.99");
    }

    ::VariantClear(&var);
}

static void TEST_VT_DATE()
{
    SYSTEMTIME  now;
    DATE        varTime;

    ::GetLocalTime(&now);

    if (0 == ::SystemTimeToVariantTime(&now, &varTime))
    {
        TEST_FAIL("failed to convert current time to variant time");
    }
    else
    {
        VARIANT var;

        ::VariantInit(&var);
        var.vt = VT_DATE;
        var.date = varTime;

        TEST_INT_EQ(winstl::c_str_len_a(now), stlsoft::c_str_len_a(var));
        TEST_INT_EQ(winstl::c_str_len_w(now), stlsoft::c_str_len_w(var));
        TEST_MS_EQ(
            static_cast<char const*>(winstl::c_str_data_a(now))
        ,   static_cast<char const*>(stlsoft::c_str_data_a(var))
        );
        TEST_WS_EQ(
            static_cast<wchar_t const*>(winstl::c_str_data_w(now))
        ,   static_cast<wchar_t const*>(stlsoft::c_str_data_w(var))
        );
        TEST_MS_EQ(
            static_cast<char const*>(winstl::c_str_ptr_a(now))
        ,   static_cast<char const*>(stlsoft::c_str_ptr_a(var))
        );
        TEST_WS_EQ(
            static_cast<wchar_t const*>(winstl::c_str_ptr_w(now))
        ,   static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var))
        );
        TEST_MS_EQ(
            static_cast<char const*>(winstl::c_str_ptr_null_a(now))
        ,   static_cast<char const*>(stlsoft::c_str_ptr_null_a(var))
        );
        TEST_WS_EQ(
            static_cast<wchar_t const*>(winstl::c_str_ptr_null_w(now))
        ,   static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var))
        );
    }
}

static void TEST_VT_DECIMAL()
{
    {
        comstl::variant value;

        value.convert(VT_DECIMAL);
        value.decVal.Lo32 = 12345;
        value.decVal.sign = DECIMAL_NEG;
        value.decVal.scale = 3;

        TEST_VARIANT_TEXT_SHIMS_(value, "-12.345", L"-12.345");
    }

    {
        VARIANT src;

        ::VariantInit(&src);
        src.vt = VT_I4;

        int const values[] =
        {
            INT_MIN,
            -1020304050,
            -65536,
            -65535,
            -201,
            -1,
            0,
            3,
            10,
            99,
            271,
            7871,
            20000,
            1020304050,
            INT_MAX,
        };

        for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
        {
            VARIANT var;
            char    num_a[21];
            wchar_t num_w[21];
            size_t  cch_a;
            size_t  cch_w;

            src.lVal = values[i];
            ::VariantInit(&var);

            if (SUCCEEDED(::VariantChangeTypeEx(&var, &src, LOCALE_USER_DEFAULT, 0, VT_DECIMAL)))
            {
                char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
                wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

                TEST_INT_EQ(static_cast<int>(VT_DECIMAL), static_cast<int>(var.vt));
                TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
            }

            ::VariantClear(&var);
        }
    }
}

static void TEST_VT_EMPTY()
{
    VARIANT var;

    ::VariantInit(&var);

    TEST_INT_EQ(static_cast<int>(VT_EMPTY), static_cast<int>(var.vt));
    TEST_VARIANT_EMPTY_SHIMS_(var);
}

static void TEST_VT_ERROR()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_ERROR;

    LONG const errors[] =
    {
        ERROR_SUCCESS,
        ERROR_OUTOFMEMORY,
        E_FAIL,
        E_UNEXPECTED,
        E_OUTOFMEMORY,
        DISP_E_BADINDEX,
        static_cast<LONG>(0x80092001L),
        static_cast<LONG>(0x800B010AL),
        static_cast<LONG>(0x800B010BL),
        static_cast<LONG>(0x800B010CL),
        static_cast<LONG>(0x800B010DL),
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(errors); ++i)
    {
        winstl::error_desc_a desc_a(errors[i]);
        winstl::error_desc_w desc_w(errors[i]);

        var.scode = errors[i];

        TEST_INT_EQ(strlen(static_cast<char const*>(stlsoft::c_str_ptr_a(var))), stlsoft::c_str_len_a(var));
        TEST_INT_EQ(wcslen(static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var))), stlsoft::c_str_len_w(var));
        TEST_MS_CONTAIN(desc_a.c_str(), static_cast<char const*>(stlsoft::c_str_data_a(var)));
        TEST_WS_CONTAIN(desc_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)));
        TEST_MS_CONTAIN(desc_a.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_a(var)));
        TEST_WS_CONTAIN(desc_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)));
        TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
        TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
        TEST_MS_CONTAIN(desc_a.c_str(), static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
        TEST_WS_CONTAIN(desc_w.c_str(), static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
    }
}

static void TEST_VT_I1()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_I1;

    signed char const values[] =
    {
        SCHAR_MIN,
        -100,
        -50,
        -6,
        -1,
        0,
        3,
        10,
        99,
        101,
        SCHAR_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.cVal = static_cast<CHAR>(values[i]);

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_I2()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_I2;

    short const values[] =
    {
        SHRT_MIN,
        -20000,
        -3000,
        -400,
        -50,
        -6,
        -1,
        0,
        3,
        10,
        99,
        271,
        7871,
        SHRT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.iVal = values[i];

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_I4()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_I4;

    int const values[] =
    {
        INT_MIN,
        -43434534,
        -20000,
        -3000,
        -400,
        -50,
        -6,
        -1,
        0,
        3,
        10,
        99,
        1234,
        271,
        7871,
        3434534,
        INT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.lVal = values[i];

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_NULL()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_NULL;

    TEST_INT_EQ(static_cast<int>(VT_NULL), static_cast<int>(var.vt));
    TEST_VARIANT_EMPTY_SHIMS_(var);
}

static void TEST_VT_R4()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_R4;

    float const values[] =
    {
        -1.2345E-20f,
        -434345.34f,
        -2000.0f,
        -300.0f,
        -40.04f,
        -5.05f,
        -2.0f,
        -1.11f,
        0.0f,
        3.3f,
        10.0f,
        99.99f,
        271.271f,
        7871.7871f,
        34345.34f,
        1.2345E+20f,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        var.fltVal = values[i];

        TEST_INT_EQ(
            strlen(static_cast<char const*>(stlsoft::c_str_ptr_a(var)))
        ,   stlsoft::c_str_len_a(var)
        );
        TEST_FP_EQ(values[i], ::strtod(static_cast<char const*>(stlsoft::c_str_data_a(var)), NULL));
        TEST_FP_EQ(values[i], ::wcstod(static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)), NULL));
        TEST_FP_EQ(values[i], ::strtod(static_cast<char const*>(stlsoft::c_str_ptr_a(var)), NULL));
        TEST_FP_EQ(values[i], ::wcstod(static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)), NULL));
        TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
        TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
    }
}

static void TEST_VT_R8()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_R8;

    double const values[] =
    {
        FLT_MIN,
        -434345.34,
        -2000.0,
        -300.0,
        -40.04,
        -5.05,
        -2.0,
        -1.11,
        0.0,
        1.23,
        3.3,
        10.0,
        99.99,
        271.271,
        7871.7871,
        34345.34,
        FLT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        var.dblVal = values[i];

        TEST_INT_EQ(
            strlen(static_cast<char const*>(stlsoft::c_str_ptr_a(var)))
        ,   stlsoft::c_str_len_a(var)
        );
        TEST_FP_EQ(values[i], ::strtod(static_cast<char const*>(stlsoft::c_str_data_a(var)), NULL));
        TEST_FP_EQ(values[i], ::wcstod(static_cast<wchar_t const*>(stlsoft::c_str_data_w(var)), NULL));
        TEST_FP_EQ(values[i], ::strtod(static_cast<char const*>(stlsoft::c_str_ptr_a(var)), NULL));
        TEST_FP_EQ(values[i], ::wcstod(static_cast<wchar_t const*>(stlsoft::c_str_ptr_w(var)), NULL));
        TEST_PTR_NOT_NULL(static_cast<char const*>(stlsoft::c_str_ptr_null_a(var)));
        TEST_PTR_NOT_NULL(static_cast<wchar_t const*>(stlsoft::c_str_ptr_null_w(var)));
    }
}

static void TEST_VT_UI1()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_UI1;

    unsigned char const values[] =
    {
        0,
        3,
        10,
        99,
        101,
        UCHAR_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.bVal = values[i];

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_UI2()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_UI2;

    unsigned short const values[] =
    {
        0,
        3,
        10,
        99,
        271,
        7871,
        20000,
        USHRT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.uiVal = values[i];

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_UI4()
{
    VARIANT var;

    ::VariantInit(&var);
    var.vt = VT_UI4;

    unsigned int const values[] =
    {
        0,
        1,
        3,
        6,
        10,
        50,
        99,
        271,
        400,
        7871,
        3000,
        20000,
        3434534,
        43434534,
        UINT_MAX,
    };

    for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(values); ++i)
    {
        char    num_a[21];
        wchar_t num_w[21];
        size_t  cch_a;
        size_t  cch_w;

        var.ulVal = values[i];

        char const* const    s_a = stlsoft::integer_to_decimal_string(&num_a[0], STLSOFT_NUM_ELEMENTS(num_a), values[i], &cch_a);
        wchar_t const* const s_w = stlsoft::integer_to_decimal_string(&num_w[0], STLSOFT_NUM_ELEMENTS(num_w), values[i], &cch_w);

        TEST_VARIANT_TEXT_SHIMS_(var, s_a, s_w);
    }
}

static void TEST_VT_VARIANT()
{
    VARIANT inner;
    VARIANT var;

    ::VariantInit(&inner);
    inner.vt = VT_I4;
    inner.lVal = 1234;

    ::VariantInit(&var);
    var.vt = VT_VARIANT | VT_BYREF;
    var.pvarVal = &inner;

    /* VariantChangeTypeEx() dereferences, yielding the text of `inner`. */
    TEST_VARIANT_TEXT_SHIMS_(var, "1234", L"1234");
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

