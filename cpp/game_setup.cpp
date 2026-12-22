#include "game_setup.hpp"
#include "character_class.hpp"
#include "exceptions.hpp"
#include "mage.hpp"
#include "priest.hpp"
#include "rogue.hpp"
#include "warrior.hpp"
#include <iostream>
#include <limits>
#include <random>
#include <utility>

namespace
{
    std::mt19937& GetRng()
    {
        static std::mt19937 gen(std::random_device{}());
        return gen;
    }

    int ReadIntInRange(const std::string& prompt, int minVal, int maxVal)
    {
        while (true)
        {
            std::cout << prompt << " [" << minVal << ".." << maxVal << "]: ";
            int value = 0;
            if (!(std::cin >> value))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Ошибка ввода. Введите целое число.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (value < minVal || value > maxVal)
            {
                std::cout << "Значение должно быть от " << minVal << " до " << maxVal << ".\n";
                continue;
            }
            return value;
        }
    }

    std::string ReadNonEmptyLine(const std::string& prompt)
    {
        while (true)
        {
            std::cout << prompt;
            std::string line;
            std::getline(std::cin, line);
            if (!line.empty())
            {
                return line;
            }
            std::cout << "Строка не может быть пустой.\n";
        }
    }

    std::string ClassesListToString(const std::vector<CharacterClass>& classes)
    {
        std::string result;
        for (std::size_t i = 0; i < classes.size(); ++i)
        {
            result += ToString(classes[i]);
            if (i + 1 < classes.size())
            {
                result += ", ";
            }
        }
        return result;
    }

    std::shared_ptr<BaseCharacter> BuildCharacter(
        CharacterClass heroClass,
        const std::string& name,
        int maxHealth,
        int classStat,
        std::unique_ptr<Weapon> weapon,
        std::unique_ptr<Armor> armor)
    {
        switch (heroClass)
        {
            case CharacterClass::Warrior:
                return std::make_shared<Warrior>(name, maxHealth, std::move(weapon), std::move(armor), classStat);
            case CharacterClass::Mage:
                return std::make_shared<Mage>(name, maxHealth, std::move(weapon), std::move(armor), classStat);
            case CharacterClass::Priest:
                return std::make_shared<Priest>(name, maxHealth, std::move(weapon), std::move(armor), classStat);
            case CharacterClass::Rogue:
                return std::make_shared<Rogue>(name, maxHealth, std::move(weapon), std::move(armor), classStat);
        }
        return nullptr;
    }
}

std::vector<Weapon> CreateWeaponArsenal()
{
    std::vector<Weapon> weapons;
    weapons.emplace_back("Двуручный меч", 18, DamageType::Physical, 100, 0.20, 5.0,
        std::vector<CharacterClass>{ CharacterClass::Warrior });
    weapons.emplace_back("Боевой топор", 15, DamageType::Physical, 100, 0.30, 7.0,
        std::vector<CharacterClass>{ CharacterClass::Warrior });
    weapons.emplace_back("Посох тайной магии", 14, DamageType::Magical, 100, 0.25, 6.0,
        std::vector<CharacterClass>{ CharacterClass::Mage, CharacterClass::Priest });
    weapons.emplace_back("Жезл света", 11, DamageType::Magical, 100, 0.15, 8.0,
        std::vector<CharacterClass>{ CharacterClass::Priest });
    weapons.emplace_back("Парные кинжалы", 9, DamageType::Physical, 100, 0.30, 10.0,
        std::vector<CharacterClass>{ CharacterClass::Rogue });
    weapons.emplace_back("Короткий клинок", 11, DamageType::Physical, 100, 0.20, 7.0,
        std::vector<CharacterClass>{ CharacterClass::Rogue, CharacterClass::Warrior });
    return weapons;
}

std::vector<Armor> CreateArmorArsenal()
{
    std::vector<Armor> armors;
    armors.emplace_back("Латный доспех", 12, 4, 100,
        std::vector<CharacterClass>{ CharacterClass::Warrior });
    armors.emplace_back("Кольчуга", 8, 2, 100,
        std::vector<CharacterClass>{ CharacterClass::Warrior, CharacterClass::Priest });
    armors.emplace_back("Кожаный доспех", 5, 0, 100,
        std::vector<CharacterClass>{ CharacterClass::Rogue, CharacterClass::Warrior });
    armors.emplace_back("Лёгкая роба мага", 3, 0, 100,
        std::vector<CharacterClass>{ CharacterClass::Mage, CharacterClass::Priest });
    armors.emplace_back("Одеяние жреца", 4, 0, 100,
        std::vector<CharacterClass>{ CharacterClass::Priest });
    return armors;
}

std::shared_ptr<BaseCharacter> CreateCharacterFromConsole(const std::string& playerLabel)
{
    std::cout << "\n=== Создание персонажа (" << playerLabel << ") ===\n";
    std::string name = ReadNonEmptyLine("Введите имя персонажа: ");

    std::cout << "\nВыберите класс:\n";
    for (int i = 0; i < 4; ++i)
    {
        auto c = static_cast<CharacterClass>(i);
        const auto& st = GetBaseStats(c);
        std::cout << (i + 1) << ". " << ToString(c)
                  << " (Сила: " << st.strength
                  << ", Ловкость: " << st.agility
                  << ", Защита: " << st.defense
                  << ", Интеллект: " << st.intelligence << ")\n";
    }
    int classChoice = ReadIntInRange("Номер класса", 1, 4);
    auto chosenClass = static_cast<CharacterClass>(classChoice - 1);

    int maxHealth = ReadIntInRange("Введите максимальное здоровье (HP)", 80, 200);

    int classStat = 0;
    switch (chosenClass)
    {
        case CharacterClass::Warrior:
            classStat = ReadIntInRange("Введите начальную ярость воина", 0, 30);
            break;
        case CharacterClass::Mage:
        case CharacterClass::Priest:
            classStat = ReadIntInRange("Введите максимальный запас маны", 20, 100);
            break;
        case CharacterClass::Rogue:
            classStat = ReadIntInRange("Введите урон от яда разбойника", 1, 12);
            break;
    }

    auto weapons = CreateWeaponArsenal();
    std::unique_ptr<Weapon> chosenWeapon;
    while (!chosenWeapon)
    {
        std::cout << "\nДоступный арсенал оружия:\n";
        for (std::size_t i = 0; i < weapons.size(); ++i)
        {
            std::cout << (i + 1) << ". " << weapons[i].GetName()
                      << " | Урон: " << weapons[i].GetDamage()
                      << " (" << weapons[i].DamageTypeToString() << ")"
                      << " | Крит: +" << weapons[i].GetBonusCrit()
                      << " (шанс +" << weapons[i].GetBonusCritChance() << "%)"
                      << " | Классы: " << ClassesListToString(weapons[i].GetAllowedClasses()) << "\n";
        }
        int wIdx = ReadIntInRange("Выберите оружие", 1, static_cast<int>(weapons.size())) - 1;
        if (!weapons[wIdx].IsAllowedFor(chosenClass))
        {
            std::cout << "Ошибка: оружие \"" << weapons[wIdx].GetName()
                      << "\" не подходит классу " << ToString(chosenClass) << "! Выберите другое.\n";
            continue;
        }
        chosenWeapon = std::make_unique<Weapon>(weapons[wIdx]);
    }

    auto armors = CreateArmorArsenal();
    std::unique_ptr<Armor> chosenArmor;
    while (!chosenArmor)
    {
        std::cout << "\nДоступная броня:\n";
        for (std::size_t i = 0; i < armors.size(); ++i)
        {
            std::cout << (i + 1) << ". " << armors[i].GetName()
                      << " | Защита: +" << armors[i].GetDefenseBonus()
                      << " | Штраф ловкости: -" << armors[i].GetAgilityPenalty()
                      << " | Классы: " << ClassesListToString(armors[i].GetAllowedClasses()) << "\n";
        }
        int aIdx = ReadIntInRange("Выберите броню", 1, static_cast<int>(armors.size())) - 1;
        if (!armors[aIdx].IsAllowedFor(chosenClass))
        {
            std::cout << "Ошибка: броня \"" << armors[aIdx].GetName()
                      << "\" не подходит классу " << ToString(chosenClass) << "! Выберите другую.\n";
            continue;
        }
        chosenArmor = std::make_unique<Armor>(armors[aIdx]);
    }

    return BuildCharacter(chosenClass, name, maxHealth, classStat, std::move(chosenWeapon), std::move(chosenArmor));
}

std::shared_ptr<BaseCharacter> CreateRandomBot(const std::string& botName)
{
    auto& rng = GetRng();
    std::uniform_int_distribution<int> classDist(0, 3);
    auto botClass = static_cast<CharacterClass>(classDist(rng));

    std::vector<Weapon> validWeapons;
    for (const auto& w : CreateWeaponArsenal())
    {
        if (w.IsAllowedFor(botClass))
        {
            validWeapons.push_back(w);
        }
    }

    std::vector<Armor> validArmors;
    for (const auto& a : CreateArmorArsenal())
    {
        if (a.IsAllowedFor(botClass))
        {
            validArmors.push_back(a);
        }
    }

    std::uniform_int_distribution<std::size_t> wDist(0, validWeapons.size() - 1);
    std::uniform_int_distribution<std::size_t> aDist(0, validArmors.size() - 1);
    std::uniform_int_distribution<int> hpDist(100, 150);

    int maxHealth = hpDist(rng);
    int classStat = (botClass == CharacterClass::Warrior) ? 15
                  : (botClass == CharacterClass::Rogue)   ? 6
                                                          : 40;

    return BuildCharacter(
        botClass,
        botName,
        maxHealth,
        classStat,
        std::make_unique<Weapon>(validWeapons[wDist(rng)]),
        std::make_unique<Armor>(validArmors[aDist(rng)]));
}