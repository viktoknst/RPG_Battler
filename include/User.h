#ifndef USER_H
#define USER_H

#include "PlayerCharacter.h"
#include "Item.h"
#include <string>
#include <vector>

using namespace std;

class User
{
private:
    string username;
    string password;
    int totalXp;
    int availableXp;
    int battlesPlayed;
    int battlesWon;
    vector<PlayerCharacter> characters;
    vector<ItemType> items;

public:
    User();
    User(string username, string password);
    User(string username, string password, int totalXp, int availableXp, int battlesPlayed, int battlesWon);

    string getUsername() const;
    string getPassword() const;
    int getTotalXp() const;
    int getAvailableXp() const;
    int getBattlesPlayed() const;
    int getBattlesWon() const;
    double getWinRate() const;

    vector<PlayerCharacter>& getCharacters();
    vector<ItemType>& getItems();
    const vector<PlayerCharacter>& getCharacters() const;
    const vector<ItemType>& getItems() const;

    bool checkPassword(string password) const;
    void addCharacter(PlayerCharacter character);
    void addItem(ItemType item);
    bool removeItemByIndex(int index);
    bool hasItem(ItemType type) const;
    bool removeFirstItem(ItemType type);
    void addXp(int xp);
    bool spendXp(int xp);
    void addBattle(bool won);
};

#endif
