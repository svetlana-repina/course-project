#pragma once
#include "base_character.hpp"
#include <concepts>
#include <list>
#include <memory>

template <typename T>
requires(std::derived_from<T, BaseCharacter> || std::same_as<T, BaseCharacter>)
class TurnQueue
{
private:
    std::list<std::weak_ptr<T>> fighters;

public:
    void Add(std::weak_ptr<T> fighter)
    {
        if (fighter.expired())
        {
            return;
        }

        fighters.push_back(fighter);
        fighters.sort([](const auto& a, const auto& b)
        {
            auto pa = a.lock();
            auto pb = b.lock();
            if (!pa || !pb)
            {
                return false;
            }
            return pa->GetEffectiveAgility() > pb->GetEffectiveAgility();
        });
    }

    [[nodiscard]] bool IsEmpty() const
    {
        return fighters.empty();
    }

    [[nodiscard]] std::size_t Size() const
    {
        return fighters.size();
    }

    [[nodiscard]] std::shared_ptr<T> PeekNext() const
    {
        return fighters.empty() ? nullptr : fighters.front().lock();
    }

    std::shared_ptr<T> PopNext()
    {
        if (fighters.empty())
        {
            return nullptr;
        }
        auto next = fighters.front();
        fighters.pop_front();
        fighters.push_back(next);
        return next.lock();
    }

    void RemoveDead()
    {
        std::erase_if(fighters,
            [](const auto& f)
            {
                auto pf = f.lock();
                return !pf || !pf->IsAlive();
            });
    }

    void Clear()
    {
        fighters.clear();
    }
};