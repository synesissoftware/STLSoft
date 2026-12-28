/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/string/string_slice/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::basic_string_slice`.
 *
 * Created: 19th February 2010
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/string/string_slice.hpp>

/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <iomanip>
#include <sstream>
#include <string>

/* Standard C header files */
#include <stdlib.h>

/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_TYPE_EXISTS();
    static void TEST_CONSTRUCTOR_CALLABLE();
    static void TEST_CONSTRUCTED_STATE();
    static void TEST_CONSTRUCTED_SUBSLICE();
    static void TEST_CONSTRUCTED_FROM_C_STRING();
    static void TEST_COPY_CONSTRUCTION();
    static void TEST_ASSIGNMENT();
    static void TEST_STRING_ACCESS_SHIMS_BY_VALUE();
    static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_VALUE();
    static void TEST_STRING_ACCESS_SHIMS_BY_POINTER();
    static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_POINTER();
    static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_NULL();
    static void TEST_EQUALITY_OPERATOR();
    static void TEST_LESS_THAN_OPERATOR();
    static void TEST_GREATER_THAN_OPERATOR();
    static void TEST_LESSGREATEREQUAL_OPERATORS_EQUAL();
    static void TEST_LESSGREATEREQUAL_OPERATORS_UNEQUAL();
    static void TEST_compare_EMPTY();
    static void TEST_compare_EMBEDDED_NUL();
    static void TEST_compare_HIGH_BIT();
    static void TEST_INSERTION_DEFAULT();
    static void TEST_INSERTION_WITH_WIDTH();
    static void TEST_INSERTION_WITH_FILL_AND_WIDTH();
    static void TEST_INSERTION_FIELD_WIDTH();
    static void TEST_CONST_ITERATORS();
} // anonymous namespace


/* /////////////////////////////////////////////////////////////////////////
 * main()
 */

int main(int argc, char *argv[])
{
    int retCode = EXIT_SUCCESS;
    int verbosity = 2;

    XTESTS_COMMANDLINE_PARSEVERBOSITY(argc, argv, &verbosity);

    if (XTESTS_START_RUNNER("test.unit.stlsoft.string.string_slice", verbosity))
    {
        XTESTS_RUN_CASE(TEST_TYPE_EXISTS);
        XTESTS_RUN_CASE(TEST_CONSTRUCTOR_CALLABLE);
        XTESTS_RUN_CASE(TEST_CONSTRUCTED_STATE);
        XTESTS_RUN_CASE(TEST_CONST_ITERATORS);
        XTESTS_RUN_CASE(TEST_CONSTRUCTED_SUBSLICE);
        XTESTS_RUN_CASE(TEST_CONSTRUCTED_FROM_C_STRING);
        XTESTS_RUN_CASE(TEST_COPY_CONSTRUCTION);
        XTESTS_RUN_CASE(TEST_ASSIGNMENT);
        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS_BY_VALUE);
        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_VALUE);
        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS_BY_POINTER);
        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_POINTER);
        XTESTS_RUN_CASE(TEST_STRING_ACCESS_SHIMS_MULTIBYTE_NULL);
        XTESTS_RUN_CASE(TEST_EQUALITY_OPERATOR);
        XTESTS_RUN_CASE(TEST_LESS_THAN_OPERATOR);
        XTESTS_RUN_CASE(TEST_GREATER_THAN_OPERATOR);
        XTESTS_RUN_CASE(TEST_LESSGREATEREQUAL_OPERATORS_EQUAL);
        XTESTS_RUN_CASE(TEST_LESSGREATEREQUAL_OPERATORS_UNEQUAL);
        XTESTS_RUN_CASE(TEST_compare_EMPTY);
        XTESTS_RUN_CASE(TEST_compare_EMBEDDED_NUL);
        XTESTS_RUN_CASE(TEST_compare_HIGH_BIT);
        XTESTS_RUN_CASE(TEST_INSERTION_DEFAULT);
        XTESTS_RUN_CASE(TEST_INSERTION_WITH_WIDTH);
        XTESTS_RUN_CASE(TEST_INSERTION_WITH_FILL_AND_WIDTH);
        XTESTS_RUN_CASE(TEST_INSERTION_FIELD_WIDTH);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}

/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    struct SimpleStream
    {
        std::string     contents;

        SimpleStream&
        write(
            char const*     s
        ,   std::streamsize n
        )
        {
            contents.append(s, static_cast<std::size_t>(n));

            return *this;
        }

        std::string
        str() const
        {
            return contents;
        }
    };

#if 0

    SimpleStream&
    operator <<(
        SimpleStream&       stm
    ,   char const*         s
    )
    {
        std::size_t const   len = ::strlen(s);

        stm.write(s, len);

        return stm;
    }
#endif


    static char const       alphabet[]      =    "abcdefghijklmnopqrstuvwxyz";
    static wchar_t const    alphabet_w[]    =   L"abcdefghijklmnopqrstuvwxyz";


static void TEST_TYPE_EXISTS()
{
    STLSOFT_SUPPRESS_UNUSED(typeid(stlsoft::string_slice<char>));
    STLSOFT_SUPPRESS_UNUSED(typeid(stlsoft::string_slice<wchar_t>));

    TEST_PASSED();
}

static void TEST_CONSTRUCTOR_CALLABLE()
{
    stlsoft::string_slice<char>     slice;
    stlsoft::string_slice<wchar_t>  slice_w;

    STLSOFT_SUPPRESS_UNUSED(slice);
    STLSOFT_SUPPRESS_UNUSED(slice_w);

    TEST_PASSED();
}

static void TEST_CONSTRUCTED_STATE()
{
    stlsoft::string_slice<char>     slice;
    stlsoft::string_slice<wchar_t>  slice_w;

    TEST_INT_EQ(0u, slice.len);
    TEST_PTR_NULL(slice.ptr);
    TEST_INT_EQ(0u, slice_w.len);
    TEST_PTR_NULL(slice_w.ptr);

    TEST_INT_EQ(0u, ::stlsoft::c_str_len_a(slice));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data_a(slice));
    TEST_INT_EQ(0u, ::stlsoft::c_str_len_w(slice_w));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data_w(slice_w));

    TEST_INT_EQ(0u, ::stlsoft::c_str_len(slice));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data(slice));
    TEST_INT_EQ(0u, ::stlsoft::c_str_len(slice_w));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data(slice_w));

    TEST_INT_EQ(0u, ::stlsoft::c_str_len_a(&slice));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data_a(&slice));
    TEST_INT_EQ(0u, ::stlsoft::c_str_len_w(&slice_w));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data_w(&slice_w));

    TEST_INT_EQ(0u, ::stlsoft::c_str_len(&slice));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data(&slice));
    TEST_INT_EQ(0u, ::stlsoft::c_str_len(&slice_w));
    TEST_PTR_NOT_NULL(::stlsoft::c_str_data(&slice_w));
}

static void TEST_CONST_ITERATORS()
{
    {
        stlsoft::string_slice<char> const empty;

        TEST_BOOLEAN_TRUE(empty.cbegin() == empty.begin());
        TEST_BOOLEAN_TRUE(empty.cend() == empty.end());
        TEST_BOOLEAN_TRUE(empty.cbegin() == empty.cend());
    }

    {
        stlsoft::string_slice<char> const slice("abcd");

        TEST_BOOLEAN_TRUE(slice.cbegin() == slice.begin());
        TEST_BOOLEAN_TRUE(slice.cend() == slice.end());
        TEST_CHAR_EQ('a', *slice.cbegin());
        TEST_CHAR_EQ('d', *(slice.cend() - 1));
    }
}

static void TEST_CONSTRUCTED_SUBSLICE()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);

    TEST_INT_EQ(3u, slice.len);
    TEST_PTR_EQ(alphabet, slice.ptr);
    TEST_INT_EQ(3u, slice_w.len);
    TEST_PTR_EQ(alphabet_w, slice_w.ptr);
}

static void TEST_CONSTRUCTED_FROM_C_STRING()
{
    stlsoft::string_slice<char>     slice(alphabet);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w);

    TEST_INT_EQ(26u, slice.len);
    TEST_PTR_EQ(alphabet, slice.ptr);
    TEST_INT_EQ(26u, slice_w.len);
    TEST_PTR_EQ(alphabet_w, slice_w.ptr);
}

static void TEST_COPY_CONSTRUCTION()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(slice);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(slice_w);

    TEST_INT_EQ(3u, slice2.len);
    TEST_PTR_EQ(alphabet, slice2.ptr);
    TEST_INT_EQ(3u, slice2_w.len);
    TEST_PTR_EQ(alphabet_w, slice2_w.ptr);
}

static void TEST_ASSIGNMENT()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<char>     slice2;
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w;

    slice2      =   slice;
    slice2_w    =   slice_w;

    TEST_INT_EQ(3u, slice2.len);
    TEST_PTR_EQ(alphabet, slice2.ptr);
    TEST_INT_EQ(3u, slice2_w.len);
    TEST_PTR_EQ(alphabet_w, slice2_w.ptr);
}

static void TEST_STRING_ACCESS_SHIMS_BY_VALUE()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);

    size_t          len     =   stlsoft::c_str_len(slice);
    char const*     ptr     =   stlsoft::c_str_data(slice);
    size_t          len_w   =   stlsoft::c_str_len(slice_w);
    wchar_t const*  ptr_w   =   stlsoft::c_str_data(slice_w);

    TEST_INT_EQ(3u, len);
    TEST_PTR_EQ(alphabet, ptr);
    TEST_INT_EQ(3u, len_w);
    TEST_PTR_EQ(alphabet_w, ptr_w);
}

static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_VALUE()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);

    size_t          len     =   stlsoft::c_str_len_a(slice);
    char const*     ptr     =   stlsoft::c_str_data_a(slice);
    size_t          len_w   =   stlsoft::c_str_len_w(slice_w);
    wchar_t const*  ptr_w   =   stlsoft::c_str_data_w(slice_w);

    TEST_INT_EQ(3u, len);
    TEST_PTR_EQ(alphabet, ptr);
    TEST_INT_EQ(3u, len_w);
    TEST_PTR_EQ(alphabet_w, ptr_w);
}

static void TEST_STRING_ACCESS_SHIMS_BY_POINTER()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);

    size_t          len     =   stlsoft::c_str_len(&slice);
    char const*     ptr     =   stlsoft::c_str_data(&slice);
    size_t          len_w   =   stlsoft::c_str_len(&slice_w);
    wchar_t const*  ptr_w   =   stlsoft::c_str_data(&slice_w);

    TEST_INT_EQ(3u, len);
    TEST_PTR_EQ(alphabet, ptr);
    TEST_INT_EQ(3u, len_w);
    TEST_PTR_EQ(alphabet_w, ptr_w);
}

static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_BY_POINTER()
{
    stlsoft::string_slice<char>     slice(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice_w(alphabet_w, 3u);

    size_t          len     =   stlsoft::c_str_len_a(&slice);
    char const*     ptr     =   stlsoft::c_str_data_a(&slice);
    size_t          len_w   =   stlsoft::c_str_len_w(&slice_w);
    wchar_t const*  ptr_w   =   stlsoft::c_str_data_w(&slice_w);

    TEST_INT_EQ(3u, len);
    TEST_PTR_EQ(alphabet, ptr);
    TEST_INT_EQ(3u, len_w);
    TEST_PTR_EQ(alphabet_w, ptr_w);
}

static void TEST_STRING_ACCESS_SHIMS_MULTIBYTE_NULL()
{
    stlsoft::string_slice<char> const*      slice   =   NULL;
    stlsoft::string_slice<wchar_t> const*   slice_w =   NULL;

    size_t          len     =   stlsoft::c_str_len_a(slice);
    char const*     ptr     =   stlsoft::c_str_data_a(slice);
    size_t          len_w   =   stlsoft::c_str_len_w(slice_w);
    wchar_t const*  ptr_w   =   stlsoft::c_str_data_w(slice_w);

    TEST_INT_EQ(0u, len);
    TEST_PTR_NOT_NULL(ptr);
    TEST_INT_EQ(0u, len_w);
    TEST_PTR_NOT_NULL(ptr_w);
}

static void TEST_EQUALITY_OPERATOR()
{
    stlsoft::string_slice<char>     slice1(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice1_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(alphabet_w, 3u);

    TEST_BOOLEAN_TRUE(slice1 == slice1);
    TEST_BOOLEAN_TRUE(slice1 == slice2);
    TEST_BOOLEAN_FALSE(slice1 != slice2);
    TEST_BOOLEAN_TRUE(slice1_w == slice1_w);
    TEST_BOOLEAN_TRUE(slice1_w == slice2_w);
    TEST_BOOLEAN_FALSE(slice1_w != slice2_w);
}

static void TEST_LESS_THAN_OPERATOR()
{
    stlsoft::string_slice<char>     slice1(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(alphabet + 1, 3u);
    stlsoft::string_slice<wchar_t>  slice1_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(alphabet_w + 1, 3u);

    TEST_BOOLEAN_TRUE(slice1 < slice2);
    TEST_BOOLEAN_FALSE(slice1 > slice2);
    TEST_BOOLEAN_TRUE(slice1_w < slice2_w);
    TEST_BOOLEAN_FALSE(slice1_w > slice2_w);
}

static void TEST_GREATER_THAN_OPERATOR()
{
    stlsoft::string_slice<char>     slice1(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(alphabet, 4u);
    stlsoft::string_slice<wchar_t>  slice1_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(alphabet_w, 4u);

    TEST_BOOLEAN_TRUE(slice1 < slice2);
    TEST_BOOLEAN_FALSE(slice1 > slice2);
    TEST_BOOLEAN_TRUE(slice1_w < slice2_w);
    TEST_BOOLEAN_FALSE(slice1_w > slice2_w);
}

static void TEST_LESSGREATEREQUAL_OPERATORS_EQUAL()
{
    stlsoft::string_slice<char>     slice1(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(alphabet, 3u);
    stlsoft::string_slice<wchar_t>  slice1_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(alphabet_w, 3u);

    TEST_BOOLEAN_TRUE(slice1 <= slice1);
    TEST_BOOLEAN_TRUE(slice1 >= slice1);
    TEST_BOOLEAN_TRUE(slice1 <= slice2);
    TEST_BOOLEAN_TRUE(slice1 >= slice2);
    TEST_BOOLEAN_TRUE(slice1_w <= slice1_w);
    TEST_BOOLEAN_TRUE(slice1_w >= slice1_w);
    TEST_BOOLEAN_TRUE(slice1_w <= slice2_w);
    TEST_BOOLEAN_TRUE(slice1_w >= slice2_w);
}

static void TEST_LESSGREATEREQUAL_OPERATORS_UNEQUAL()
{
    stlsoft::string_slice<char>     slice1(alphabet, 3u);
    stlsoft::string_slice<char>     slice2(alphabet + 1, 3u);
    stlsoft::string_slice<wchar_t>  slice1_w(alphabet_w, 3u);
    stlsoft::string_slice<wchar_t>  slice2_w(alphabet_w + 1, 3u);

    TEST_BOOLEAN_TRUE(slice1 <= slice2);
    TEST_BOOLEAN_TRUE(slice1_w <= slice2_w);
}

static void TEST_compare_EMPTY()
{
    stlsoft::string_slice<char> const       empty;
    stlsoft::string_slice<char> const       empty2;
    stlsoft::string_slice<char> const       a("a");
    stlsoft::string_slice<wchar_t> const    wempty;
    stlsoft::string_slice<wchar_t> const    wempty2;
    stlsoft::string_slice<wchar_t> const    wa(L"a");

    TEST_INT_EQ(0, empty.compare(empty2));
    TEST_INT_EQ(0, empty.compare(""));
    TEST_INT_LT(0, empty.compare(a));
    TEST_INT_LT(0, empty.compare("a"));
    TEST_INT_GT(0, a.compare(empty));
    TEST_INT_GT(0, a.compare(""));

    TEST_INT_EQ(0, wempty.compare(wempty2));
    TEST_INT_EQ(0, wempty.compare(L""));
    TEST_INT_LT(0, wempty.compare(wa));
    TEST_INT_LT(0, wempty.compare(L"a"));
    TEST_INT_GT(0, wa.compare(wempty));
    TEST_INT_GT(0, wa.compare(L""));
}

static void TEST_compare_EMBEDDED_NUL()
{
    char const      src_x[] = { 'a', '\0', 'x' };
    char const      src_y[] = { 'a', '\0', 'y' };
    char const      src_b[] = { 'b', '\0', 'x' };
    wchar_t const   wsrc_x[] = { L'a', L'\0', L'x' };
    wchar_t const   wsrc_y[] = { L'a', L'\0', L'y' };

    stlsoft::string_slice<char> const       s_ax(src_x, 3);
    stlsoft::string_slice<char> const       s_ay(src_y, 3);
    stlsoft::string_slice<char> const       s_bx(src_b, 3);
    stlsoft::string_slice<char> const       s_ax2(src_x, 3);
    stlsoft::string_slice<wchar_t> const    w_ax(wsrc_x, 3);
    stlsoft::string_slice<wchar_t> const    w_ay(wsrc_y, 3);

    TEST_INT_EQ(3u, s_ax.size());
    TEST_INT_EQ(int('a'), int(s_ax.data()[0]));
    TEST_INT_EQ(0, int(s_ax.data()[1]));
    TEST_INT_EQ(int('x'), int(s_ax.data()[2]));
    TEST_INT_EQ(0, s_ax.compare(s_ax2));
    TEST_INT_LT(0, s_ax.compare("ax"));
    TEST_INT_LT(0, s_ax.compare(s_ay));
    TEST_INT_GT(0, s_bx.compare(s_ax));
    TEST_INT_LT(0, stlsoft::string_slice<char>("a").compare(s_ax));

    TEST_INT_EQ(3u, w_ax.size());
    TEST_INT_EQ(int(L'a'), int(w_ax.data()[0]));
    TEST_INT_EQ(0, int(w_ax.data()[1]));
    TEST_INT_EQ(int(L'x'), int(w_ax.data()[2]));
    TEST_INT_LT(0, w_ax.compare(L"ax"));
    TEST_INT_LT(0, w_ax.compare(w_ay));
}

static void TEST_compare_HIGH_BIT()
{
    unsigned char const below_u[] = { 0x01 };
    unsigned char const above_u[] = { 0xFF };
    char const* const   below = reinterpret_cast<char const*>(below_u);
    char const* const   above = reinterpret_cast<char const*>(above_u);
    stlsoft::string_slice<char> const   lo(below, 1);
    stlsoft::string_slice<char> const   hi(above, 1);

    TEST_INT_LT(0, lo.compare(hi));
    TEST_INT_GT(0, hi.compare(lo));
}

static void TEST_INSERTION_DEFAULT()
{
    stlsoft::string_slice<char> const   s1;
    stlsoft::string_slice<char> const   s2("abc");
    stlsoft::string_slice<char> const   s3("def");

    {
        std::stringstream   ss;

        ss
            << std::left
            << s1
            << s2
            << std::right
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }

    {
        SimpleStream    ss;

        ss
            << s1
            << s2
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }
}

static void TEST_INSERTION_WITH_WIDTH()
{
    stlsoft::string_slice<char> const   s2("abc");
    stlsoft::string_slice<char> const   s3("def");

    {
        std::stringstream ss;

        ss
            << std::setw(2)
            << std::left
            << s2
            << std::right
            << s3
            ;

        TEST_MS_EQ("abcdef", ss.str());
    }
}

static void TEST_INSERTION_WITH_FILL_AND_WIDTH()
{
    stlsoft::string_slice<char> const   s1;
    stlsoft::string_slice<char> const   s2("abc");
    stlsoft::string_slice<char> const   s3("def");

    {
        std::stringstream ss;

        ss
            << std::setfill('_')
            << std::setw(4)
            << s1
            << std::setw(4) << std::left
            << s2
            << std::setw(4) << std::right
            << s3
            ;

        TEST_MS_EQ("____abc__def", ss.str());
    }
}


static void TEST_INSERTION_FIELD_WIDTH()
{
    const std::size_t FIELD_WIDTH = 2000;
#if defined(_MSC_VER) &&\
    _MSC_VER == 1700

    STLSOFT_SUPPRESS_UNUSED(&FIELD_WIDTH);
# define FIELD_WIDTH (2000)
#endif

    stlsoft::string_slice<char> const   s1;
    stlsoft::string_slice<char> const   s2("abc");
    stlsoft::string_slice<char> const   s3("defg");

    std::stringstream   ss;

    ss
        << std::setfill('_')
        << std::setw(FIELD_WIDTH)
        << s1
        << std::setw(FIELD_WIDTH) << std::left
        << s2
        << std::setw(FIELD_WIDTH) << std::right
        << s3
        ;


#if __cplusplus >= 201402L
    std::string expected = ([&s2, &s3, FIELD_WIDTH]() {
#else
    struct Expected
    {
        static
        std::string
        fn(
            stlsoft::string_slice<char> const&  s2
        ,   stlsoft::string_slice<char> const&  s3
        )
#endif

        {
            std::string r;

            r.append(FIELD_WIDTH, '_');

            r.append(s2.data(), s2.size());
            r.append(FIELD_WIDTH - s2.size(), '_');

            r.append(FIELD_WIDTH - s3.size(), '_');
            r.append(s3.data(), s3.size());

            return r;
        }
#if __cplusplus >= 201402L
    })();
#else
    };

    std::string const expected = Expected::fn(s2, s3);
#endif

    TEST_MS_EQ(
        expected
        , ss.str());

#ifdef FIELD_WIDTH
# undef FIELD_WIDTH
#endif
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */

