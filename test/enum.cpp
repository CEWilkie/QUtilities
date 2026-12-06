/**
 * @file type_traits.h
 * @ingroup type_traits
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#include "doctest/doctest.h"
#include "enum.h"

#include <limits>

TEST_SUITE( "Extensible Enums" )
{
    using namespace util;


    TEST_CASE( "is_enum with valid enum" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, int );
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

    TEST_CASE( "boolean equivalence for signed integer type" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, int );
        using underlying_type = valid_enum_t::value_t;

        CHECK( valid_enum_t{ 0 } == valid_enum_t{ 0 } );

        const auto max_value { std::numeric_limits<underlying_type>::max() };
        CHECK( valid_enum_t{ max_value } == valid_enum_t{ max_value } );

        const auto min_value { std::numeric_limits<underlying_type>::min() };
        CHECK( valid_enum_t{ min_value } == valid_enum_t{ min_value } );
    }

    TEST_CASE( "boolean inequivalence for signed integer type" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, int );

        using underlying_type = valid_enum_t::value_t;
        const auto max_value { std::numeric_limits<underlying_type>::max() };
        const auto min_value { std::numeric_limits<underlying_type>::min() };

        CHECK( valid_enum_t{ min_value } != valid_enum_t{ max_value } );
        CHECK( valid_enum_t{ max_value } != valid_enum_t{ min_value } );
    }

    TEST_CASE( "bool equivalence for unsigned integer type" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, unsigned );
        using underlying_type = valid_enum_t::value_t;

        CHECK( valid_enum_t{ 0 } == valid_enum_t{ 0 } );

        const auto max_value { std::numeric_limits<underlying_type>::max() };
        CHECK( valid_enum_t{ max_value } == valid_enum_t{ max_value } );

        const auto min_value { std::numeric_limits<underlying_type>::min() };
        CHECK( valid_enum_t{ min_value } == valid_enum_t{ min_value } );
    }

    TEST_CASE( "boolean inequivalence for unsigned integer type" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, unsigned );

        using underlying_type = valid_enum_t::value_t;
        const auto max_value { std::numeric_limits<underlying_type>::max() };
        const auto min_value { std::numeric_limits<underlying_type>::min() };

        CHECK( valid_enum_t{ min_value } != valid_enum_t{ max_value } );
        CHECK( valid_enum_t{ max_value } != valid_enum_t{ min_value } );
    }

    TEST_CASE( "value retrieval" )
    {
        QUTIL_DEFINE_ENUM_CLASS( valid_enum, void );

        using underlying_type = valid_enum_t::value_t;
        const underlying_type original_value { 50 };

        CHECK( valid_enum_t{ original_value }.value() == original_value );
        CHECK( static_cast<underlying_type>( valid_enum_t{ original_value } ) == original_value );
    }
}