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
    using namespace util::type_traits;

    TEST_CASE( "is_enum with valid enum" )
    {
        class ValidEnum : public util::Enum<ValidEnum>
        {
            constexpr explicit ValidEnum( value_t _value ) : Enum { _value } {}
        };

        CHECK( is_enum_v<ValidEnum> );
    }

    TEST_CASE( "is_enum with invalid private inheritance enum" )
    {
        class ValidEnum : private util::Enum<ValidEnum>
        {
            constexpr explicit ValidEnum( value_t _value ) : Enum { _value } {}
        };

        CHECK_FALSE( is_enum_v<ValidEnum> );
    }

    TEST_CASE( "is_enum with invalid enum" )
    {
        class InvalidEnum
        {
            constexpr explicit InvalidEnum( int _value ) {}
        };

        CHECK_FALSE( is_enum_v<InvalidEnum> );
    }
}