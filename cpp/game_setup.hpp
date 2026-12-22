#pragma once
#include "armor.hpp"
#include "base_character.hpp"
#include "weapon.hpp"
#include <memory>
#include <string>
#include <vector>

[[nodiscard]] std::vector<Weapon> CreateWeaponArsenal();
[[nodiscard]] std::vector<Armor> CreateArmorArsenal();

[[nodiscard]] std::shared_ptr<BaseCharacter> CreateCharacterFromConsole(const std::string& playerLabel);
[[nodiscard]] std::shared_ptr<BaseCharacter> CreateRandomBot(const std::string& botName);