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
        return m_value == _other.m_value;
    }

    /**@brief Assert internal value is not equal across both Enums */
    constexpr bool operator!=( derived_t _other ) const
    {
        return !( *this == _other );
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
#define QUTIL_OPEN_ENUM( _NAME, _UNDERLYING_TYPE ) \
    struct _NAME##_t : util::Enum<_NAME##_t, std::conditional_t<std::is_void_v<_UNDERLYING_TYPE>, util::default_enum_t, _UNDERLYING_TYPE>> \
    { \
        constexpr explicit _NAME##_t( value_t _value ) : Enum { _value } {}



/**@brief Closes the enum struct and creates a namespace definition. */
#define QUTIL_CLOSE_ENUM( _NAME ) \
    }; \
    namespace _NAME { using enum_t = _NAME##_t; }



/**@brief Creates a standard enum struct, with constexpr constructor and namespace definition. */
#define QUTIL_ENUM( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_OPEN_ENUM( _NAME, _UNDERLYING_TYPE ) \
    QUTIL_CLOSE_ENUM( _NAME )

/**@} */

#endif //INCLUDE_ENUM_ENUM_H
