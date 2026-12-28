/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_lc_string/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::integer_to_lc_string`.
 *
 * Created: 1st November 2011
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * feature control
 */


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* /////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/conversion/integer_to_string/integer_to_lc_string.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <limits>

/* Standard C header files */
#include <ctype.h>
#include <stdint.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */


namespace {

    static void TEST_integer_to_lc_string_987654321();

    static void TEST_integer_to_decimal_string_POWERS_OF_TEN();
    static void TEST_integer_to_lc_string_EMPTY_GROUPING();
    static void TEST_integer_to_lc_string_GROUPS_OF_3();
    static void TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_3_THEN_STOP();
    static void TEST_integer_to_lc_string_GROUPS_OF_2_THEN_3();
    static void TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_2_THEN_3_THEN_STOP();
    static void TEST_integer_to_lc_string_NEPAL_GROUPING();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char *argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.conversion.integer_to_lc_string", verbosity))
    {
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_987654321);

        XTESTS_RUN_CASE(TEST_integer_to_decimal_string_POWERS_OF_TEN);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_EMPTY_GROUPING);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_GROUPS_OF_3);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_3_THEN_STOP);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_GROUPS_OF_2_THEN_3);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_2_THEN_3_THEN_STOP);
        XTESTS_RUN_CASE(TEST_integer_to_lc_string_NEPAL_GROUPING);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}

/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    struct mapping_t
    {
        int            value;
        char const*    result;
    };


static void TEST_integer_to_lc_string_987654321()
{
    char        sz[101];
    size_t      n;
    char const* s;

    s = stlsoft::integer_to_lc_string("\3\3", ',', &sz[0], STLSOFT_NUM_ELEMENTS(sz), 987654321, &n);

    TEST_INT_EQ(11u, n);
    TEST_MS_EQ("987,654,321", s);

    s = stlsoft::integer_to_lc_string("\3\2", ',', &sz[0], STLSOFT_NUM_ELEMENTS(sz), 987654321, &n);

    TEST_INT_EQ(12u, n);
    TEST_MS_EQ("98,76,54,321", s);

    s = stlsoft::integer_to_lc_string("\10", ',', &sz[0], STLSOFT_NUM_ELEMENTS(sz), 987654321, &n);

    TEST_INT_EQ(10u, n);
    TEST_MS_EQ("9,87654321", s);

    s = stlsoft::integer_to_lc_string("\x8", ',', &sz[0], STLSOFT_NUM_ELEMENTS(sz), 987654321, &n);

    TEST_INT_EQ(10u, n);
    TEST_MS_EQ("9,87654321", s);
}

static void TEST_integer_to_decimal_string_POWERS_OF_TEN()
{
    static mapping_t const  mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "100"           },
        {    1000           ,   "1000"          },
        {    10000          ,   "10000"         },
        {    100000         ,   "100000"        },
        {    1000000        ,   "1000000"       },
        {    10000000       ,   "10000000"      },
        {    100000000      ,   "100000000"     },
        {    1000000000     ,   "1000000000"    },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char                sz[41];
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_EMPTY_GROUPING()
{
    static char const       grouping[]        =    "\0";
    static char const       thousands_sep[]    =    ",";
    static mapping_t const  mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "100"           },
        {    1000           ,   "1000"          },
        {    10000          ,   "10000"         },
        {    100000         ,   "100000"        },
        {    1000000        ,   "1000000"       },
        {    10000000       ,   "10000000"      },
        {    100000000      ,   "100000000"     },
        {    1000000000     ,   "1000000000"    },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char        sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_GROUPS_OF_3()
{
    // Australia, UK, US, ...
    static char const    grouping[]        =    "\3";
    static char const    thousands_sep[]    =    ",";
    static mapping_t const    mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "100"           },
        {    1000           ,   "1,000"         },
        {    10000          ,   "10,000"        },
        {    100000         ,   "100,000"       },
        {    1000000        ,   "1,000,000"     },
        {    10000000       ,   "10,000,000"    },
        {    100000000      ,   "100,000,000"   },
        {    1000000000     ,   "1,000,000,000" },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char        sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_3_THEN_STOP()
{
    static char const    grouping[]        =    { char(3), char(CHAR_MAX), char(0) };
    static char const    thousands_sep[]    =    ",";
    static mapping_t const    mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "100"           },
        {    1000           ,   "1,000"         },
        {    10000          ,   "10,000"        },
        {    100000         ,   "100,000"       },
        {    1000000        ,   "1000,000"      },
        {    10000000       ,   "10000,000"     },
        {    100000000      ,   "100000,000"    },
        {    1000000000     ,   "1000000,000"   },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char        sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_GROUPS_OF_2_THEN_3()
{
    static char const    grouping[]        =    { char(2), char(3), char(0) };
    static char const    thousands_sep[]    =    ",";
    static mapping_t const    mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "1,00"          },
        {    1000           ,   "10,00"         },
        {    10000          ,   "100,00"        },
        {    100000         ,   "1,000,00"      },
        {    1000000        ,   "10,000,00"     },
        {    10000000       ,   "100,000,00"    },
        {    100000000      ,   "1,000,000,00"  },
        {    1000000000     ,   "10,000,000,00" },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char        sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_CHAR_GROUPING_GROUPS_OF_2_THEN_3_THEN_STOP()
{
    static char const    grouping[]        =    { char(2), char(3), char(CHAR_MAX), char(0) };
    static char const    thousands_sep[]    =    ",";
    static mapping_t const    mappings[] =
    {
        {    0              ,   "0"             },
        {    1              ,   "1"             },
        {    10             ,   "10"            },
        {    100            ,   "1,00"          },
        {    1000           ,   "10,00"         },
        {    10000          ,   "100,00"        },
        {    100000         ,   "1,000,00"      },
        {    1000000        ,   "10,000,00"     },
        {    10000000       ,   "100,000,00"    },
        {    100000000      ,   "1000,000,00"   },
        {    1000000000     ,   "10000,000,00"  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char        sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}

static void TEST_integer_to_lc_string_NEPAL_GROUPING()
{
    // Nepal
    static char const    grouping[]        =    { char(3), char(2), char(0) };
    static char const    thousands_sep[]    =    ",";
    static mapping_t const    mappings[] =
    {
        {    0              ,   "0"                 },
        {    1              ,   "1"                 },
        {    10             ,   "10"                },
        {    100            ,   "100"               },
        {    1000           ,   "1,000"             },
        {    10000          ,   "10,000"            },
        {    100000         ,   "1,00,000"          },
        {    1000000        ,   "10,00,000"         },
        {    10000000       ,   "1,00,00,000"       },
        {    100000000      ,   "10,00,00,000"      },
        {    1000000000     ,   "1,00,00,00,000"    },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(mappings); ++i)
    {
        char                sz[41];
        char const* const   s = stlsoft::integer_to_lc_string(grouping, *thousands_sep, &sz[0], STLSOFT_NUM_ELEMENTS(sz), mappings[i].value);

        TEST_MS_EQ(mappings[i].result, s);
    }}
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */

