#pragma once
#include "character_class.hpp"
#include <stdexcept>
#include <string>

class NotEnoughMana : public std::runtime_error
{
public:
    NotEnoughMana(const std::string& name, int need, int have)
        : std::runtime_error(name + " не хватает маны (нужно: " + std::to_string(need) + ", есть: " + std::to_string(have) + ")")
        {}
};

class NotEnoughStamina : public std::runtime_error
{
public:
    NotEnoughStamina(const std::string& name, int need, int have)
        : std::runtime_error(name + " не хватает выносливости (нужно: " + std::to_string(need) + ", есть: " + std::to_string(have) + ")")
    {}
};

class InvalidParameter : public std::invalid_argument
{
public:
    InvalidParameter(const std::string& field, int value)
        : std::invalid_argument("Недопустимое значение в параметре(" + field + "): " + std::to_string(value))
    {}

    InvalidParameter(const std::string& field, double value)
        : std::invalid_argument("Недопустимое значение в параметре(" + field + "): " + std::to_string(value))
    {}
};

class CharacterIsDead : public std::logic_error
{
public:
    explicit CharacterIsDead(const std::string& name)
        : std::logic_error(name + " уже мёртв")
    {}
};

class InvalidEquipment : public std::logic_error
{
public:
    InvalidEquipment(const std::string& itemName, CharacterClass c)
        : std::logic_error("Снаряжение " + itemName + " не подходит классу " + ToString(c))
    {}
};