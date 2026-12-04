#include "armor.hpp"
#include "base_character.hpp"
#include "damage.hpp"
#include "character_class.hpp"
#include "exceptions.hpp"
#include "finder.hpp"
#include "mage.hpp"
#include "percent.hpp"
#include "priest.hpp"
#include "rogue.hpp"
#include "turn_queue.hpp"
#include "warrior.hpp"
#include "weapon.hpp"
#include <iostream>
#include <windows.h>
#include <memory>
#include <vector>

void setConsoleUTF8() 
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

int main() 
{
    setConsoleUTF8();

    std::cout << "\n========= ПЕРЕГРУЗКА ФУНКЦИЙ И МЕТОДОВ: =========\n";
    Fighters fighters;
    fighters.push_back(std::make_unique<Warrior>(
        "Воин", 150,
        std::make_unique<Weapon>("Меч", 15, DamageType::Physical, 100, 0.2, 2.5,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        std::make_unique<Armor>("Тяжёлый доспех", 15, 10, 100,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        10));

    fighters.push_back(std::make_unique<Mage>(
        "Маг", 100,
        std::make_unique<Weapon>("Посох", 12, DamageType::Magical, 100, 0.25, 3.0,
            std::vector<CharacterClass>{ CharacterClass::Mage, CharacterClass::Priest }),
        std::make_unique<Armor>("Лёгкая роба", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Mage, CharacterClass::Priest }),
        35));

    if (const auto* f = Find(fighters, "Маг"))
        std::cout << "Результат вызова Find(fighters, \"Маг\"): " << f->GetName() << "\n";

    if (const auto* f = Find(fighters, 0))
        std::cout << "Результат вызова Find(fighters, 0): " << f->GetName() << "\n";

    if (!Find(fighters, "Паладин"))
        std::cout << "Результат вызова Find(fighters, \"Паладин\"): не найден\n";

    std::cout << "\n========= ПЕРЕГРУЗКА ОПЕРАТОРОВ: =========\n";
    std::cout << "--- Damage (+=, +, *): ---\n";
    Damage base(10, DamageType::Physical );
    Damage bonus(5, DamageType::Physical );
    Damage total = base + bonus;
    Damage crit1 = total * 2.0;
    Damage crit2 = 2.0 * total;

    std::cout << "base + bonus = " << total << "\n";
    std::cout << "total * 2.0  = " << crit1 << "\n";
    std::cout << "2.0 * total  = " << crit2 << "\n";
    std::cout << std::boolalpha;
    std::cout << "base < total: " << (base < total) << "\n";
    std::cout << "base == Damage(10, Physical): "
              << (base == Damage(10, DamageType::Physical)) << "\n";
    std::cout << "base == Damage(10, Magical):  "
              << (base == Damage(10, DamageType::Magical)) << "\n";

    std::cout << "physical += Damage(5, DamageType::Magical): ";
    try
    {
        Damage physical(10, DamageType::Physical);
        physical += Damage(5, DamageType::Magical);
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "Перехвачено: " << error.what() << "\n";
    }

    std::cout << "\n--- Armor (==, <=>): ---\n";
    Armor light("Лёгкая роба", 5, 0, 100, { CharacterClass::Mage, CharacterClass::Priest });
    Armor heavy("Тяжёлый доспех", 15, 10, 100, { CharacterClass::Warrior });

    std::cout << "light < heavy = " << (light < heavy) << "\n";
    std::cout << "light == Armor{Лёгкая роба, 5, ...} = "
              << (light == Armor("Лёгкая роба", 5, 0, 100, { CharacterClass::Mage })) << "\n";

    std::cout << "\n--- Weapon (==, <=>): ---\n";
    Weapon sword("Меч", 15, DamageType::Physical, 100, 0.2, 2.5,
                  { CharacterClass::Warrior });
    Weapon sword2 = sword;
    Weapon staff("Посох", 12, DamageType::Magical, 100, 0.25, 3.0,
                  { CharacterClass::Mage });

    std::cout << "Weapon: sword == sword2 = " << (sword == sword2) << "\n";
    std::cout << "Weapon: sword == staff  = " << (sword == staff) << "\n";

    std::cout << "\n========= ДРУЖЕСТВЕННЫЕ ФУНКЦИИ: =========\n";
    std::cout << "Damage: " << base << "\n";
    std::cout << "Armor:\n" << light << "\n\n";
    std::cout << "Armor:\n" << heavy << "\n\n";
    std::cout << "Weapon:\n" << sword << "\n";
    std::cout << "BaseCharacter: operator<<(std::ostream&, const BaseCharacter&):\n";
    for (const auto& c : fighters)
    {
        std::cout << *c << "\n";
    }

    std::cout << "\n========= ШАБЛОННАЯ ФУНКЦИЯ: =========\n";
    std::cout << "Percent(3, 12)    = " << Percent(3, 12) << " (int)\n";
    std::cout << "Percent(1.5, 6.0) = " << Percent(1.5, 6.0) << " (double)\n";
    //Percent("3", "12"); <- вызов с недопустимым типом

    std::cout << "\n========= ШАБЛОННЫЙ КЛАСС: =========\n";
    TurnQueue<BaseCharacter> queue;
    queue.Add(std::make_unique<Warrior>("Воин1", 150,
        std::make_unique<Weapon>("Меч", 15, DamageType::Physical, 100, 0.2, 2.5,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        std::make_unique<Armor>("Тяжёлый доспех", 15, 10, 100,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        10));
    queue.Add(std::make_unique<Mage>("Маг1", 100,
        std::make_unique<Weapon>("Посох", 12, DamageType::Magical, 100, 0.25, 3.0,
            std::vector<CharacterClass>{ CharacterClass::Mage }),
        std::make_unique<Armor>("Лёгкая роба", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Mage }),
        35));
    queue.Add(std::make_unique<Rogue>("Разбойник1", 110,
        std::make_unique<Weapon>("Кинжал", 7, DamageType::Physical, 100, 0.15, 2.0,
            std::vector<CharacterClass>{ CharacterClass::Rogue }),
        std::make_unique<Armor>("Лёгкая кожа", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Rogue }),
        5));
    queue.Add(std::make_unique<Priest>("Жрец1", 90,
        std::make_unique<Weapon>("Посох", 12, DamageType::Magical, 100, 0.25, 3.0,
            std::vector<CharacterClass>{ CharacterClass::Priest }),
        std::make_unique<Armor>("Лёгкая роба", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Priest }),
        20));

    for (int i = 0; i < 8; ++i)
    {
        BaseCharacter* next = queue.PopNext();
        std::cout << "  Ход " << (i + 1) << ": " << next->GetName()
                  << " (ловкость " << next->GetAgility() << ")\n";
    }

    std::cout << "\n--- Шаблонный метод: ---\n";
    TurnQueue<Warrior> warriors;
    warriors.Add(std::make_unique<Warrior>("Воин2", 120,
        std::make_unique<Weapon>("Меч", 15, DamageType::Physical, 100, 0.2, 2.5,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        std::make_unique<Armor>("Тяжёлый доспех", 15, 10, 100,
            std::vector<CharacterClass>{ CharacterClass::Warrior }),
        10));

    TurnQueue<Mage> mages;
    mages.Add(std::make_unique<Mage>("Маг2", 80,
        std::make_unique<Weapon>("Посох", 12, DamageType::Magical, 100, 0.25, 3.0,
            std::vector<CharacterClass>{ CharacterClass::Mage }),
        std::make_unique<Armor>("Лёгкая роба", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Mage }),
        50));

    TurnQueue<BaseCharacter> all;
    all.AddAllFromQueue(warriors);
    all.AddAllFromQueue(mages);
    std::cout << "Всего в общей очереди: " << all.Size() << " персонажей\n";
}