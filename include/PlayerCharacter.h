#ifndef PLAYER_CHARACTER_H
#define PLAYER_CHARACTER_H

#include <string>

using namespace std;

enum CharacterType
{
    WARRIOR = 1,
    MAGE = 2,
    ARCHER = 3
};

class PlayerCharacter
{
private:
    string name;
    CharacterType type;
    int maxHp;
    int currentHp;
    int level;
    int minDamage;
    int maxDamage;

public:
    PlayerCharacter();
    PlayerCharacter(string name, CharacterType type);
    PlayerCharacter(string name, CharacterType type, int maxHp, int currentHp, int level, int minDamage, int maxDamage);

    string getName() const;
    CharacterType getType() const;
    int getMaxHp() const;
    int getCurrentHp() const;
    int getLevel() const;
    int getMinDamage() const;
    int getMaxDamage() const;

    void takeDamage(int damage);
    void heal(int hp);
    void resetHp();
    void levelUpHp();
    void levelUpDamage();
    int rollDamage() const;

    static bool isValidType(int value);
    static string getTypeName(CharacterType type);
};

#endif
