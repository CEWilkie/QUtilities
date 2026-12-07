/**
 * @file error.h
 * @ingroup error
 * @brief Code documentation is provided through doxygen-format comments.
 * @details @verbinclude LICENSE
 */

#ifndef INCLUDE_ERROR_ERROR_H
#define INCLUDE_ERROR_ERROR_H

#include "enum.h"

namespace util
{

class Error : public Enum<Error, unsigned short>
{
public:
    constexpr explicit Error( value_t _value = no_error )
        : Enum { _value }
    {}

    constexpr bool is_error() const
    {
        return value() == no_error;
    }

    constexpr explicit operator bool() const
    {
        return value() == no_error;
    }

private:
    constexpr static value_t no_error { 0 };
};

}

#endif //INCLUDE_ERROR_ERROR_H
