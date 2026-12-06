/**
 * @file type_traits.h
 * @ingroup type_traits
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#include "doctest/doctest.h"
#include "enum.h"

TEST_SUITE( "Extensible Enums" )
{
    using namespace util;

    QUTIL_ENUM( valid_enum, void );

    TEST_CASE( "is_enum with valid enum" )
    {
        CHECK( type_traits::is_enum_v<valid_enum_t> );
    }

    TEST_CASE( "is_enum with invalid private inheritance enum" )
    {
        class InvalidEnum : private util::Enum<InvalidEnum>
        {
            constexpr explicit InvalidEnum( value_t _value ) : Enum { _value } {}
        };

        CHECK_FALSE( type_traits::is_enum_v<InvalidEnum> );
    }

    TEST_CASE( "is_enum with invalid enum" )
    {
        class InvalidEnum
        {
            constexpr explicit InvalidEnum( int _value ) {}
        };

        CHECK_FALSE( type_traits::is_enum_v<InvalidEnum> );
    }
}