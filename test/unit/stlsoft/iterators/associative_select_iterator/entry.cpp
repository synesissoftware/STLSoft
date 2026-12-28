/* /////////////////////////////////////////////////////////////////////////
 * File:    test/unit/stlsoft/iterators/associative_select_iterator/entry.cpp
 *
 * Purpose: Unit tests for `stlsoft::associative_select_iterator`.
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

#include <stlsoft/iterators/associative_select_iterator.hpp>

/* /////////////////////////////////////
 * general includes
 */

/* xTests header files */
#include <xtests/terse-api.h>
#include <xtests/xtests.h>

/* STLSoft header files */
#include <stlsoft/stlsoft.h>

/* Standard C++ header files */
#include <iostream>
#include <map>
#include <sstream>
#include <string>

/* Standard C header files */
#include <ctype.h>
#include <stdlib.h>


/* /////////////////////////////////////////////////////////////////////////
 * forward declarations
 */

namespace {

    static void TEST_map_OF_POINTERS();
    static void TEST_map_OF_VALUES();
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
        XTESTS_RUN_CASE(TEST_map_OF_POINTERS);
        XTESTS_RUN_CASE(TEST_map_OF_VALUES);

        XTESTS_PRINT_RESULTS();

        XTESTS_END_RUNNER_UPDATE_EXITCODE(&retCode);
    }

    return retCode;
}


/* /////////////////////////////////////////////////////////////////////////
 * test function implementations
 */

namespace {

    typedef std::string string_t;

    struct Something
    {
        Something(std::string const& name)
            : name_(name)
        {}
        Something()
            : name_("nothing")
        {}

        friend std::ostream& operator <<(std::ostream& out, Something const& some)
        {
            out << some.name_.c_str();

            return out;
        }

        string_t name_;
    };


static void TEST_map_OF_POINTERS()
{
    typedef std::map<int, Something*> map_ptr;

    typedef stlsoft::associative_select_iterator<
        map_ptr::const_iterator
    ,   stlsoft::select_first<map_ptr::value_type>
    > key_const_iterator;

    typedef stlsoft::associative_select_iterator<
        map_ptr::const_iterator
    ,   stlsoft::select_second_const<map_ptr::value_type>
    > obj_const_iterator;

    typedef stlsoft::associative_select_iterator<
        map_ptr::iterator
    ,   stlsoft::select_second<map_ptr::value_type>
    > obj_iterator;

    map_ptr objects_ptr;

    objects_ptr[0] = new Something("zero");
    objects_ptr[1] = new Something("one");
    objects_ptr[2] = new Something("two");

    std::ostringstream dump;

    key_const_iterator      key(objects_ptr.begin());
    key_const_iterator      last_key(objects_ptr.end());

    for (; key != last_key; ++key)
    {
        dump << *key << ',';
    }
    TEST_MS_EQ("0,1,2,", dump.str().c_str());

    obj_const_iterator      const_obj(objects_ptr.begin());
    obj_const_iterator      last_const_obj(objects_ptr.end());

    dump.str("");
    for (; const_obj != last_const_obj; ++const_obj)
    {
        dump << **const_obj << ',';
    }
    TEST_MS_EQ("zero,one,two,", dump.str().c_str());

    obj_iterator            obj(objects_ptr.begin());
    obj_iterator            last_obj(objects_ptr.end());

    dump.str("");
    for (; obj != last_obj; ++obj)
    {
        (*obj)->name_[0] = char(::toupper((*obj)->name_[0]));
    }
    for (obj = obj_iterator(objects_ptr.begin()); obj != last_obj; ++obj)
    {
        dump << **obj << ',';
    }
    TEST_MS_EQ("Zero,One,Two,", dump.str().c_str());

    for (obj = obj_iterator(objects_ptr.begin()); obj != last_obj; ++obj)
    {
        delete *obj;
    }
}

static void TEST_map_OF_VALUES()
{
    typedef std::map<int, Something> map_obj;

    typedef stlsoft::associative_select_iterator<
        map_obj::const_iterator
    ,   stlsoft::select_first<map_obj::value_type>
    > key_const_iterator;

    typedef stlsoft::associative_select_iterator<
        map_obj::const_iterator
    ,   stlsoft::select_second_const<map_obj::value_type>
    > obj_const_iterator;

    typedef stlsoft::associative_select_iterator<
        map_obj::iterator
    ,   stlsoft::select_second<map_obj::value_type>
    > obj_iterator;

    map_obj objects;

    objects[0] = Something("zero");
    objects[1] = Something("one");
    objects[2] = Something("two");

    std::ostringstream dump;

    key_const_iterator      key(objects.begin());
    key_const_iterator      last_key(objects.end());

    for (; key != last_key; ++key)
    {
        dump << *key << ',';
    }
    TEST_MS_EQ("0,1,2,", dump.str().c_str());

    obj_const_iterator      const_obj(objects.begin());
    obj_const_iterator      last_const_obj(objects.end());

    dump.str("");
    for (; const_obj != last_const_obj; ++const_obj)
    {
        dump << *const_obj << ',';
    }
    TEST_MS_EQ("zero,one,two,", dump.str().c_str());

    obj_iterator            obj(objects.begin());
    obj_iterator            last_obj(objects.end());

    dump.str("");
    for (; obj != last_obj; ++obj)
    {
        (*obj).name_[0] = char(::toupper((*obj).name_[0]));
    }
    for (obj = obj_iterator(objects.begin()); obj != last_obj; ++obj)
    {
        dump << *obj << ',';
    }
    TEST_MS_EQ("Zero,One,Two,", dump.str().c_str());
}
} // anonymous namespace

/* ///////////////////////////// end of file //////////////////////////// */


