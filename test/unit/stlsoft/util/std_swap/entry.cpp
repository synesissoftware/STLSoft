/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/util/std_swap/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::std_swap`.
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

#include <stlsoft/util/std_swap.hpp>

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
 * test types
 */

struct simple_struct_without_swap_method_t
{
    explicit simple_struct_without_swap_method_t(int v)
        : value(v)
    {}

    int value;
};

struct simple_struct_with_swap_method_t
{
    typedef simple_struct_with_swap_method_t    class_type;

    explicit simple_struct_with_swap_method_t(int v)
        : value(v)
    {}

    int value;

    void swap(class_type& rhs)
    {
        int t = rhs.value;

        rhs.value = this->value;
        this->value = t;
    }
};

struct simple_struct_with_nonmember_swap_function_t
{
    explicit simple_struct_with_nonmember_swap_function_t(int v)
        : value(v)
    {}

    int value;
};

inline
void
swap(
    simple_struct_with_nonmember_swap_function_t& lhs
,   simple_struct_with_nonmember_swap_function_t& rhs
)
{
    simple_struct_with_nonmember_swap_function_t t = rhs;

    rhs = lhs;
    lhs = t;
}

struct simple_struct_with_nonmember_swap_function_in_std_namespace_t
{
    explicit simple_struct_with_nonmember_swap_function_in_std_namespace_t(int v)
        : value(v)
    {}

    int value;
};

namespace std
{
    inline
    void
    swap(
        simple_struct_with_nonmember_swap_function_in_std_namespace_t& lhs
    ,   simple_struct_with_nonmember_swap_function_in_std_namespace_t& rhs
    )
    {
        simple_struct_with_nonmember_swap_function_in_std_namespace_t t = rhs;

        rhs = lhs;
        lhs = t;
    }
} /* namespace std */


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_std_swap_int();
    static void TEST_std_swap_std_string();
    static void TEST_std_swap_WITHOUT_SWAP_METHOD();
    static void TEST_std_swap_WITH_NONMEMBER_SWAP();
    static void TEST_std_swap_WITH_NONMEMBER_SWAP_IN_std();
    static void TEST_std_swap_WITH_SWAP_METHOD();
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
        XTESTS_RUN_CASE(TEST_std_swap_int);
        XTESTS_RUN_CASE(TEST_std_swap_std_string);
        XTESTS_RUN_CASE(TEST_std_swap_WITHOUT_SWAP_METHOD);
        XTESTS_RUN_CASE(TEST_std_swap_WITH_NONMEMBER_SWAP);
        XTESTS_RUN_CASE(TEST_std_swap_WITH_NONMEMBER_SWAP_IN_std);
        XTESTS_RUN_CASE(TEST_std_swap_WITH_SWAP_METHOD);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

static void TEST_std_swap_int()
{
    int one = 1;
    int two = 2;

    stlsoft::std_swap(one, two);

    TEST_INT_EQ(2, one);
    TEST_INT_EQ(1, two);
}

static void TEST_std_swap_std_string()
{
    std::string one = "1";
    std::string two = "2";

    stlsoft::std_swap(one, two);

    TEST_MS_EQ("2", one);
    TEST_MS_EQ("1", two);
}

static void TEST_std_swap_WITHOUT_SWAP_METHOD()
{
    simple_struct_without_swap_method_t one(1);
    simple_struct_without_swap_method_t two(2);

    TEST_INT_EQ(1, one.value);
    TEST_INT_EQ(2, two.value);

    stlsoft::std_swap(one, two);

    TEST_INT_EQ(2, one.value);
    TEST_INT_EQ(1, two.value);
}

static void TEST_std_swap_WITH_NONMEMBER_SWAP()
{
    simple_struct_with_nonmember_swap_function_t one(1);
    simple_struct_with_nonmember_swap_function_t two(2);

    TEST_INT_EQ(1, one.value);
    TEST_INT_EQ(2, two.value);

    stlsoft::std_swap(one, two);

    TEST_INT_EQ(2, one.value);
    TEST_INT_EQ(1, two.value);
}

static void TEST_std_swap_WITH_NONMEMBER_SWAP_IN_std()
{
    simple_struct_with_nonmember_swap_function_in_std_namespace_t one(1);
    simple_struct_with_nonmember_swap_function_in_std_namespace_t two(2);

    TEST_INT_EQ(1, one.value);
    TEST_INT_EQ(2, two.value);

    stlsoft::std_swap(one, two);

    TEST_INT_EQ(2, one.value);
    TEST_INT_EQ(1, two.value);
}

static void TEST_std_swap_WITH_SWAP_METHOD()
{
    simple_struct_with_swap_method_t one(1);
    simple_struct_with_swap_method_t two(2);

    TEST_INT_EQ(1, one.value);
    TEST_INT_EQ(2, two.value);

    one.swap(two);

    TEST_INT_EQ(2, one.value);
    TEST_INT_EQ(1, two.value);

    stlsoft::std_swap(one, two);

    TEST_INT_EQ(1, one.value);
    TEST_INT_EQ(2, two.value);
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */

