/**
 * @file type_name_detail.h
 * @ingroup type_name
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_TYPE_NAME_TYPE_NAME_DETAIL_H
#define INCLUDE_TYPE_NAME_TYPE_NAME_DETAIL_H

#include <string_view>

#if __cplusplus >= 202002L
#include <source_location>
#endif

namespace util::detail
{

template <typename Type>
constexpr std::string_view wrapped_name_of()
{
    #if __cplusplus >= 202002L
        return std::source_location::current().function_name();
    #else
        #if defined( __clang__ ) || defined( __GNUC__ )
            return __PRETTY_FUNCTION__;
        #elif defined( _MSC_VER )
            return __FUNCSIG__;
        #else
            return "";
        #endif
    #endif
}

}

#endif //INCLUDE_TYPE_NAME_TYPE_NAME_DETAIL_H
