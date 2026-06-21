#include "../include/PlayerCharacter.h"
#include <cstdlib>

PlayerCharacter::PlayerCharacter()
{
    name = "";
    type = WARRIOR;
    maxHp = 20;
    currentHp = 20;
    level = 1;
    minDamage = 1;
    maxDamage = 8;
}

PlayerCharacter::PlayerCharacter(string name, CharacterType type)
{
    this->name = name;
    this->type = type;
    level = 1;
    minDamage = 1;

    if (type == WARRIOR)
    {
        maxHp = 20;
        maxDamage = 8;
    }
    else if (type == MAGE)
    {
        maxHp = 12;
        maxDamage = 12;
    }
    else
    {
        maxHp = 15;
        maxDamage = 8;
    }

    currentHp = maxHp;
}

PlayerCharacter::PlayerCharacter(string name, CharacterType type, int maxHp, int currentHp, int level, int minDamage, int maxDamage)
{
    this->name = name;
    this->type = type;
    this->maxHp = maxHp;
    this->currentHp = currentHp;
    this->level = level;
    this->minDamage = minDamage;
    this->maxDamage = maxDamage;
}

string PlayerCharacter::getName() const
{
    return name;
}

CharacterType PlayerCharacter::getType() const
{
    return type;
}

int PlayerCharacter::getMaxHp() const
{
    return maxHp;
}

int PlayerCharacter::getCurrentHp() const
{
    return currentHp;
}

int PlayerCharacter::getLevel() const
{
    return level;
}

int PlayerCharacter::getMinDamage() const
{
    return minDamage;
}

int PlayerCharacter::getMaxDamage() const
{
    return maxDamage;
}

void PlayerCharacter::takeDamage(int damage)
{
    currentHp -= damage;
    if (currentHp < 0)
    {
        currentHp = 0;
    }
}

void PlayerCharacter::heal(int hp)
{
    currentHp += hp;
    if (currentHp > maxHp)
    {
        currentHp = maxHp;
    }
}

void PlayerCharacter::resetHp()
{
    currentHp = maxHp;
}

void PlayerCharacter::levelUpHp()
{
    level++;
    maxHp += 2;
    currentHp = maxHp;
}

void PlayerCharacter::levelUpDamage()
{
    level++;
    maxDamage++;
}

int PlayerCharacter::rollDamage() const
{
    return minDamage + rand() % (maxDamage - minDamage + 1);
}

bool PlayerCharacter::isValidType(int value)
{
    return value >= 1 && value <= 3;
}

string PlayerCharacter::getTypeName(CharacterType type)
{
    if (type == WARRIOR)
    {
        return "Warrior";
    }
    if (type == MAGE)
    {
        return "Mage";
    }
    return "Archer";
}
