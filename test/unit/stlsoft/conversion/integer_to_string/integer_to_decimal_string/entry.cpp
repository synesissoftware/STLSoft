/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_string/integer_to_decimal_string/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::integer_to_decimal_string()`.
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

#include <stlsoft/conversion/integer_to_string/integer_to_decimal_string.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>
#include <stlsoft/traits/integral_printf_format_traits.hpp>

/* Standard C header files */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_ARRAY_NATIVE_TYPES();
    static void TEST_EXHAUSTIVE_uint8_t();
    static void TEST_EXHAUSTIVE_uint16_t();
    static void TEST_LENGTH_AND_N();
    static void TEST_NATIVE_TYPES();
    static void TEST_OCTAL_LITERAL_VALUES();
    static void TEST_POINTER_LENGTH();
    static void TEST_sint8_t_TABLE();
    static void TEST_sint16_t_TABLE();
    static void TEST_sint32_t_TABLE();
    static void TEST_sint64_t_TABLE();
    static void TEST_TIGHT_BUFFERS();
    static void TEST_uint8_t_TABLE();
    static void TEST_uint16_t_TABLE();
    static void TEST_uint32_t_TABLE();
    static void TEST_uint64_t_TABLE();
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
        XTESTS_RUN_CASE(TEST_ARRAY_NATIVE_TYPES);
        XTESTS_RUN_CASE(TEST_EXHAUSTIVE_uint8_t);
        XTESTS_RUN_CASE(TEST_EXHAUSTIVE_uint16_t);
        XTESTS_RUN_CASE(TEST_LENGTH_AND_N);
        XTESTS_RUN_CASE(TEST_NATIVE_TYPES);
        XTESTS_RUN_CASE(TEST_OCTAL_LITERAL_VALUES);
        XTESTS_RUN_CASE(TEST_POINTER_LENGTH);
        XTESTS_RUN_CASE(TEST_sint8_t_TABLE);
        XTESTS_RUN_CASE(TEST_sint16_t_TABLE);
        XTESTS_RUN_CASE(TEST_sint32_t_TABLE);
        XTESTS_RUN_CASE(TEST_sint64_t_TABLE);
        XTESTS_RUN_CASE(TEST_TIGHT_BUFFERS);
        XTESTS_RUN_CASE(TEST_uint8_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint16_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint32_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint64_t_TABLE);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_ARRAY_NATIVE_TYPES()
{
#ifdef STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT
    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(sz, 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(sz, -123);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(sz, +123);

        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        long const          value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        short const         value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        signed char const   value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        unsigned int const  value = 123u;
        char const* const   s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned long const     value = 123ul;
        char const* const       s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned short const    value = 123u;
        char const* const       s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned char const     value = 123u;
        char const* const       s = stlsoft::integer_to_decimal_string(sz, value);

        TEST_MS_EQ("123", s);
    }
#endif /* STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT */
}

static void TEST_EXHAUSTIVE_uint8_t()
{
    typedef stlsoft::uint8_t integer_t;

    char const* const fmt = stlsoft::integral_printf_format_traits<integer_t>::decimal_format_a();

    { for (unsigned i = 0; i != 256u; ++i)
    {
        char                expected[21];
        char                buf[21];
        size_t              n;
        integer_t const     v = static_cast<integer_t>(i);
        int const           n0 = ::snprintf(expected, STLSOFT_NUM_ELEMENTS(expected), fmt, static_cast<unsigned>(v));
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_INT_EQ(size_t(n0), n);
        TEST_MS_EQ(expected, s);
    }}
}

static void TEST_EXHAUSTIVE_uint16_t()
{
    typedef stlsoft::uint16_t integer_t;

    char const* const fmt = stlsoft::integral_printf_format_traits<integer_t>::decimal_format_a();

    { for (unsigned i = 0; i != 65536u; ++i)
    {
        char                expected[21];
        char                buf[21];
        size_t              n;
        integer_t const     v = static_cast<integer_t>(i);
        int const           n0 = ::snprintf(expected, STLSOFT_NUM_ELEMENTS(expected), fmt, static_cast<unsigned>(v));
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_INT_EQ(size_t(n0), n);
        TEST_MS_EQ(expected, s);
    }}
}

static void TEST_LENGTH_AND_N()
{
    {
        char                sz[21];
        size_t              n;
        int const           value = 0;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        size_t              n;
        int const           value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        size_t              n;
        int const           value = +123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        size_t              n;
        long const          value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        size_t              n;
        short const         value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        size_t              n;
        signed char const   value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(4u, n);
        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        size_t              n;
        unsigned int const  value = 123u;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("123", s);
    }
}

static void TEST_NATIVE_TYPES()
{
    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), -123);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), +123);

        TEST_MS_EQ("123", s);
    }

    {
        char                sz[21];
        long const          value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        short const         value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        signed char const   value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        unsigned int const  value = 123u;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned long const     value = 123ul;
        char const* const       s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned short const    value = 123u;
        char const* const       s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }

    {
        char                    sz[21];
        unsigned char const     value = 123u;
        char const* const       s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }
}

static void TEST_OCTAL_LITERAL_VALUES()
{
    {
        char                buf[21];
        size_t              n;
        int const           v = 0;
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                buf[21];
        size_t              n;
        int const           v = 012;
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("10", s);
    }

    {
        char                buf[21];
        size_t              n;
        int const           v = 0177;
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("127", s);
    }

    {
        char                buf[21];
        size_t              n;
        int const           v = 077;
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("63", s);
    }

#ifdef STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT
    {
        char                buf[21];
        size_t              n;
        int const           v = 077;
        char const* const   s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);
        char const* const   s2 = stlsoft::integer_to_decimal_string(buf, v);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("63", s);
        TEST_MS_EQ("63", s2);
    }
#endif /* STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT */

    {
        char                    buf[5];
        size_t                  n;
        stlsoft::sint8_t const  v = -07;
        char const* const       s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[7];
        size_t                  n;
        stlsoft::sint16_t const v = -07;
        char const* const       s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[12];
        size_t                  n;
        stlsoft::sint32_t const v = -07;
        char const* const       s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[21];
        size_t                  n;
        stlsoft::sint64_t const v = -07;
        char const* const       s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }
}

static void TEST_POINTER_LENGTH()
{
    {
        char                sz[21];
        int const           value = 0;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[21];
        int const           value = -123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-123", s);
    }

    {
        char                sz[21];
        int const           value = +123;
        char const* const   s = stlsoft::integer_to_decimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("123", s);
    }
}

static void TEST_sint8_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::sint8_t    value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   static_cast<stlsoft::sint8_t>(0x80), "-128", },
        {   -100,                               "-100", },
        {   -1,                                 "-1",   },
        {   0,                                  "0",    },
        {   01,                                 "1",    },
        {   10,                                 "10",   },
        {   0177,                               "127",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[5];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_sint16_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::sint16_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   static_cast<stlsoft::sint16_t>(0x8000), "-32768", },
        {   -10000,                                 "-10000", },
        {   -100,                                   "-100",   },
        {   -1,                                     "-1",     },
        {   0,                                      "0",      },
        {   01,                                     "1",      },
        {   10,                                     "10",     },
        {   0177,                                   "127",    },
        {   017777,                                 "8191",   },
        {   32000,                                  "32000",  },
        {   static_cast<stlsoft::sint16_t>(0x7FFF), "32767",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[7];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_sint32_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::sint32_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   static_cast<stlsoft::sint32_t>(0x80000000), "-2147483648", },
        {   -100000000,                                 "-100000000",  },
        {   -1000000,                                   "-1000000",    },
        {   -10000,                                     "-10000",      },
        {   -100,                                       "-100",        },
        {   -1,                                         "-1",          },
        {   0,                                          "0",           },
        {   01,                                         "1",           },
        {   10,                                         "10",          },
        {   0177,                                       "127",         },
        {   017777,                                     "8191",        },
        {   32000,                                      "32000",       },
        {   64000,                                      "64000",       },
        {   1000000000,                                 "1000000000",  },
        {   static_cast<stlsoft::sint32_t>(0x7FFFFFFF), "2147483647",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[12];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_sint64_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::sint64_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   static_cast<stlsoft::sint64_t>(0x8000000000000000LL), "-9223372036854775808", },
        {   -100000000,                                           "-100000000",          },
        {   -1000000,                                             "-1000000",            },
        {   -10000,                                               "-10000",              },
        {   -100,                                                 "-100",                },
        {   -1,                                                   "-1",                  },
        {   0,                                                    "0",                   },
        {   01,                                                   "1",                   },
        {   10,                                                   "10",                  },
        {   0177,                                                 "127",                 },
        {   017777,                                               "8191",                },
        {   32000,                                                "32000",               },
        {   64000,                                                "64000",               },
        {   1000000000,                                           "1000000000",          },
        {   static_cast<stlsoft::sint64_t>(0x7FFFFFFFFFFFFFFFLL), "9223372036854775807",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_TIGHT_BUFFERS()
{
    {
        char                    buf[4];
        size_t                  n;
        stlsoft::uint8_t const  v = 077;
        char const* const       s = stlsoft::integer_to_decimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("63", s);
    }
}

static void TEST_uint8_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::uint8_t    value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   0,      "0",    },
        {   1,      "1",    },
        {   10,     "10",   },
        {   0177,   "127",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[4];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_uint16_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::uint16_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   0,      "0",        },
        {   01,     "1",        },
        {   10,     "10",       },
        {   0177,   "127",      },
        {   017777, "8191",     },
        {   64000,  "64000",    },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[6];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_uint32_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::uint32_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   0,              "0",            },
        {   01,             "1",            },
        {   10,             "10",           },
        {   0177,           "127",          },
        {   017777,         "8191",         },
        {   64000,          "64000",        },
        {   1000000000,     "1000000000",   },
        {   0xFFFFFFFFu,    "4294967295",   },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[11];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_uint64_t_TABLE()
{
    struct mapping_t
    {
        stlsoft::uint64_t   value;
        char const*         result;
    };

    static mapping_t const items[] =
    {
        {   0,                                          "0",                    },
        {   01,                                         "1",                    },
        {   10,                                         "10",                   },
        {   0177,                                       "127",                  },
        {   017777,                                     "8191",                 },
        {   64000,                                      "64000",                },
        {   1000000000,                                 "1000000000",           },
        {   static_cast<stlsoft::uint64_t>(0x7FFFFFFFFFFFFFFFULL), "9223372036854775807", },
        {   static_cast<stlsoft::uint64_t>(0xFFFFFFFFFFFFFFFFULL), "18446744073709551615", },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[21];
        size_t              n;
        char const* const   s = stlsoft::integer_to_decimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


