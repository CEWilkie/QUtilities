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

/**@brief Determines if the given type is a valid publicly deriving class of util::Enum. */
template <typename EnumType, typename = void>
struct is_enum : std::false_type {};



/**@brief Determines if the given type is a valid publicly deriving class of util::Enum. */
template <typename EnumType>
struct is_enum<EnumType, std::void_t<typename EnumType::this_type>>
{
private:
    using enum_base_t = typename EnumType::this_type;

    template <typename>
    struct derives_enum_class : std::false_type {};

    template <typename Impl_EnumType, typename UnderlyingType>
    struct derives_enum_class<Enum<Impl_EnumType, UnderlyingType>> : std::true_type {};

    // template <typename Impl_EnumType, typename = void>
    // struct impl_is_enum : std::false_type {};
    //
    // template <typename Impl_EnumType>
    // struct impl_is_enum<Impl_EnumType, std::void_t<typename Impl_EnumType::this_type>>
    //     : std::bool_constant<detail::derives_enum_class_v<Impl_EnumType> && std::is_convertible_v<Impl_EnumType, typename Impl_EnumType::this_type>>
    // {};

public:
    constexpr static bool value { derives_enum_class<enum_base_t>::value && std::is_convertible_v<EnumType, enum_base_t> };
    using type = std::bool_constant<value>;
};

/**@brief Alias for is_enum<DerivedEnumType>::type. */
template <typename DerivedEnumType>
struct is_enum_t : is_enum<DerivedEnumType>::type {};



/**@brief Alias for is_enum<DerivedEnumType>::value. */
template <typename DerivedEnumType>
constexpr bool is_enum_v { is_enum<DerivedEnumType>::value };

/**@} */

}

#endif //INCLUDE_ENUM_TYPE_TRAITS_H
