/**
 * @file type_name.h
 * @ingroup type_name
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_TYPE_NAME_TYPE_NAME_H
#define INCLUDE_TYPE_NAME_TYPE_NAME_H

#include "type_name/type_name_detail.h"

#include <string_view>
#include <string>

namespace util
{

/**
 * @addtogroup type_name
 *@{
 */

/**@brief If true, name_of is expected to return a valid string representation of the template parameter type. */
constexpr bool is_name_of_supported { !detail::wrapped_name_of<void>().empty() };



/**@brief Returns the string representation of the provided template parameter Type, or otherwise an empty string. */
template <typename Type>
constexpr std::string_view name_of()
{
    constexpr std::string_view wrapped_void_name { detail::wrapped_name_of<void>() };
    constexpr std::string_view void_name { "void" };

    if constexpr ( is_name_of_supported )
    {
        constexpr size_t prefix_length { wrapped_void_name.find( void_name ) };
        constexpr size_t suffix_length { wrapped_void_name.length() - prefix_length - void_name.length() };

        constexpr std::string_view wrapped_name { detail::wrapped_name_of<Type>() };
        return wrapped_name.substr( prefix_length, wrapped_name.length() - prefix_length - suffix_length );
    }
    else
    {
        return "";
    }
}



/**@brief Returns the results of name_of<Type> for each provided Type within a tuple. */
template <typename... Types>
constexpr auto names_of()
{
    if constexpr ( sizeof...( Types ) > 0 )
    {
        return std::make_tuple( name_of<Types>()... );
    }
    else
    {
        return std::tuple{};
    }
}

/**@} */

}

#endif //INCLUDE_TYPE_NAME_TYPE_NAME_H
