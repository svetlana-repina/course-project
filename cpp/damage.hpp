#pragma once
#include "weapon.hpp"
#include <compare>
#include <iosfwd>

class Damage
{
private:
    int amount;
    DamageType type;
public:
    Damage();
    explicit Damage(int amount, DamageType type = DamageType::Physical);

    [[nodiscard]] int GetAmount() const;
    [[nodiscard]] DamageType GetType() const;

    Damage& operator+=(Damage other);
    friend Damage operator+(Damage left, Damage right);
    friend Damage operator*(Damage damage, double multiplier);
    friend Damage operator*(double multiplier, Damage damage);
    auto operator<=>(const Damage&) const = default;
    friend std::ostream& operator<<(std::ostream&, const Damage&);
};