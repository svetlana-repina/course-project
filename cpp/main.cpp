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
#include "battle.hpp"
#include "battle_log.hpp"

#include <iostream>
#include <windows.h>
#include <memory>
#include <algorithm>
#include <array>
#include <iterator>
#include <list>
#include <ranges>
#include <span>

void setConsoleUTF8() 
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

int main() 
{
    setConsoleUTF8();
    std::cout << std::boolalpha;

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

    fighters.push_back(std::make_unique<Rogue>(
        "Разбойник", 110,
        std::make_unique<Weapon>("Кинжал", 7, DamageType::Physical, 100, 0.15, 2.0,
            std::vector<CharacterClass>{ CharacterClass::Rogue }),
        std::make_unique<Armor>("Лёгкая кожа", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Rogue }),
        5));

    fighters.push_back(std::make_unique<Priest>(
        "Жрец", 90,
        std::make_unique<Weapon>("Посох света", 10, DamageType::Magical, 100, 0.20, 2.5,
            std::vector<CharacterClass>{ CharacterClass::Priest }),
        std::make_unique<Armor>("Одеяние жреца", 5, 0, 100,
            std::vector<CharacterClass>{ CharacterClass::Priest }),
        25));

    std::vector<Weapon> arsenal;
    arsenal.emplace_back("Двуручный меч", 18, DamageType::Physical, 100, 0.2, 2.5,
        std::vector<CharacterClass>{ CharacterClass::Warrior });
    arsenal.emplace_back("Парные клинки", 9, DamageType::Physical, 100, 0.2, 3.0,
        std::vector<CharacterClass>{ CharacterClass::Rogue });
    arsenal.emplace_back("Посох тайной магии", 14, DamageType::Magical, 100, 0.25, 3.0,
        std::vector<CharacterClass>{ CharacterClass::Mage, CharacterClass::Priest });

    std::cout << "\n========= АЛГОРИТМ СОРТИРОВКИ И ПОИСКА =========\n";
    if (const auto* found = Find(fighters, "Маг"))
    {
        std::cout << "Поиск бойца через std::ranges::find_if: " << found->GetName() << "\n";
    }
    std::cout << "Оружие, подходящее магам, из всего арсенала:\n";
    PrintWeaponsForClass(arsenal, CharacterClass::Mage);
    std::cout << "Оружие, подходящее магам, из первых двух предметов арсенала:\n";
    PrintWeaponsForClass(std::span{ arsenal }.first(2), CharacterClass::Mage);

    std::cout << "\n--- min_element, max_element, any_of ---\n";
    auto minHp = std::ranges::min_element(fighters, {}, &BaseCharacter::GetHealth);
    auto maxHp = std::ranges::max_element(fighters, {}, &BaseCharacter::GetHealth);
    std::cout << "Минимальное HP: " << (*minHp)->GetName() << " (" << (*minHp)->GetHealth() << ")\n";
    std::cout << "Максимальное HP: " << (*maxHp)->GetName() << " (" << (*maxHp)->GetHealth() << ")\n";

    bool hasAgile = std::ranges::any_of(fighters, [](const auto& f) { return f->GetAgility() >= 15; });
    std::cout << "Есть боец с ловкостью >= 15: " << hasAgile << "\n";

    std::cout << "\n--- sort (по возрастанию здоровья) ---\n";
    std::ranges::sort(fighters, [](const auto& a, const auto& b)
    {
        return a->GetHealth() < b->GetHealth();
    });
    std::cout << "После сортировки по HP первый: " << fighters.front()->GetName() << "\n";

    std::cout << "\n--- copy, copy_if, remove_if + erase ---\n";
    std::vector<const BaseCharacter*> allRefs;
    std::ranges::transform(fighters, std::back_inserter(allRefs), [](const auto& f) { return f.get(); });

    std::vector<const BaseCharacter*> copiedRefs;
    std::ranges::copy(allRefs, std::back_inserter(copiedRefs));

    std::vector<const BaseCharacter*> tanksOnly;
    std::ranges::copy_if(allRefs, std::back_inserter(tanksOnly), [](const BaseCharacter* f)
    {
        return f->GetHealth() >= 110;
    });
    std::cout << "Бойцов с HP >= 110 (copy_if): " << tanksOnly.size() << "\n";

    auto removed = std::ranges::remove_if(copiedRefs, [](const BaseCharacter* f)
    {
        return f->GetHealth() < 100;
    });
    copiedRefs.erase(removed.begin(), removed.end());
    std::cout << "Осталось после remove_if + erase (HP >= 100): " << copiedRefs.size() << "\n";

    std::cout << "\n--- std::views::filter + std::views::transform ---\n";
    std::cout << "Имена бойцов с HP > 95 (views::filter | views::transform): ";
    auto healthyNames = fighters
        | std::views::filter([](const auto& f) { return f->GetHealth() > 95; })
        | std::views::transform([](const auto& f) { return f->GetName(); });
    for (const auto& name : healthyNames)
    {
        std::cout << name << "; ";
    }
    std::cout << "\n";

    std::cout << "\n========= ЗАХВАТ ПЕРЕМЕННЫХ ПО ЗНАЧЕНИЮ И ПО ССЫЛКЕ =========\n";
    int hpLimit = 100;
    auto countByVal = [hpLimit](const auto& f) { return f->GetHealth() > hpLimit; };
    auto countByRef = [&hpLimit](const auto& f) { return f->GetHealth() > hpLimit; };
    hpLimit = 120;
    std::cout << "Захват [hpLimit=100] (по значению): " << std::ranges::count_if(fighters, countByVal) << "\n";
    std::cout << "Захват [&hpLimit->120] (по ссылке): " << std::ranges::count_if(fighters, countByRef) << "\n";

    std::cout << "\n========= ЛЯМБДА С ПАРАМЕТРОМ AUTO =========\n";
    auto printContainer = [](const auto& container)
    {
        for (const auto& item : container)
        {
            std::cout << item << " ";
        }
        std::cout << "\n";
    };
    std::vector<int> hpValues;
    std::ranges::transform(fighters, std::back_inserter(hpValues), [](const auto& f) { return f->GetHealth(); });
    std::list<std::string> tags{ "Дуэль", "1 на 1", "C++20" };
    std::erase(tags, "1 на 1");
    std::cout << "Обобщённая лямбда (HP): ";
    printContainer(hpValues);
    std::cout << "Обобщённая лямбда (теги): ";
    printContainer(tags);

    std::cout << "\n========= STD::FUNCTION + STD::VARIANT И STD::VISIT =========\n";
    BattleLog::SetTitle("Бой Воина и Мага");
    auto hero1 = fighters[3]->Clone();
    auto hero2 = fighters[1]->Clone();
    std::shared_ptr<BaseCharacter> p1 = std::move(hero1);
    std::shared_ptr<BaseCharacter> p2 = std::move(hero2);

    Battle battle(p1, p2,
        std::make_unique<RandomActionChooser>(),
        std::make_unique<RandomActionChooser>());

    std::cout << "Задаём тактику бота через лямбду в std::function: сначала агрессивная (навык):\n";
    battle.setBotTactic([](const BaseCharacter&) { return ActionType::Skill; });
    battle.performTurn();
    battle.performTurn();

    std::cout << "Меняем тактику бота другой лямбдой: осторожная (обычная атака):\n";
    battle.setBotTactic([](const BaseCharacter&) { return ActionType::Attack; });
    battle.performTurn();
    battle.performTurn();

    std::cout << "Ранний ход (<= 5, захват [this]): " << battle.IsEarlyTurn(5) << "\n";
    BattleLog::PrintBattleLog();
}