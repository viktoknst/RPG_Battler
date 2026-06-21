#ifndef GAME_H
#define GAME_H

#include "User.h"
#include <vector>
#include <string>

using namespace std;

class Game
{
private:
    vector<User> users;
    int loggedUserIndex;
    string dataFile;

    int findUserIndex(string username) const;
    bool isValidName(string value) const;
    int readInt(int minValue, int maxValue) const;
    void save();
    void printCharacterTypes() const;
    void printItemTypes() const;
    void printCharacters(const User& user) const;
    void printItems(const User& user) const;
    void printLine() const;
    void printTitle(string title) const;
    int chooseCharacterIndex(User& user) const;
    int chooseItemIndex(User& user) const;

    void registerUser();
    void login();
    void logout();
    void profileMenu();
    void buyMenu();
    void buyCharacter();
    void buyItem();
    void levelUpCharacter();
    void showRanking();
    void startBattle();

    void performAttack(User& attackerUser, PlayerCharacter& attacker, bool& attackerBlade, bool& attackerMirror, User& defenderUser, PlayerCharacter& defender, bool& defenderBlade, bool& defenderMirror);
    bool useBattleItem(User& user, PlayerCharacter& character, bool& bladeActive, bool& ownMirror, User& opponentUser, bool& opponentMirror);
    bool askYesNo(string text) const;

public:
    Game();
    void run();
};

#endif
