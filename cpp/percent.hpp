#pragma once
#include "concepts.hpp"
#include <stdexcept>

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument("Целое не может быть 0");
    }
    return (static_cast<double>(part) / static_cast<double>(whole)) * 100;
}