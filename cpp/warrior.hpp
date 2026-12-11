#pragma once
#include "base_character.hpp"

class Warrior final : public BaseCharacter
{
private:
    int rage;
    static constexpr int ragePerAttack = 5;
    static constexpr int maxRage = 100;
    static constexpr int staminaAttackCost = 3;
    static constexpr int staminaSkillCost = 10;
    
public:
    Warrior(const std::string& name, int maxHealth, std::unique_ptr<Weapon> weapon, std::unique_ptr<Armor> armor, int rage);
    ~Warrior() noexcept override;
    
    [[nodiscard]] int Attack(BaseCharacter& target) override;
    [[nodiscard]] std::unique_ptr<BaseCharacter> Clone() const override;
    [[nodiscard]] std::string Describe() const override;
    void UseSkill(BaseCharacter& target) override;
    void SkipTurn() override;
    [[nodiscard]] int GetRage() const;
    [[nodiscard]] std::string GetKind() const;
    [[nodiscard]] CharacterClass GetClass() const override;
};