/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/meta/is_printf_type/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::is_printf_type`.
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

#include <stlsoft/meta/is_printf_type.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <string>

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_CHARACTER_TYPES();
    static void TEST_FLOATING_TYPES();
    static void TEST_INTEGRAL_TYPES();
    static void TEST_NON_PRINTF_TYPES();
    static void TEST_POINTER_TYPES();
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
        XTESTS_RUN_CASE(TEST_CHARACTER_TYPES);
        XTESTS_RUN_CASE(TEST_FLOATING_TYPES);
        XTESTS_RUN_CASE(TEST_INTEGRAL_TYPES);
        XTESTS_RUN_CASE(TEST_NON_PRINTF_TYPES);
        XTESTS_RUN_CASE(TEST_POINTER_TYPES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    struct not_a_printf_type
    {
        int value;
    };


static void TEST_CHARACTER_TYPES()
{
    TEST_ENUM_NE(0, stlsoft::is_printf_type<char>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<signed char>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<unsigned char>::value);
#ifdef STLSOFT_CF_NATIVE_WCHAR_T_SUPPORT
    TEST_ENUM_NE(0, stlsoft::is_printf_type<wchar_t>::value);
#endif /* STLSOFT_CF_NATIVE_WCHAR_T_SUPPORT */
}

static void TEST_FLOATING_TYPES()
{
    TEST_ENUM_NE(0, stlsoft::is_printf_type<float>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<double>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<long double>::value);
}

static void TEST_INTEGRAL_TYPES()
{
    TEST_ENUM_NE(0, stlsoft::is_printf_type<short>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<unsigned short>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<int>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<unsigned int>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<long>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<unsigned long>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<bool>::value);
#ifdef STLSOFT_CF_64BIT_INT_SUPPORT
    TEST_ENUM_NE(0, stlsoft::is_printf_type<stlsoft::sint64_t>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<stlsoft::uint64_t>::value);
#endif /* STLSOFT_CF_64BIT_INT_SUPPORT */
}

static void TEST_NON_PRINTF_TYPES()
{
    TEST_ENUM_EQ(0, stlsoft::is_printf_type<std::string>::value);
    TEST_ENUM_EQ(0, stlsoft::is_printf_type<not_a_printf_type>::value);
}

static void TEST_POINTER_TYPES()
{
    TEST_ENUM_NE(0, stlsoft::is_printf_type<char*>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<char const*>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<void*>::value);
    TEST_ENUM_NE(0, stlsoft::is_printf_type<int*>::value);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

