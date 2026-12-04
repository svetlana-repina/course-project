#include "damage.hpp"
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>

Damage::Damage()
    : amount(0), type(DamageType::Physical)
{}

Damage::Damage(int amount, DamageType type)
    : amount(amount), type(type)
{
    if (amount < 0)
    {
        throw std::invalid_argument("Количество урона не может быть отрицательным");
    }
}

int Damage::GetAmount() const
{
    return amount;
}

DamageType Damage::GetType() const
{
    return type;
}

Damage& Damage::operator+=(Damage other)
{
    if (type != other.type)
    {
        throw std::invalid_argument("Нельзя складывать урон разных типов");
    }
    amount += other.amount;
    return *this;
}

Damage operator+(Damage left, Damage right)
{
    left += right;
    return left;
}

Damage operator*(Damage damage, double multiplier)
{
    if (multiplier < 0.0)
    {
        throw std::invalid_argument("Множитель урона не может быть отрицательным");
    }
    damage.amount = static_cast<int>(std::round(damage.amount * multiplier));
    return damage;
}

Damage operator*(double multiplier, Damage damage)
{
    return damage * multiplier;
}

namespace
{
    std::string TypeToString(DamageType type)
    {
        switch(type)
        {
            case DamageType::Physical: return "физический";
            case DamageType::Magical: return "магический";
            default: return "?";
        }
    }
}

std::ostream& operator<<(std::ostream& out, const Damage& damage)
{
    return out << damage.amount << " (" << TypeToString(damage.type) << ")";
}