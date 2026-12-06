/**
 * @file forward.h
 * @ingroup enum
 * @brief Forward declaration of the util::Enum type.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_ENUM_FORWARD_H
#define INCLUDE_ENUM_FORWARD_H

namespace util
{

/**@brief The default underlying type used to store the Enum's value. */
using default_enum_t = int;



/**
 * @brief Enum is used to provide type-safety for constexpr values within namespaces.
 * @ingroup enum
 *
 * The internal value must be an integral type, used for constexpr boolean evaluation and bitwise operations.
 * The deriving class name is passed as a template parameter for type safety within operations.
 *
 * @tparam Derived the immediate deriving class of Enum
 * @tparam UnderlyingType the underlying integral type of which Enum holds a value
 */
template <typename Derived, typename UnderlyingType>
class Enum;

}

#endif //INCLUDE_ENUM_FORWARD_H
