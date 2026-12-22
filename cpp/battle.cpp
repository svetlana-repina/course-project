#include "battle.hpp"
#include "battle_log.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <utility>

void Battle::InitQueue()
{
    turnQueue.Clear();
    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    if (f1 && f2)
    {
        turnQueue.Add(f1);
        turnQueue.Add(f2);
    }
}

Battle::Battle()
    : turnCount(0),
      chooser1(std::make_unique<ConsoleActionChooser>()),
      chooser2(std::make_unique<ConsoleActionChooser>())
{}
Battle::Battle(std::shared_ptr<BaseCharacter> f1, std::shared_ptr<BaseCharacter> f2)
    : fighter1(f1), 
    fighter2(f2), 
    turnCount(0),
    chooser1(std::make_unique<ConsoleActionChooser>()),
    chooser2(std::make_unique<ConsoleActionChooser>())
{
    if (f1 == nullptr || f2 == nullptr)
    {
        std::cout << "Ошибка! Оба участника должны быть заданы.\n";
        return;
    }
    std::cout << "Начался бой между " << f1->GetName() << " и " << f2->GetName() << "\n";
    InitQueue();
    std::cout << "Первым ходит " << turnQueue.PeekNext()->GetName()
              << " (эффективная ловкость: " << turnQueue.PeekNext()->GetEffectiveAgility() << ")\n";
}

Battle::Battle(std::shared_ptr<BaseCharacter> f1, std::shared_ptr<BaseCharacter> f2, std::unique_ptr<IActionChooser> c1, std::unique_ptr<IActionChooser> c2)
    : fighter1(f1), 
    fighter2(f2), 
    turnCount(0),
    chooser1(std::move(c1)),
    chooser2(std::move(c2))
{
    if (f1 == nullptr || f2 == nullptr)
    {
        std::cout << "Ошибка! Оба участника должны быть заданы.\n";
        return;
    }
    std::cout << "Начался бой между " << f1->GetName() << " и " << f2->GetName() << "\n";
    InitQueue();
    std::cout << "Первым ходит " << turnQueue.PeekNext()->GetName()
              << " (эффективная ловкость: " << turnQueue.PeekNext()->GetEffectiveAgility() << ")\n";
}

Battle::~Battle() noexcept
{}

void Battle::setChoosers(std::unique_ptr<IActionChooser> c1, std::unique_ptr<IActionChooser> c2)
{
    if (c1) chooser1 = std::move(c1);
    if (c2) chooser2 = std::move(c2);
}

std::shared_ptr<BaseCharacter> Battle::getWinner() const
{
    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    if (f1 == nullptr || f2 == nullptr) 
    {
        return nullptr;
    }
    if (!isFinished()) 
    {
        return nullptr;
    }
    bool f1IsAlive = f1->IsAlive();
    bool f2IsAlive = f2->IsAlive();
    if (f1IsAlive == f2IsAlive)
    {
        return nullptr;
    }
    return f1IsAlive ? f1 : f2;
}

bool Battle::isFinished() const
{
    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    if (f1 == nullptr || f2 == nullptr) 
    {
        return true;
    }
    return !f1->IsAlive() || !f2->IsAlive() || turnCount >= maxTurns;
}

int Battle::getTurnCount() const
{
    return turnCount;
}

void Battle::performTurn()
{
    if (isFinished())
    {
        std::cout << "Бой уже завершён\n";
        return;
    }

    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    auto actor = turnQueue.PopNext();
    auto target = (actor == f1) ? f2 : f1;
    IActionChooser* chooser = (actor == f1) ? chooser1.get() : chooser2.get();

    turnCount++;
    std::cout << "\n-------- Ход " << turnCount << " (" << actor->GetName() << ") --------\n";

    while (true)
    {
        const ActionType action = chooser->ChooseAction(*actor);

        try
        {
            switch (action)
            {
                case ActionType::Attack: actor->Attack(*target); break;
                case ActionType::Skill:  actor->UseSkill(*target); break;
                case ActionType::Skip:   actor->SkipTurn(); break;
            }
            break;
        }
        catch (const NotEnoughMana& error)
        {
            if (chooser->IsInteractive())
            {
                std::cout << error.what() << ". Выберите другое действие!\n";
            }
            else
            {
                std::cout << error.what() << ", пропускает ход.\n";
                actor->SkipTurn();
                break;
            }
        }
        catch (const NotEnoughStamina& error)
        {
            if (chooser->IsInteractive())
            {
                std::cout << error.what() << ". Выберите другое действие!\n";
            }
            else
            {
                std::cout << error.what() << ", пропускает ход.\n";
                actor->SkipTurn();
                break;
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "Ошибка: " << error.what() << "\n";
            break;
        }
    }
}

void Battle::Run()
{
    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    if (!f1 || !f2)
    {
        return;
    }

    BattleLog::SetTitle(f1->GetName() + " vs " + f2->GetName());
    BattleLog::Log("Бой начался: " + f1->GetName() + " против " + f2->GetName());

    while (!isFinished())
    {
        std::cout << "\n[Состояние] " << f1->GetName() << ": " << f1->GetHealth() << " HP | "
                  << f2->GetName() << ": " << f2->GetHealth() << " HP\n";
        performTurn();
    }

    std::cout << "\n================ ИТОГ БОЯ ================\n";
    printWinner();
    BattleLog::LogResult(getWinner().get());
    BattleLog::PrintBattleLog();
}

void Battle::printWinner() const
{
    if (!isFinished())
    {
        std::cout << "Бой ещё не закончен\n";
        return;
    }
    auto winner = getWinner();
    if (winner != nullptr)
    {
        int winnerTurns = (turnCount + 1) / 2;
        std::cout << winner->GetName() << " победил за " << winnerTurns
                  << " своих ходов (всего ходов в бою: " << turnCount << ")!\n";
    }
    else if (turnCount >= maxTurns)
    {
        std::cout << "Ничья! Достигнут лимит в " << maxTurns << " ходов.\n";
    }
    else 
    {
        std::cout << "Ничья. Оба бойца пали в бою.\n";
    }
}

void Battle::Describe() const
{
    auto f1 = fighter1.lock();
    auto f2 = fighter2.lock();
    std::cout << "======== Текущее состояние боя (ход " << turnCount << ") ========\n";
    if (f1 != nullptr) 
    {
        std::cout << f1->Describe() << "\n";
    }
    if (f2 != nullptr) 
    {
        std::cout << f2->Describe() << "\n";
    }
    std::cout << "===============================================\n";
}