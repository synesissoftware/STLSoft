/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/string_to_integer_range/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::string_to_integer_range()` and
 *  `stlsoft::try_parse_range_of()`.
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

#define STLSOFT_MINIMUM_SAS_INCLUDES
#include <stlsoft/conversion/string_to_integer_range.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/limits/integral_limits.hpp>
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <utility>

/* Standard C header files */
#include <stddef.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_BAD_PLUS_DASH();
    static void TEST_EMPTY_AND_SPACE();
    static void TEST_ENDPTR_ZERO();
    static void TEST_EXPLICIT_SIGNS();
    static void TEST_IMPLICIT_SIGNS();
    static void TEST_LEADING_PLUS_ZERO();
    static void TEST_SPECIALISATIONS();
    static void TEST_ZERO_RANGE();
    static void TEST_try_parse_int_RANGE();
    static void TEST_try_parse_int_TRAILING();
    static void TEST_try_parse_sint64_BAD();
    static void TEST_try_parse_sint64_BARE();
    static void TEST_try_parse_sint64_NEGATIVE_OPEN();
    static void TEST_try_parse_sint64_NEGATIVE_RANGE();
    static void TEST_try_parse_sint64_OPEN_TO_MAX();
    static void TEST_try_parse_sint64_SIGNED_RANGE();
    static void TEST_try_parse_uint64_BARE();
    static void TEST_try_parse_uint64_NEGATIVE_OPEN();
    static void TEST_try_parse_uint64_OPEN_TO_MAX();
    static void TEST_wchar_t();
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
        XTESTS_RUN_CASE(TEST_BAD_PLUS_DASH);
        XTESTS_RUN_CASE(TEST_EMPTY_AND_SPACE);
        XTESTS_RUN_CASE(TEST_ENDPTR_ZERO);
        XTESTS_RUN_CASE(TEST_EXPLICIT_SIGNS);
        XTESTS_RUN_CASE(TEST_IMPLICIT_SIGNS);
        XTESTS_RUN_CASE(TEST_LEADING_PLUS_ZERO);
        XTESTS_RUN_CASE(TEST_SPECIALISATIONS);
        XTESTS_RUN_CASE(TEST_ZERO_RANGE);
        XTESTS_RUN_CASE(TEST_try_parse_int_RANGE);
        XTESTS_RUN_CASE(TEST_try_parse_int_TRAILING);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_BAD);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_BARE);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_NEGATIVE_OPEN);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_NEGATIVE_RANGE);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_OPEN_TO_MAX);
        XTESTS_RUN_CASE(TEST_try_parse_sint64_SIGNED_RANGE);
        XTESTS_RUN_CASE(TEST_try_parse_uint64_BARE);
        XTESTS_RUN_CASE(TEST_try_parse_uint64_NEGATIVE_OPEN);
        XTESTS_RUN_CASE(TEST_try_parse_uint64_OPEN_TO_MAX);
        XTESTS_RUN_CASE(TEST_wchar_t);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

using stlsoft::sint64_t;
using stlsoft::uint64_t;


static void TEST_BAD_PLUS_DASH()
{
    char const* endptr = NULL;
    std::pair<int, int> const r =
        stlsoft::string_to_integer_range("+-+19", &endptr);

    TEST_INT_EQ(stlsoft::integral_limits<int>::maximum(), r.first);
    TEST_INT_EQ(stlsoft::integral_limits<int>::minimum(), r.second);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_CHAR_EQ('+', *endptr);
    TEST_MS_EQ("+-+19", endptr);
}

static void TEST_EMPTY_AND_SPACE()
{
    int from;
    int to;
    char const* endptr = NULL;

    from = -1111;
    to = +2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<int>("", &from, &to, &endptr)
    ));
    TEST_INT_EQ(-1111, from);
    TEST_INT_EQ(+2222, to);
    REQUIRE(TEST_PTR_NULL(endptr));

    from = -1111;
    to = +2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<int>(" ", &from, &to, &endptr)
    ));
    TEST_INT_EQ(-1111, from);
    TEST_INT_EQ(+2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_CHAR_EQ('\0', endptr[0]);
}

static void TEST_ENDPTR_ZERO()
{
    {
        char const* endptr;

        stlsoft::string_to_integer_range("0", &endptr);
        REQUIRE(TEST_PTR_NOT_NULL(endptr));
        TEST_MS_EQ("0", endptr - 1);
    }

    {
        wchar_t const* endptr;

        stlsoft::string_to_integer_range(L"0", &endptr);
        REQUIRE(TEST_PTR_NOT_NULL(endptr));
        TEST_WS_EQ(L"0", endptr - 1);
    }

    {
        char const* endptr;

        stlsoft::string_to_integer_range("0", 1u, &endptr);
        REQUIRE(TEST_PTR_NOT_NULL(endptr));
        TEST_MS_EQ("0", endptr - 1);
    }

    {
        wchar_t const* endptr;

        stlsoft::string_to_integer_range(L"0", 1u, &endptr);
        REQUIRE(TEST_PTR_NOT_NULL(endptr));
        TEST_WS_EQ(L"0", endptr - 1);
    }

    {
        char const* endptr;

        stlsoft::string_to_integer_range("0", 0, &endptr);
        REQUIRE(TEST_PTR_NULL(endptr));
    }

    {
        wchar_t const* endptr;

        stlsoft::string_to_integer_range(L"0", 0, &endptr);
        REQUIRE(TEST_PTR_NULL(endptr));
    }
}

static void TEST_EXPLICIT_SIGNS()
{
    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                "+10-+19"
            ,   static_cast<char const**>(0)
            );

        TEST_INT_EQ(+10, r.first);
        TEST_INT_EQ(+19, r.second);
    }

    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                L"-3-+4"
            ,   static_cast<wchar_t const**>(0)
            );

        TEST_INT_EQ(-3, r.first);
        TEST_INT_EQ(+4, r.second);
    }
}

static void TEST_IMPLICIT_SIGNS()
{
    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                "-10--9"
            ,   static_cast<char const**>(0)
            );

        TEST_INT_EQ(-10, r.first);
        TEST_INT_EQ(-9, r.second);
    }

    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                L"-3-4"
            ,   static_cast<wchar_t const**>(0)
            );

        TEST_INT_EQ(-3, r.first);
        TEST_INT_EQ(+4, r.second);
    }
}

static void TEST_LEADING_PLUS_ZERO()
{
    int from;
    int to;
    char const* endptr = NULL;

    from = -1111;
    to = +2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<int>("+0-+0", &from, &to, &endptr)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(0, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_CHAR_EQ('\0', endptr[0]);
}

static void TEST_SPECIALISATIONS()
{
    stlsoft::string_to_integer_range("0", static_cast<char const**>(0));
    stlsoft::string_to_integer_range(L"0", static_cast<wchar_t const**>(0));
    stlsoft::string_to_integer_range("0", NULL);
    stlsoft::string_to_integer_range(L"0", NULL);

    TEST_PASSED();
}

static void TEST_ZERO_RANGE()
{
    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                "0-0"
            ,   static_cast<char const**>(0)
            );

        TEST_INT_EQ(0, r.first);
        TEST_INT_EQ(0, r.second);
    }

    {
        std::pair<int, int> const r =
            stlsoft::string_to_integer_range(
                L"0-0"
            ,   static_cast<wchar_t const**>(0)
            );

        TEST_INT_EQ(0, r.first);
        TEST_INT_EQ(0, r.second);
    }
}

static void TEST_try_parse_int_RANGE()
{
    int from;
    int to;

    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<int>("2-3", &from, &to)
    ));
    TEST_INT_EQ(2, from);
    TEST_INT_EQ(3, to);

    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<int>("2-3", 3, &from, &to)
    ));
    TEST_INT_EQ(2, from);
    TEST_INT_EQ(3, to);
}

static void TEST_try_parse_int_TRAILING()
{
    int from;
    int to;

    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<int>("2-3a", &from, &to)
    ));
    TEST_INT_EQ(2, from);
    TEST_INT_EQ(3, to);

    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<int>("2-3a", 4, &from, &to)
    ));
    TEST_INT_EQ(2, from);
    TEST_INT_EQ(3, to);
}

static void TEST_try_parse_sint64_BAD()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("+-+19", &from, &to)
    ));
    TEST_INT_EQ(1111, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("+-+19", &from, &to, &endptr)
    ));
    TEST_INT_EQ(1111, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("+-+19", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("+-+19", 5, &from, &to)
    ));
    TEST_INT_EQ(1111, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>(
            "+-+19"
        ,   5
        ,   &from
        ,   &to
        ,   &endptr
        )
    ));
    TEST_INT_EQ(1111, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("+-+19", endptr);
}

static void TEST_try_parse_sint64_BARE()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10", &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10", 2, &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10", 2, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10a", &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10a", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("a", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10a", 2, &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10a", 3, &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<sint64_t>("10a", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(2222, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("a", endptr);
}

static void TEST_try_parse_sint64_NEGATIVE_OPEN()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;
    sint64_t const min_ = stlsoft::integral_limits<sint64_t>::minimum();

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-10", &from, &to)
    ));
    TEST_INT_EQ(min_, from);
    TEST_INT_EQ(10, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-10", &from, &to, &endptr)
    ));
    TEST_INT_EQ(min_, from);
    TEST_INT_EQ(10, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-10", 3, &from, &to)
    ));
    TEST_INT_EQ(min_, from);
    TEST_INT_EQ(10, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-10", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(min_, from);
    TEST_INT_EQ(10, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_try_parse_sint64_NEGATIVE_RANGE()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3--1", &from, &to)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(-1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3--1", &from, &to, &endptr)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(-1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3--1", 5, &from, &to)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(-1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>(
            "-3--1"
        ,   5
        ,   &from
        ,   &to
        ,   &endptr
        )
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(-1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_try_parse_sint64_OPEN_TO_MAX()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;
    sint64_t const max_ = stlsoft::integral_limits<sint64_t>::maximum();

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("10-", &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(max_, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("10-", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(max_, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("10-", 3, &from, &to)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(max_, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("10-", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10, from);
    TEST_INT_EQ(max_, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_try_parse_sint64_SIGNED_RANGE()
{
    sint64_t from;
    sint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("0-1", &from, &to)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("0-1", &from, &to, &endptr)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("0-1", 3, &from, &to)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("0-1", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("+0-+1", &from, &to)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("+0-+1", &from, &to, &endptr)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("+0-+1", 5, &from, &to)
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>(
            "+0-+1"
        ,   5
        ,   &from
        ,   &to
        ,   &endptr
        )
    ));
    TEST_INT_EQ(0, from);
    TEST_INT_EQ(1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3-+1", &from, &to)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(+1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3-+1", &from, &to, &endptr)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(+1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>("-3-+1", 5, &from, &to)
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(+1, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<sint64_t>(
            "-3-+1"
        ,   5
        ,   &from
        ,   &to
        ,   &endptr
        )
    ));
    TEST_INT_EQ(-3, from);
    TEST_INT_EQ(+1, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_try_parse_uint64_BARE()
{
    uint64_t from;
    uint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10", &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10", 2, &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10", 2, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10a", &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10a", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("a", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10a", 2, &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10a", 3, &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_FALSE(
        stlsoft::try_parse_range_of<uint64_t>("10a", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(2222u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("a", endptr);
}

static void TEST_try_parse_uint64_NEGATIVE_OPEN()
{
    uint64_t from;
    uint64_t to;
    char const* endptr = NULL;

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("-10", &from, &to)
    ));
    TEST_INT_EQ(0u, from);
    TEST_INT_EQ(10u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("-10", &from, &to, &endptr)
    ));
    TEST_INT_EQ(0u, from);
    TEST_INT_EQ(10u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("-10", 3, &from, &to)
    ));
    TEST_INT_EQ(0u, from);
    TEST_INT_EQ(10u, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("-10", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(0u, from);
    TEST_INT_EQ(10u, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_try_parse_uint64_OPEN_TO_MAX()
{
    uint64_t from;
    uint64_t to;
    char const* endptr = NULL;
    uint64_t const max_ = stlsoft::integral_limits<uint64_t>::maximum();

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("10-", &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(max_, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("10-", &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(max_, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("10-", 3, &from, &to)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(max_, to);

    from = 1111;
    to = 2222;
    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<uint64_t>("10-", 3, &from, &to, &endptr)
    ));
    TEST_INT_EQ(10u, from);
    TEST_INT_EQ(max_, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_MS_EQ("", endptr);
}

static void TEST_wchar_t()
{
    int from;
    int to;
    wchar_t const* endptr = NULL;

    REQUIRE(TEST_BOOLEAN_TRUE(
        stlsoft::try_parse_range_of<int>(L"2-3", &from, &to, &endptr)
    ));
    TEST_INT_EQ(2, from);
    TEST_INT_EQ(3, to);
    REQUIRE(TEST_PTR_NOT_NULL(endptr));
    TEST_WS_EQ(L"", endptr);

    std::pair<int, int> const r =
        stlsoft::string_to_integer_range(
            L"-10--9"
        ,   static_cast<wchar_t const**>(0)
        );

    TEST_INT_EQ(-10, r.first);
    TEST_INT_EQ(-9, r.second);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

