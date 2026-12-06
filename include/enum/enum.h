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

private:
    value_t m_value;
};

}

#endif //INCLUDE_ENUM_ENUM_H
