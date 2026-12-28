/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/comstl/conversion/method_cast/entry.cpp
 *
 * Purpose: Unit tests for `comstl::method_cast()`.
 *
 * Created: 28th December 2026
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <comstl/conversion/method_cast.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <comstl/util/variant.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * compatibility
 */

#ifndef COMSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
namespace comstl
{
# else /* ? STLSOFT_NO_NAMESPACE */
namespace stlsoft
{
namespace comstl_project
{
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !COMSTL_NO_NAMESPACE */

inline
variant&
transfer_resource(
    variant&    dest
,   VARIANT&    src
)
{
    dest = src;

    ::VariantClear(&src);

    return dest;
}

#ifndef COMSTL_NO_NAMESPACE
# if defined(STLSOFT_NO_NAMESPACE) || \
     defined(STLSOFT_DOCUMENTATION_SKIP_SECTION)
} /* namespace comstl */
# else /* ? STLSOFT_NO_NAMESPACE */
} /* namespace comstl_project */
} /* namespace stlsoft */
# endif /* STLSOFT_NO_NAMESPACE */
#endif /* !COMSTL_NO_NAMESPACE */


/* /////////////////////////////////////////////////////////////////////////
 * test types
 */

class method_cast_source
{
public:
    HRESULT STDAPICALLTYPE get_short(short* pVal)
    {
        *pVal = 10101;

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_long(long* pVal)
    {
        *pVal = 101010101;

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_float(float* pVal)
    {
        *pVal = 10101.0101f;

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_double(double* pVal)
    {
        *pVal = 10101.0101;

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_BSTR(BSTR* pVal)
    {
        *pVal = ::SysAllocString(L"abc");

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_VARIANT(VARIANT* pVal)
    {
        ::VariantInit(pVal);
        pVal->vt        =   VT_BSTR;
        pVal->bstrVal   =   ::SysAllocString(L"def");

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_VARIANT_BOOL(VARIANT_BOOL* pVal)
    {
        *pVal = VARIANT_TRUE;

        return S_OK;
    }

    HRESULT get_short_ref(short* pVal)
    {
        *pVal = 20202;

        return S_OK;
    }

    HRESULT STDAPICALLTYPE get_short_FAIL(short* pVal)
    {
        *pVal = 1;

        return E_FAIL;
    }
};


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_method_cast_BSTR();
    static void TEST_method_cast_FAILED_HRESULT();
    static void TEST_method_cast_REFERENCE();
    static void TEST_method_cast_VARIANT();
    static void TEST_method_cast_VARIANT_BOOL();
    static void TEST_method_cast_double();
    static void TEST_method_cast_float();
    static void TEST_method_cast_long();
    static void TEST_method_cast_short();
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
        XTESTS_RUN_CASE(TEST_method_cast_BSTR);
        XTESTS_RUN_CASE(TEST_method_cast_FAILED_HRESULT);
        XTESTS_RUN_CASE(TEST_method_cast_REFERENCE);
        XTESTS_RUN_CASE(TEST_method_cast_VARIANT);
        XTESTS_RUN_CASE(TEST_method_cast_VARIANT_BOOL);
        XTESTS_RUN_CASE(TEST_method_cast_double);
        XTESTS_RUN_CASE(TEST_method_cast_float);
        XTESTS_RUN_CASE(TEST_method_cast_long);
        XTESTS_RUN_CASE(TEST_method_cast_short);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_method_cast_BSTR()
{
    method_cast_source  instance;
    BSTR                value = comstl::method_cast<BSTR>(&instance, &method_cast_source::get_BSTR);

    TEST_PTR_NOT_NULL(value);
    TEST_WS_EQ(L"abc", value);

    ::SysFreeString(value);
}

static void TEST_method_cast_FAILED_HRESULT()
{
    method_cast_source  instance;
    short               value = comstl::method_cast<short>(&instance, &method_cast_source::get_short_FAIL);

    TEST_INT_EQ(0, value);
}

static void TEST_method_cast_REFERENCE()
{
    method_cast_source  instance;
    short               value = comstl::method_cast<short>(instance, &method_cast_source::get_short_ref);

    TEST_INT_EQ(20202, value);
}

static void TEST_method_cast_VARIANT()
{
    method_cast_source  instance;
    comstl::variant     value = comstl::method_cast<comstl::variant>(&instance, &method_cast_source::get_VARIANT);

    TEST_INT_EQ(static_cast<int>(VT_BSTR), static_cast<int>(value.vt));
    TEST_PTR_NOT_NULL(value.bstrVal);
    TEST_WS_EQ(L"def", value.bstrVal);
}

static void TEST_method_cast_VARIANT_BOOL()
{
    method_cast_source  instance;
    bool                value = comstl::method_cast<bool>(&instance, &method_cast_source::get_VARIANT_BOOL);

    TEST_BOOLEAN_TRUE(value);
}

static void TEST_method_cast_double()
{
    method_cast_source  instance;
    double              value = comstl::method_cast<double>(&instance, &method_cast_source::get_double);

    TEST_BOOLEAN_TRUE(10101.0101 == value);
}

static void TEST_method_cast_float()
{
    method_cast_source  instance;
    float               value = comstl::method_cast<float>(&instance, &method_cast_source::get_float);

    TEST_BOOLEAN_TRUE(10101.0101f == value);
}

static void TEST_method_cast_long()
{
    method_cast_source  instance;
    long                value = comstl::method_cast<long>(&instance, &method_cast_source::get_long);

    TEST_INT_EQ(101010101, value);
}

static void TEST_method_cast_short()
{
    method_cast_source  instance;
    short               value = comstl::method_cast<short>(&instance, &method_cast_source::get_short);

    TEST_INT_EQ(10101, value);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

