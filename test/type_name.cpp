/**
 * @file type_name.h
 * @ingroup type_name
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#include "doctest/doctest.h"
#include "type_name.h"

#include <cinttypes>

#define IF_SUPPORTED \
if constexpr ( !util::is_name_of_supported ) \
{ \
    return; \
} \

class MyClass;

TEST_SUITE( "type_name" )
{
    TEST_CASE( "void is void" )
    {
        IF_SUPPORTED;
        CHECK( util::name_of<void>() == "void" );
    }

    TEST_CASE( "basic typenames are retrieved" )
    {
        IF_SUPPORTED;
        CHECK( util::name_of<bool>() == "bool" );
        CHECK( util::name_of<int>() == "int" );
        CHECK( util::name_of<char>() == "char" );
    }

    TEST_CASE( "type aliases are expanded" )
    {
        IF_SUPPORTED;
        CHECK( util::name_of<unsigned>() == "unsigned int" );
        CHECK( util::name_of<std::string_view>() == "std::basic_string_view<char>" );
    }

    TEST_CASE( "custom classes are retrieved" )
    {
        IF_SUPPORTED;

        CHECK( util::name_of<MyClass>() == "MyClass" );
    }

    TEST_CASE( "multiple type names are turned into a comma-separated list" )
    {
        IF_SUPPORTED;

        const auto [ int_name, char_name ] { util::names_of<int, char>() };
        CHECK( int_name == "int" );
        CHECK( char_name == "char" );
    }
}