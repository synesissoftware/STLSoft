/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/conversion/integer_to_string/integer_to_hexadecimal_string/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::integer_to_hexadecimal_string()`.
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

#include <stlsoft/conversion/integer_to_string/integer_to_hexadecimal_string.hpp>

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
    static void TEST_uint8_t_TABLE();
    static void TEST_uint16_t_TABLE();
    static void TEST_uint32_t_TABLE();
    static void TEST_uint64_t_TABLE();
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
        XTESTS_RUN_CASE(TEST_uint8_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint16_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint32_t_TABLE);
        XTESTS_RUN_CASE(TEST_uint64_t_TABLE);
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

static void TEST_ARRAY_NATIVE_TYPES()
{
#ifdef STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT
    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(sz, 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(sz, -123);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(sz, +123);

        TEST_MS_EQ("7b", s);
    }

    {
        char                sz[24];
        unsigned int const  value = 0xABu;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(sz, value);

        TEST_MS_EQ("ab", s);
    }
#endif /* STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT */
}

static void TEST_EXHAUSTIVE_uint8_t()
{
    typedef stlsoft::uint8_t integer_t;

    char const* const fmt = stlsoft::integral_printf_format_traits<integer_t>::hexadecimal_format_a(false);

    { for (unsigned i = 0; i != 256u; ++i)
    {
        char                expected[24];
        char                buf[24];
        size_t              n;
        integer_t const     v = static_cast<integer_t>(i);
        int const           n0 = ::snprintf(expected, STLSOFT_NUM_ELEMENTS(expected), fmt, static_cast<unsigned>(v));
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_INT_EQ(size_t(n0), n);
        TEST_MS_EQ(expected, s);
    }}
}

static void TEST_EXHAUSTIVE_uint16_t()
{
    typedef stlsoft::uint16_t integer_t;

    char const* const fmt = stlsoft::integral_printf_format_traits<integer_t>::hexadecimal_format_a(false);

    { for (unsigned i = 0; i != 65536u; ++i)
    {
        char                expected[24];
        char                buf[24];
        size_t              n;
        integer_t const     v = static_cast<integer_t>(i);
        int const           n0 = ::snprintf(expected, STLSOFT_NUM_ELEMENTS(expected), fmt, static_cast<unsigned>(v));
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_INT_EQ(size_t(n0), n);
        TEST_MS_EQ(expected, s);
    }}
}

static void TEST_LENGTH_AND_N()
{
    {
        char                sz[24];
        size_t              n;
        int const           value = 0;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                sz[24];
        size_t              n;
        int const           value = -123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(3u, n);
        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        size_t              n;
        int const           value = +123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value, &n);

        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("7b", s);
    }
}

static void TEST_NATIVE_TYPES()
{
    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), 0);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), -123);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), +123);

        TEST_MS_EQ("7b", s);
    }

    {
        char                sz[24];
        long const          value = -123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        short const         value = -123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        signed char const   value = -123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        unsigned int const  value = 0xABu;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("ab", s);
    }
}

static void TEST_OCTAL_LITERAL_VALUES()
{
    {
        char                buf[24];
        size_t              n;
        int const           v = 0;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("0", s);
    }

    {
        char                buf[24];
        size_t              n;
        int const           v = 012;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(1u, n);
        TEST_MS_EQ("a", s);
    }

    {
        char                buf[24];
        size_t              n;
        int const           v = 0177;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("7f", s);
    }

    {
        char                buf[24];
        size_t              n;
        int const           v = 077;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("3f", s);
    }

#ifdef STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT
    {
        char                buf[24];
        int const           v = 077;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, v);

        TEST_MS_EQ("3f", s);
    }
#endif /* STLSOFT_CF_STATIC_ARRAY_SIZE_DETERMINATION_SUPPORT */

    {
        char                    buf[24];
        size_t                  n;
        stlsoft::sint8_t const  v = -07;
        char const* const       s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[24];
        size_t                  n;
        stlsoft::sint16_t const v = -07;
        char const* const       s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[24];
        size_t                  n;
        stlsoft::sint32_t const v = -07;
        char const* const       s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }

    {
        char                    buf[24];
        size_t                  n;
        stlsoft::sint64_t const v = -07;
        char const* const       s = stlsoft::integer_to_hexadecimal_string(&buf[0], STLSOFT_NUM_ELEMENTS(buf), v, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(2u, n);
        TEST_MS_EQ("-7", s);
    }
}

static void TEST_POINTER_LENGTH()
{
    {
        char                sz[24];
        int const           value = 0;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("0", s);
    }

    {
        char                sz[24];
        int const           value = -123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("-7b", s);
    }

    {
        char                sz[24];
        int const           value = +123;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(&sz[0], STLSOFT_NUM_ELEMENTS(sz), value);

        TEST_MS_EQ("7b", s);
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
        {   static_cast<stlsoft::sint8_t>(0x80), "-80",  },
        {   -100,                               "-64",  },
        {   -1,                                 "-1",   },
        {   0,                                  "0",    },
        {   01,                                 "1",    },
        {   10,                                 "a",    },
        {   0177,                               "7f",   },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   static_cast<stlsoft::sint16_t>(0x8000), "-8000", },
        {   -10000,                                 "-2710", },
        {   -100,                                   "-64",   },
        {   -1,                                     "-1",    },
        {   0,                                      "0",     },
        {   01,                                     "1",     },
        {   10,                                     "a",     },
        {   0177,                                   "7f",    },
        {   017777,                                 "1fff",  },
        {   32000,                                  "7d00",  },
        {   static_cast<stlsoft::sint16_t>(0x7FFF), "7fff",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   static_cast<stlsoft::sint32_t>(0x80000000), "-80000000", },
        {   -100000000,                                 "-5f5e100",  },
        {   -1000000,                                   "-f4240",    },
        {   -10000,                                     "-2710",     },
        {   -100,                                       "-64",       },
        {   -1,                                         "-1",        },
        {   0,                                          "0",         },
        {   01,                                         "1",         },
        {   10,                                         "a",         },
        {   0177,                                       "7f",        },
        {   017777,                                     "1fff",      },
        {   32000,                                      "7d00",      },
        {   64000,                                      "fa00",      },
        {   1000000000,                                 "3b9aca00",  },
        {   static_cast<stlsoft::sint32_t>(0x7FFFFFFF), "7fffffff",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   static_cast<stlsoft::sint64_t>(0x8000000000000000LL), "-8000000000000000", },
        {   -100000000,                                           "-5f5e100",          },
        {   -1000000,                                             "-f4240",            },
        {   -10000,                                               "-2710",             },
        {   -100,                                                 "-64",               },
        {   -1,                                                   "-1",                },
        {   0,                                                    "0",                 },
        {   01,                                                   "1",                 },
        {   10,                                                   "a",                 },
        {   0177,                                                 "7f",                },
        {   017777,                                               "1fff",              },
        {   32000,                                                "7d00",              },
        {   64000,                                                "fa00",              },
        {   1000000000,                                           "3b9aca00",          },
        {   static_cast<stlsoft::sint64_t>(0x7FFFFFFFFFFFFFFFLL), "7fffffffffffffff",  },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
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
        {   10,     "a",    },
        {   0177,   "7f",   },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   10,     "a",        },
        {   0177,   "7f",       },
        {   017777, "1fff",     },
        {   64000,  "fa00",     },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   10,             "a",            },
        {   0177,           "7f",           },
        {   017777,         "1fff",         },
        {   64000,          "fa00",         },
        {   1000000000,     "3b9aca00",     },
        {   0xFFFFFFFFu,    "ffffffff",     },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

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
        {   0,                                          "0",                },
        {   01,                                         "1",                },
        {   10,                                         "a",                },
        {   0177,                                       "7f",               },
        {   017777,                                     "1fff",             },
        {   64000,                                      "fa00",             },
        {   1000000000,                                 "3b9aca00",         },
        {   static_cast<stlsoft::uint64_t>(0x7FFFFFFFFFFFFFFFULL), "7fffffffffffffff", },
        {   static_cast<stlsoft::uint64_t>(0xFFFFFFFFFFFFFFFFULL), "ffffffffffffffff", },
    };

    { for (size_t i = 0; i != STLSOFT_NUM_ELEMENTS(items); ++i)
    {
        char                buf[24];
        size_t              n;
        char const* const   s = stlsoft::integer_to_hexadecimal_string(buf, STLSOFT_NUM_ELEMENTS(buf), items[i].value, &n);

        TEST_PTR_NOT_NULL(s);
        TEST_INT_EQ(::strlen(items[i].result), n);
        TEST_MS_EQ(items[i].result, s);
    }}
}

static void TEST_wchar_t()
{
    {
        wchar_t                 sz[24];
        size_t                  n;
        wchar_t const* const    s = stlsoft::integer_to_hexadecimal_string(sz, STLSOFT_NUM_ELEMENTS(sz), 0, &n);

        TEST_INT_EQ(1u, n);
        TEST_WS_EQ(L"0", s);
    }

    {
        wchar_t                 sz[24];
        size_t                  n;
        wchar_t const* const    s = stlsoft::integer_to_hexadecimal_string(sz, STLSOFT_NUM_ELEMENTS(sz), 0xAB, &n);

        TEST_INT_EQ(2u, n);
        TEST_WS_EQ(L"ab", s);
    }
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

