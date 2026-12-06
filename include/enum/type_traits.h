/**
 * @file type_traits.h
 * @ingroup enum
 * @brief Involves an is_enum check for type T, determining if it is derived from util::Enum.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_ENUM_TYPE_TRAITS_H
#define INCLUDE_ENUM_TYPE_TRAITS_H

#include "enum/forward.h"

#include <type_traits>

namespace util::type_traits
{

/**
 * @addtogroup enum
 * @{
 */

/**
 * @brief Determines if the given type is a valid deriving class of util::Enum.
 * @tparam DerivedEnumType expected to be a child class of util::Enum
 */
template <typename DerivedEnumType>
struct is_enum
{
private:
    template <typename Derived, typename UnderlyingType>
    static std::true_type query( const Enum<Derived, UnderlyingType>& );

    static std::false_type query( ... );

public:
    using type = decltype( query( std::declval<DerivedEnumType>() ) );
    constexpr static bool value = type::value;
};



/**@brief Alias for is_enum<DerivedEnumType>::type. */
template <typename DerivedEnumType>
struct is_enum_t : is_enum<DerivedEnumType>::type {};



/**@brief Alias for is_enum<DerivedEnumType>::value. */
template <typename DerivedEnumType>
constexpr bool is_enum_v = is_enum<DerivedEnumType>::value;

/**@} */

}

#endif //INCLUDE_ENUM_TYPE_TRAITS_H
