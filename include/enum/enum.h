/**
 * @file enum.h
 * @ingroup enum
 * @brief Definition of the util::Enum class and its methods.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_ENUM_ENUM_H
#define INCLUDE_ENUM_ENUM_H

#include "enum/forward.h"

#include <type_traits>

namespace util
{

template <typename Derived, typename UnderlyingType = default_enum_t>
class Enum
{
public:
    static_assert( std::is_integral_v<UnderlyingType>, "Enum UnderlyingType must be an integral type" );

    using this_type = Enum<Derived, UnderlyingType>;

    using value_t = UnderlyingType;
    using derived_t = Derived;

    constexpr explicit Enum( value_t _value )
        : m_value { _value }
    {}

    /**@brief Assert internal value is equal across both Enums */
    constexpr bool operator==( derived_t _other ) const
    {
        return value() == _other.value();
    }

    /**@brief Assert internal value is not equal across both Enums */
    constexpr bool operator!=( derived_t _other ) const
    {
        return !( *this == _other );
    }

    /**@brief Bitwise NOT operation with the internal values of this and _other. */
    constexpr derived_t operator~() const
    {
        return derived_t{ ~m_value };
    }

    /**@brief Bitwise OR operation with the internal values of this and _other. */
    constexpr derived_t operator|( const derived_t _other ) const
    {
        return derived_t{ m_value | _other.m_value };
    }

    /**@brief Bitwise AND operation with the internal values of this and _other. */
    constexpr derived_t operator&( const derived_t _other ) const
    {
        return derived_t{ m_value & _other.m_value };
    }

    /**@brief Bitwise XOR operation with the internal values of this and _other. */
    constexpr derived_t operator^( const derived_t _other ) const
    {
        return derived_t{ m_value ^ _other.m_value };
    }

    /**@brief Returns the internal stored value. */
    constexpr value_t value() const
    {
        return m_value;
    }

    /**@brief Returns the internal stored value. */
    constexpr explicit operator value_t()
    {
        return m_value;
    }

private:
    value_t m_value;
};

}



/**
 * @addtogroup enum
 * @{
 */

/**@brief Opens the enum struct and creates a constexpr constructor definition. */
#define QUTIL_OPEN_ENUM_CLASS( _NAME, _UNDERLYING_TYPE ) \
    class _NAME##_t : public util::Enum<_NAME##_t, std::conditional_t<std::is_void_v<_UNDERLYING_TYPE>, util::default_enum_t, _UNDERLYING_TYPE>> \
    { \
    public: \
        constexpr explicit _NAME##_t( value_t _value ) : Enum { _value } {}



/**@brief Closes the enum struct. */
#define QUTIL_CLOSE_ENUM_CLASS( _NAME ) \
    };



/**@brief Creates a standard enum struct with just a constexpr constructor and no further methods. */
#define QUTIL_DEFINE_ENUM_CLASS( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_OPEN_ENUM_CLASS( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_CLOSE_ENUM_CLASS( _NAME )



/**@brief Creates a namespace definition with an internal type alias for the enum. */
#define QUTIL_DEFINE_ENUM_NAMESPACE( _NAME ) \
    namespace _NAME { using enum_t = _NAME##_t; }



/**@brief Creates a standard enum struct, with constexpr constructor and namespace definition. */
#define QUTIL_DEFINE_ENUM( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_DEFINE_ENUM_CLASS( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_DEFINE_ENUM_NAMESPACE( _NAME )

/**@} */

#endif //INCLUDE_ENUM_ENUM_H
