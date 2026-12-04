#include "finder.hpp"

const BaseCharacter* Find(const Fighters& fighter, std::string_view name)
{
    for (const auto& c : fighter)
    {
        if (c && c->GetName() == name) 
        {
            return c.get();
        }
    }
    return nullptr;
}

const BaseCharacter* Find(const Fighters& fighter, std::size_t index)
{
    return index < fighter.size() ? fighter[index].get() : nullptr;
}