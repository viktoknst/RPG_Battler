#include "../include/User.h"

User::User()
{
    username = "";
    password = "";
    totalXp = 0;
    availableXp = 0;
    battlesPlayed = 0;
    battlesWon = 0;
}

User::User(string username, string password)
{
    this->username = username;
    this->password = password;
    totalXp = 0;
    availableXp = 0;
    battlesPlayed = 0;
    battlesWon = 0;
}

User::User(string username, string password, int totalXp, int availableXp, int battlesPlayed, int battlesWon)
{
    this->username = username;
    this->password = password;
    this->totalXp = totalXp;
    this->availableXp = availableXp;
    this->battlesPlayed = battlesPlayed;
    this->battlesWon = battlesWon;
}

string User::getUsername() const
{
    return username;
}

string User::getPassword() const
{
    return password;
}

int User::getTotalXp() const
{
    return totalXp;
}

int User::getAvailableXp() const
{
    return availableXp;
}

int User::getBattlesPlayed() const
{
    return battlesPlayed;
}

int User::getBattlesWon() const
{
    return battlesWon;
}

double User::getWinRate() const
{
    if (battlesPlayed == 0)
    {
        return 0;
    }
    return (double)battlesWon * 100.0 / battlesPlayed;
}

vector<PlayerCharacter>& User::getCharacters()
{
    return characters;
}

vector<ItemType>& User::getItems()
{
    return items;
}

const vector<PlayerCharacter>& User::getCharacters() const
{
    return characters;
}

const vector<ItemType>& User::getItems() const
{
    return items;
}

bool User::checkPassword(string password) const
{
    return this->password == password;
}

void User::addCharacter(PlayerCharacter character)
{
    characters.push_back(character);
}

void User::addItem(ItemType item)
{
    items.push_back(item);
}

bool User::removeItemByIndex(int index)
{
    if (index < 0 || index >= (int)items.size())
    {
        return false;
    }

    items.erase(items.begin() + index);
    return true;
}

bool User::hasItem(ItemType type) const
{
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i] == type)
        {
            return true;
        }
    }
    return false;
}

bool User::removeFirstItem(ItemType type)
{
    for (int i = 0; i < (int)items.size(); i++)
    {
        if (items[i] == type)
        {
            items.erase(items.begin() + i);
            return true;
        }
    }
    return false;
}

void User::addXp(int xp)
{
    totalXp += xp;
    availableXp += xp;
}

bool User::spendXp(int xp)
{
    if (availableXp < xp)
    {
        return false;
    }

    availableXp -= xp;
    return true;
}

void User::addBattle(bool won)
{
    battlesPlayed++;
    if (won)
    {
        battlesWon++;
    }
}
