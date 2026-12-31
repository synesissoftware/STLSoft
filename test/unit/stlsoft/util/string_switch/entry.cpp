/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/string_switch/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::count_hexadecimal_digits`.
 *
 * Created: 9th June 2010
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/util/string_switch.hpp>

/* /////////////////////////////////////
 * general includes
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

namespace {

    static void TEST_string_switch_CHAR_ONE_CASE_MISS_THEN_MATCH();
    static void TEST_string_switch_CHAR_TWO_CASES();
    static void TEST_string_switch_CHAR_THREE_CASES();
    static void TEST_string_switch_CHAR_FOUR_CASES();
    static void TEST_string_switch_CHAR_FIVE_CASES();
    static void TEST_string_switch_CHAR_SIX_CASES();
    static void TEST_string_switch_CHAR_SEVEN_CASES();
    static void TEST_string_switch_CHAR_EIGHT_CASES();
    static void TEST_string_switch_CHAR_NINE_CASES();
    static void TEST_string_switch_CHAR_TEN_CASES();

    static void TEST_string_switch2_CHAR_TEN_CASES();

    static void TEST_string_switch_CHAR_WITH_DEFAULT_ONE_CASE();
    static void TEST_string_switch_CHAR_WITH_DEFAULT_TWO_CASES();

    static void TEST_string_switch_WCHAR_ONE_CASE_MISS_THEN_MATCH();
    static void TEST_string_switch_WCHAR_TWO_CASES();
    static void TEST_string_switch_WCHAR_THREE_CASES();
    static void TEST_string_switch_WCHAR_FOUR_CASES();
    static void TEST_string_switch_WCHAR_FIVE_CASES();
    static void TEST_string_switch_WCHAR_SIX_CASES();
    static void TEST_string_switch_WCHAR_SEVEN_CASES();
    static void TEST_string_switch_WCHAR_EIGHT_CASES();
    static void TEST_string_switch_WCHAR_NINE_CASES();
    static void TEST_string_switch_WCHAR_TEN_CASES();
    static void TEST_string_switch2_WCHAR_TEN_CASES();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main
 */

int main(int argc, char **argv)
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.util.string_switch", verbosity))
    {
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_ONE_CASE_MISS_THEN_MATCH);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_TWO_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_THREE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_FOUR_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_FIVE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_SIX_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_SEVEN_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_EIGHT_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_NINE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_TEN_CASES);

        XTESTS_RUN_CASE(TEST_string_switch2_CHAR_TEN_CASES);

        XTESTS_RUN_CASE(TEST_string_switch_CHAR_WITH_DEFAULT_ONE_CASE);
        XTESTS_RUN_CASE(TEST_string_switch_CHAR_WITH_DEFAULT_TWO_CASES);

        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_ONE_CASE_MISS_THEN_MATCH);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_TWO_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_THREE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_FOUR_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_FIVE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_SIX_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_SEVEN_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_EIGHT_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_NINE_CASES);
        XTESTS_RUN_CASE(TEST_string_switch_WCHAR_TEN_CASES);
        XTESTS_RUN_CASE(TEST_string_switch2_WCHAR_TEN_CASES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace stlsoft {

    template<
        typename Name
    ,   typename Value
    >
    struct enum_map
    {
        Name    name;
        Value   value;
    };

#if 0
    template<
        ss_typename_param_k C
    ,   ss_typename_param_k E
    ,   ss_typename_param_k Name
    ,   ss_typename_param_k Value
    >
    inline
    bool
    string_switch2(
        C const*                      s
    ,   E*                            result
    ,   enum_map<Name, Value> const*  cases
    ,   size_t                        numCases
    )
#else /* ? 0 */
    template<
        ss_typename_param_k C
    ,   ss_typename_param_k E
    ,   ss_typename_param_k A
    >
    inline
    bool
    string_switch2(
        C const*                      s
    ,   E*                            result
    ,   A const*                      cases
    ,   size_t                        numCases
    )
#endif /* 0 */
    {
        typedef stlsoft_char_traits<C> char_traits_t;

        size_t const len = char_traits_t::length(s);

      { for (ss_size_t i = 0; i != numCases; ++i)
      {
#if 0
          enum_map<Name, Value> const&  case_   =   cases[i];
#else /* ? 0 */
          A const&                      case_   =   cases[i];
#endif /* 0 */
            size_t const                caselen =   char_traits_t::length(case_.name);

            if (caselen == len &&
                0 == char_traits_t::compare(case_.name, s, len))
            {
                *result = case_.value;
                return true;
            }
        }}

        return false;
    }
} // namespace stlsoft


namespace {

/* /////////////////////////////////////////////////////////////////////////
 * 1_x
 */

static void TEST_string_switch_CHAR_ONE_CASE_MISS_THEN_MATCH()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_FALSE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                )
            )
        )
    );

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "B",  11
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_TWO_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_THREE_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_FOUR_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_FIVE_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_SIX_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                ,   "F",  15
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_SEVEN_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                ,   "F",  15
                ,   "G",  16
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_EIGHT_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                ,   "F",  15
                ,   "G",  16
                ,   "H",  17
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_NINE_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                ,   "F",  15
                ,   "G",  16
                ,   "H",  17
                ,   "I",  18
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_CHAR_TEN_CASES()
{
    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  10
                ,   "B",  11
                ,   "C",  12
                ,   "D",  13
                ,   "E",  14
                ,   "F",  15
                ,   "G",  16
                ,   "H",  17
                ,   "I",  18
                ,   "J",  19
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch2_CHAR_TEN_CASES()
{
    static const stlsoft::enum_map<const char*, int> cases[] =
    {
            {"A",  10}
        ,   {"B",  11}
        ,   {"C",  12}
        ,   {"D",  13}
        ,   {"E",  14}
        ,   {"F",  15}
        ,   {"G",  16}
        ,   {"H",  17}
        ,   {"I",  18}
        ,   {"J",  19}
    };

    char const  VAR[] = "B";
    int         var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch2(
                VAR
            ,   &var
            ,   cases
            ,   dimensionof(cases)
            )
        )
    );

    TEST_INT_EQ(11, var);
}


/* /////////////////////////////////////////////////////////////////////////
 * 2_x
 */

static void TEST_string_switch_CHAR_WITH_DEFAULT_ONE_CASE()
{
    char const  VAR[] = "B";
    int         var       =   0x00;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_FALSE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "A",  0x01
                )
            ,   var
            )
        )
    );

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    "B",  0x02
                )
            ,   var
            )
        )
    );

    TEST_INT_EQ(0x02, var);
}

static void TEST_string_switch_CHAR_WITH_DEFAULT_TWO_CASES()
{
    char const  VAR[] = "B";
    int         var       =   0x10;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                "A",  0x01
            ,   "B",  0x02
            )
            ,   var
            )
        )
    );

    TEST_INT_EQ(0x12, var);
}


/* /////////////////////////////////////////////////////////////////////////
 * 3_x
 */

static void TEST_string_switch_WCHAR_ONE_CASE_MISS_THEN_MATCH()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_FALSE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                )
            )
        )
    );

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"B",  11
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_TWO_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_THREE_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_FOUR_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_FIVE_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_SIX_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                ,   L"F",  15
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_SEVEN_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                ,   L"F",  15
                ,   L"G",  16
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_EIGHT_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                ,   L"F",  15
                ,   L"G",  16
                ,   L"H",  17
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_NINE_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                ,   L"F",  15
                ,   L"G",  16
                ,   L"H",  17
                ,   L"I",  18
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch_WCHAR_TEN_CASES()
{
    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch(
                VAR
            ,   &var
            ,   stlsoft::string_cases(
                    L"A",  10
                ,   L"B",  11
                ,   L"C",  12
                ,   L"D",  13
                ,   L"E",  14
                ,   L"F",  15
                ,   L"G",  16
                ,   L"H",  17
                ,   L"I",  18
                ,   L"J",  19
                )
            )
        )
    );

    TEST_INT_EQ(11, var);
}

static void TEST_string_switch2_WCHAR_TEN_CASES()
{
    static const stlsoft::enum_map<const wchar_t*, int> cases[] =
    {
        {L"A",  10}
    ,   {L"B",  11}
    ,   {L"C",  12}
    ,   {L"D",  13}
    ,   {L"E",  14}
    ,   {L"F",  15}
    ,   {L"G",  16}
    ,   {L"H",  17}
    ,   {L"I",  18}
    ,   {L"J",  19}
    };

    wchar_t const   VAR[] = L"B";
    int             var = -1;

    XTESTS_REQUIRE(
        TEST_BOOLEAN_TRUE(
            stlsoft::string_switch2(
                VAR
            ,   &var
            ,   cases
            ,   dimensionof(cases)
            )
        )
    );

    TEST_INT_EQ(11, var);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

