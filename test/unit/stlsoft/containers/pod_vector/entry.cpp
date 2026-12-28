/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/containers/pod_vector/entry.cpp
 *
 * Purpose: Unit-tests for `stlsoft::pod_vector`
 *
 * Created: 1st December 2008
 * Updated: 28th December 2026
 *
 * ////////////////////////////////////////////////////////////////////// */


/* /////////////////////////////////////////////////////////////////////////
 * test component header file include(s)
 */

#include <stlsoft/containers/pod_vector.hpp>
// #include <stlsoft/container/pod_vector.hpp>


/* /////////////////////////////////////////////////////////////////////////
 * includes
 */

/* xTests header files */
#include <xtests/xtests.h>
#include <xtests/terse-api.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <numeric>
#include <stdexcept>
#include <string>
#include <vector> // for `std::begin()`, `std::end()`

/* Standard C header files */
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_DEFAULT_CTOR();
    static void TEST_CTOR_SIZE();
    static void TEST_CTOR_SIZE_AND_VALUE();
    static void TEST_CTOR_BEGIN_END();
    static void TEST_COPY_CTOR();
    static void TEST_COPY_ASSIGN();

    static void TEST_ASSIGN();
    static void TEST_at_IN_RANGE();
    static void TEST_at_OUT_OF_RANGE();
    static void TEST_CLEAR();
    static void TEST_ERASE();
    static void TEST_FRONT_AND_BACK();
    static void TEST_INSERT();
    static void TEST_pop_back();
    static void TEST_push_back();
    static void TEST_RESERVE();
    static void TEST_RESIZE();
    static void TEST_SUBSCRIPT_OPERATOR();
    static void TEST_SWAP();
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

    if (XTESTS_START_RUNNER("test.unit.stlsoft.containers.pod_vector", verbosity))
    {
        XTESTS_RUN_CASE(TEST_DEFAULT_CTOR);
        XTESTS_RUN_CASE(TEST_CTOR_SIZE);
        XTESTS_RUN_CASE(TEST_CTOR_SIZE_AND_VALUE);
        XTESTS_RUN_CASE(TEST_CTOR_BEGIN_END);
        XTESTS_RUN_CASE(TEST_COPY_CTOR);
        XTESTS_RUN_CASE(TEST_COPY_ASSIGN);

        XTESTS_RUN_CASE(TEST_ASSIGN);
        XTESTS_RUN_CASE(TEST_at_IN_RANGE);
        XTESTS_RUN_CASE_THAT_THROWS(TEST_at_OUT_OF_RANGE, std::out_of_range);
        XTESTS_RUN_CASE(TEST_CLEAR);
        XTESTS_RUN_CASE(TEST_ERASE);
        XTESTS_RUN_CASE(TEST_FRONT_AND_BACK);
        XTESTS_RUN_CASE(TEST_INSERT);
        XTESTS_RUN_CASE(TEST_pop_back);
        XTESTS_RUN_CASE(TEST_push_back);
        XTESTS_RUN_CASE(TEST_RESERVE);
        XTESTS_RUN_CASE(TEST_RESIZE);
        XTESTS_RUN_CASE(TEST_SUBSCRIPT_OPERATOR);
        XTESTS_RUN_CASE(TEST_SWAP);
        XTESTS_RUN_CASE(TEST_CONST_ITERATORS);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef stlsoft::pod_vector<int>    int_vector_t;

static void TEST_DEFAULT_CTOR()
{
    int_vector_t        v;
    int_vector_t const& cv = v;

    TEST_INT_EQ(0u, v.size());
    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, std::accumulate(cv.begin(), cv.end(), 0));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_INT_EQ(0, std::accumulate(v.rbegin(), v.rend(), 0));
    TEST_INT_EQ(0, std::accumulate(cv.rbegin(), cv.rend(), 0));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
    TEST_INT_GE(v.size(), v.capacity());
}

static void TEST_CONST_ITERATORS()
{
    int_vector_t        empty;
    int_vector_t const& cempty = empty;

    TEST_BOOLEAN_TRUE(cempty.cbegin() == cempty.begin());
    TEST_BOOLEAN_TRUE(cempty.cend() == cempty.end());
    TEST_BOOLEAN_TRUE(cempty.cbegin() == cempty.cend());
    TEST_INT_EQ(0, std::accumulate(cempty.cbegin(), cempty.cend(), 0));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_BOOLEAN_TRUE(cempty.crbegin() == cempty.rbegin());
    TEST_BOOLEAN_TRUE(cempty.crend() == cempty.rend());
    TEST_BOOLEAN_TRUE(cempty.crbegin() == cempty.crend());
    TEST_INT_EQ(0, std::accumulate(cempty.crbegin(), cempty.crend(), 0));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */

    int const           ints[] = { 1, 2, 3 };
    int_vector_t        v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));
    int_vector_t const& cv = v;

    TEST_BOOLEAN_TRUE(cv.cbegin() == cv.begin());
    TEST_BOOLEAN_TRUE(cv.cend() == cv.end());
    TEST_INT_EQ(1, *cv.cbegin());
    TEST_INT_EQ(3, *(cv.cend() - 1));
    TEST_INT_EQ(6, std::accumulate(cv.cbegin(), cv.cend(), 0));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_BOOLEAN_TRUE(cv.crbegin() == cv.rbegin());
    TEST_BOOLEAN_TRUE(cv.crend() == cv.rend());
    TEST_INT_EQ(3, *cv.crbegin());
    TEST_INT_EQ(6, std::accumulate(cv.crbegin(), cv.crend(), 0));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
}

static void TEST_CTOR_SIZE()
{
    int_vector_t        v(10);
    int_vector_t const& cv = v;

    TEST_INT_EQ(10u, v.size());
    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, std::accumulate(cv.begin(), cv.end(), 0));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_INT_EQ(0, std::accumulate(v.rbegin(), v.rend(), 0));
    TEST_INT_EQ(0, std::accumulate(cv.rbegin(), cv.rend(), 0));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
    TEST_INT_GE(v.size(), v.capacity());
}

static void TEST_CTOR_SIZE_AND_VALUE()
{
    int_vector_t        v(10, -1);
    int_vector_t const& cv = v;

    TEST_INT_EQ(10u, v.size());
    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(-10, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(-10, std::accumulate(cv.begin(), cv.end(), 0));
#ifdef STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT
    TEST_INT_EQ(-10, std::accumulate(v.rbegin(), v.rend(), 0));
    TEST_INT_EQ(-10, std::accumulate(cv.rbegin(), cv.rend(), 0));
#endif /* STLSOFT_LF_BIDIRECTIONAL_ITERATOR_SUPPORT */
    TEST_INT_GE(v.size(), v.capacity());
}

static void TEST_CTOR_BEGIN_END()
{
    int const           ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4 };
    int_vector_t const  v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));

    TEST_INT_EQ(9u, v.size());
    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_GE(v.size(), v.capacity());
}

static void TEST_COPY_CTOR()
{
    int_vector_t    v1(10, -1);
    int_vector_t    v2(v1);

    TEST_INT_EQ(10u, v2.size());
    TEST_BOOLEAN_FALSE(v2.empty());
    TEST_INT_EQ(-10, std::accumulate(v2.begin(), v2.end(), 0));
    TEST_INT_GE(v2.size(), v2.capacity());
}

static void TEST_COPY_ASSIGN()
{
    int_vector_t    v1(10, -1);
    int_vector_t    v2;

    v2 = v1;

    TEST_INT_EQ(10u, v2.size());
    TEST_BOOLEAN_FALSE(v2.empty());
    TEST_INT_EQ(-10, std::accumulate(v2.begin(), v2.end(), 0));
    TEST_INT_GE(v2.size(), v2.capacity());
}

static void TEST_ASSIGN()
{
    int const ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4, 5 };

    int_vector_t v;

    v.assign(0, -1);

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0u, v.size());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));

    v.assign(7, -1);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(7u, v.size());
    TEST_INT_EQ(-7, std::accumulate(v.begin(), v.end(), 0));

#if __cplusplus >= 201103L

    v.assign(std::begin(ints), std::end(ints));
#else

    v.assign(&ints[0], &ints[0] + STLSOFT_NUM_ELEMENTS(ints));
#endif

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(10u, v.size());
    TEST_INT_EQ(5, std::accumulate(v.begin(), v.end(), 0));
}

static void TEST_at_IN_RANGE()
{
    int const           ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4 };
    int_vector_t        v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));
    int_vector_t const& cv = v;

    TEST_INT_EQ(9u, v.size());

    TEST_INT_EQ(-4, v.at(0));
    TEST_INT_EQ(-2, v.at(2));
    TEST_INT_EQ( 0, v.at(4));
    TEST_INT_EQ(+2, v.at(6));
    TEST_INT_EQ(+4, v.at(8));

    TEST_INT_EQ(-4, cv.at(0));
    TEST_INT_EQ(-2, cv.at(2));
    TEST_INT_EQ( 0, cv.at(4));
    TEST_INT_EQ(+2, cv.at(6));
    TEST_INT_EQ(+4, cv.at(8));
}

static void TEST_at_OUT_OF_RANGE()
{
    int const           ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4 };
    int_vector_t const  v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));

    TEST_INT_EQ(9u, v.size());

    v.at(9);

    TEST_FAIL("should not get here");
}

static void TEST_CLEAR()
{
    int_vector_t v(10, -1);

    v.clear();

    TEST_INT_EQ(0u, v.size());
    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_GE(v.size(), v.capacity());
}

static void TEST_ERASE()
{
    int const ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4, 5 };


    // { -4, -3, -2, -1, 0, 1, 2, 3, 4, 5 }

#if __cplusplus >= 201103L

    int_vector_t v(std::begin(ints), std::end(ints));
#else

    int_vector_t v(&ints[0], &ints[0] + STLSOFT_NUM_ELEMENTS(ints));
#endif

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(10u, v.size());
    TEST_INT_EQ(5, std::accumulate(v.begin(), v.end(), 0));


    // { -4, -3, -2, -1, 0, 1, 2, 3, 5 }

    v.erase(v.begin() + 8);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(9u, v.size());
    TEST_INT_EQ(+1, std::accumulate(v.begin(), v.end(), 0));


    // { -4, 0, 1, 2, 3, 5 }

    v.erase(v.begin() + 1, v.begin() + 4);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(6u, v.size());
    TEST_INT_EQ(+7, std::accumulate(v.begin(), v.end(), 0));


    // { -4, 0, 1, 2, 3, 5 }

    v.erase(v.end(), v.end());

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(6u, v.size());
    TEST_INT_EQ(+7, std::accumulate(v.begin(), v.end(), 0));


    // { -4, 0, 1, 2, 3 }

    v.erase(v.begin() + 5, v.end());

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(5u, v.size());
    TEST_INT_EQ(+2, std::accumulate(v.begin(), v.end(), 0));


    // { 1, 2, 3 }

    v.erase(v.begin(), v.begin() + 2);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(3u, v.size());
    TEST_INT_EQ(+6, std::accumulate(v.begin(), v.end(), 0));


    // { }

    v.erase(v.begin(), v.end());

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0u, v.size());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));
}

static void TEST_FRONT_AND_BACK()
{
    int const           ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4 };
    int_vector_t        v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));
    int_vector_t const& cv = v;

    TEST_INT_EQ(9u, v.size());

    TEST_INT_EQ(-4, v.front());
    TEST_INT_EQ(+4, v.back());

    TEST_INT_EQ(-4, cv.front());
    TEST_INT_EQ(+4, cv.back());
}

static void TEST_INSERT()
{
    int const ints_neg8_to_neg5[] = { -8, -7, -6, -5 };
    int const ints_neg3_to_neg1[] = { -3, -2, -1 };


    // { }

    int_vector_t    v;

    TEST_INT_EQ(0u, v.size());
    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));


    // { 1 }

    v.insert(v.end(), 1);

    TEST_INT_EQ(1u, v.size());
    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(1, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(1, v[0]);


    // { 1, 2 }

    v.insert(v.end(), 2);

    TEST_INT_EQ(2u, v.size());
    TEST_INT_EQ(3, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(1, v[0]);
    TEST_INT_EQ(2, v[1]);


    // { 0, 1, 2 }

    v.insert(v.begin(), 0);

    TEST_INT_EQ(3u, v.size());
    TEST_INT_EQ(3, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[0]);
    TEST_INT_EQ(1, v[1]);
    TEST_INT_EQ(2, v[2]);


    // { -8, -7, -6, -5, 0, 1, 2 }

#if __cplusplus >= 201103L

    v.insert(v.begin(), std::begin(ints_neg8_to_neg5), std::end(ints_neg8_to_neg5));
#else

    v.insert(v.begin(), &ints_neg8_to_neg5[0], &ints_neg8_to_neg5[0] + STLSOFT_NUM_ELEMENTS(ints_neg8_to_neg5));
#endif


    TEST_INT_EQ(7u, v.size());
    TEST_INT_EQ(-23, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[4]);
    TEST_INT_EQ(1, v[5]);
    TEST_INT_EQ(2, v[6]);


    // { -8, -7, -6, -5, -4, 0, 1, 2 }

    v.insert(v.begin() + 4, -4);

    TEST_INT_EQ(8u, v.size());
    TEST_INT_EQ(-27, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[5]);
    TEST_INT_EQ(1, v[6]);
    TEST_INT_EQ(2, v[7]);


    // { -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2 }

#if __cplusplus >= 201103L

    v.insert(v.begin() + 5, std::begin(ints_neg3_to_neg1), std::end(ints_neg3_to_neg1));
#else

    v.insert(v.begin() + 5, &ints_neg3_to_neg1[0], &ints_neg3_to_neg1[0] + STLSOFT_NUM_ELEMENTS(ints_neg3_to_neg1));
#endif


    TEST_INT_EQ(11u, v.size());
    TEST_INT_EQ(-33, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[8]);
    TEST_INT_EQ(1, v[9]);
    TEST_INT_EQ(2, v[10]);


    // { -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 4 }

    v.insert(v.begin() + 11, 1, 4);

    TEST_INT_EQ(12u, v.size());
    TEST_INT_EQ(-29, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[8]);
    TEST_INT_EQ(1, v[9]);
    TEST_INT_EQ(2, v[10]);


    // { -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 3, 3, 4 }

    v.insert(v.begin() + 11, 4, 3);

    TEST_INT_EQ(16u, v.size());
    TEST_INT_EQ(-17, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(0, v[8]);
    TEST_INT_EQ(1, v[9]);
    TEST_INT_EQ(2, v[10]);
    TEST_INT_EQ(3, v[11]);
    TEST_INT_EQ(3, v[12]);
    TEST_INT_EQ(3, v[13]);
    TEST_INT_EQ(3, v[14]);
    TEST_INT_EQ(4, v[15]);
}

static void TEST_pop_back()
{
    int_vector_t v(10, 1);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(10u, v.size());
    TEST_INT_EQ(10, std::accumulate(v.begin(), v.end(), 0));

    v.pop_back();

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(9u, v.size());
    TEST_INT_EQ(9, std::accumulate(v.begin(), v.end(), 0));

    v.pop_back();
    v.pop_back();
    v.pop_back();
    v.pop_back();
    v.pop_back();
    v.pop_back();
    v.pop_back();
    v.pop_back();

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(1u, v.size());
    TEST_INT_EQ(1, std::accumulate(v.begin(), v.end(), 0));

    v.pop_back();

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0u, v.size());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));
}

static void TEST_push_back()
{
    int_vector_t v;

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0u, v.size());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));

    v.push_back(1);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(1u, v.size());
    TEST_INT_EQ(1, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(1, v[0]);

    v.push_back(2);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(2u, v.size());
    TEST_INT_EQ(3, std::accumulate(v.begin(), v.end(), 0));
    TEST_INT_EQ(1, v[0]);
    TEST_INT_EQ(2, v[1]);
}

static void TEST_RESERVE()
{
    int_vector_t v;

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_GE(0u, v.capacity());
    TEST_INT_LE(1024u, v.capacity());

    v.reserve(250);

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_GE(250u, v.capacity());
}

static void TEST_RESIZE()
{
    int_vector_t v;

    TEST_BOOLEAN_TRUE(v.empty());
    TEST_INT_EQ(0u, v.size());
    TEST_INT_GE(0u, v.capacity());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));

    v.resize(10);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(10u, v.size());
    TEST_INT_GE(10u, v.capacity());
    TEST_INT_EQ(0, std::accumulate(v.begin(), v.end(), 0));

    v.resize(12, 2);

    TEST_BOOLEAN_FALSE(v.empty());
    TEST_INT_EQ(12u, v.size());
    TEST_INT_GE(12u, v.capacity());
    TEST_INT_EQ(4, std::accumulate(v.begin(), v.end(), 0));
}

static void TEST_SUBSCRIPT_OPERATOR()
{
    int const           ints[] = { -4, -3, -2, -1, 0, 1, 2, 3, 4 };
    int_vector_t        v(ints, ints + STLSOFT_NUM_ELEMENTS(ints));
    int_vector_t const& cv = v;

    TEST_INT_EQ(9u, v.size());

    TEST_INT_EQ(-4, v[0]);
    TEST_INT_EQ(-2, v[2]);
    TEST_INT_EQ( 0, v[4]);
    TEST_INT_EQ(+2, v[6]);
    TEST_INT_EQ(+4, v[8]);

    TEST_INT_EQ(-4, cv[0]);
    TEST_INT_EQ(-2, cv[2]);
    TEST_INT_EQ( 0, cv[4]);
    TEST_INT_EQ(+2, cv[6]);
    TEST_INT_EQ(+4, cv[8]);
}

static void TEST_SWAP()
{
    int_vector_t    v1(10, -1);
    int_vector_t    v2;

    v1.swap(v2);

    TEST_INT_EQ(0u, v1.size());
    TEST_BOOLEAN_TRUE(v1.empty());
    TEST_INT_EQ(0, std::accumulate(v1.begin(), v1.end(), 0));

    TEST_INT_EQ(10u, v2.size());
    TEST_BOOLEAN_FALSE(v2.empty());
    TEST_INT_EQ(-10, std::accumulate(v2.begin(), v2.end(), 0));
}
} // anonymous namespace


/* ///////////////////////////// end of file //////////////////////////// */

