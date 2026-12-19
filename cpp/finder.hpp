#pragma once
#include "base_character.hpp"
#include "weapon.hpp"
#include <cstddef>
#include <memory>
#include <string_view>
#include <vector>
#include <span>

using Fighters = std::vector<std::unique_ptr<BaseCharacter>>;

[[nodiscard]] const BaseCharacter* Find(const Fighters& fighter, std::string_view name);
[[nodiscard]] const BaseCharacter* Find(const Fighters& fighter, std::size_t index);
void PrintWeaponsForClass(std::span<const Weapon> arsenal, CharacterClass heroClass);