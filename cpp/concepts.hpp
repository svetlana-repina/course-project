#pragma once
#include "character_class.hpp"
#include <concepts>
#include <string>
#include <vector>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;