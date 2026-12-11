#pragma once
#include "base_character.hpp"
#include <algorithm>
#include <concepts>
#include <memory>
#include <utility>
#include <vector>

template <typename T>
requires(std::derived_from<T, BaseCharacter> || std::same_as<T, BaseCharacter>)
class TurnQueue
{
private:
     std::vector<std::unique_ptr<T>> fighters;

public:
    void Add(std::unique_ptr<T> fighter)
    {
        if (!fighter)
        {
            return;
        }

        fighters.push_back(std::move(fighter));
        std::sort(fighters.begin(), fighters.end(),
        [](const auto& a, const auto& b)
        {
            return a->GetAgility() > b->GetAgility();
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

    [[nodiscard]] T* PeekNext() const
    {
        return fighters.empty() ? nullptr : fighters.front().get();
    }

    T* PopNext()
    {
        if (fighters.empty())
        {
            return nullptr;
        }
        auto next = std::move(fighters.front());
        fighters.erase(fighters.begin());
        T* fighter = next.get();
        fighters.push_back(std::move(next));
        return fighter;
    }

    void RemoveDead()
    {
        std::erase_if(fighters, 
            [](const auto& f)
            {
                return !f || !f->IsAlive();
            });
    }

    [[nodiscard]] std::unique_ptr<T> PopUnique()
    {
        if (fighters.empty()) 
        {
            return nullptr;
        }
        auto next = std::move(fighters.front());
        fighters.erase(fighters.begin());
        return next;
    }

    template <typename U>
    requires(std::derived_from<U, BaseCharacter> || std::same_as<U, BaseCharacter>) && std::convertible_to<std::unique_ptr<U>, std::unique_ptr<T>>
    void AddAllFromQueue(TurnQueue<U>& other)
    {
        while(!other.IsEmpty())
        {
            Add(other.PopUnique());
        }
    }
};