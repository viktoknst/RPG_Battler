#include "../include/Game.h"
#include "../include/DataStore.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <iomanip>

using namespace std;

bool betterUser(const User& a, const User& b)
{
    if (a.getBattlesWon() != b.getBattlesWon())
    {
        return a.getBattlesWon() > b.getBattlesWon();
    }
    if (a.getTotalXp() != b.getTotalXp())
    {
        return a.getTotalXp() > b.getTotalXp();
    }
    return a.getWinRate() > b.getWinRate();
}

Game::Game()
{
    loggedUserIndex = -1;
    dataFile = "data/users.txt";
    DataStore::loadUsers(users, dataFile);
}

void Game::run()
{
    int choice;

    do
    {
        printTitle("RPG Battler");
        if (loggedUserIndex == -1)
        {
            cout << "1. Register profile" << endl;
            cout << "2. Login" << endl;
            cout << "3. View ranking" << endl;
            cout << "0. Exit" << endl;
            choice = readInt(0, 3);

            if (choice == 1)
            {
                registerUser();
            }
            else if (choice == 2)
            {
                login();
            }
            else if (choice == 3)
            {
                showRanking();
            }
        }
        else
        {
            cout << "Logged as: " << users[loggedUserIndex].getUsername() << endl;
            cout << "Available XP: " << users[loggedUserIndex].getAvailableXp() << endl;
            printLine();
            cout << "1. Profile" << endl;
            cout << "2. Start battle" << endl;
            cout << "3. Shop" << endl;
            cout << "4. View ranking" << endl;
            cout << "5. Logout" << endl;
            cout << "0. Exit" << endl;
            choice = readInt(0, 5);

            if (choice == 1)
            {
                profileMenu();
            }
            else if (choice == 2)
            {
                startBattle();
            }
            else if (choice == 3)
            {
                buyMenu();
            }
            else if (choice == 4)
            {
                showRanking();
            }
            else if (choice == 5)
            {
                logout();
            }
        }
    }
    while (choice != 0);

    save();
}

int Game::findUserIndex(string username) const
{
    for (int i = 0; i < (int)users.size(); i++)
    {
        if (users[i].getUsername() == username)
        {
            return i;
        }
    }
    return -1;
}

bool Game::isValidName(string value) const
{
    if (value.length() == 0)
    {
        return false;
    }

    for (int i = 0; i < (int)value.length(); i++)
    {
        if (value[i] == ' ' || value[i] == '\t')
        {
            return false;
        }
    }
    return true;
}

int Game::readInt(int minValue, int maxValue) const
{
    int value;
    while (true)
    {
        cout << "> ";
        cin >> value;
        if (!cin.fail() && value >= minValue && value <= maxValue)
        {
            return value;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Try again." << endl;
    }
}

void Game::save()
{
    DataStore::saveUsers(users, dataFile);
}

void Game::printLine() const
{
    cout << "----------------------------------------" << endl;
}

void Game::printTitle(string title) const
{
    cout << endl;
    printLine();
    cout << title << endl;
    printLine();
}

void Game::printCharacterTypes() const
{
    cout << "1. Warrior  | HP 20 | damage 1-8  | blocks 1-4 damage" << endl;
    cout << "2. Mage     | HP 12 | damage 1-12 | can use 12 - damage" << endl;
    cout << "3. Archer   | HP 15 | damage 1-8  | can double 1-4 damage" << endl;
}

void Game::printItemTypes() const
{
    cout << "1. Healing Potion | 30 XP  | heals 5-10 HP" << endl;
    cout << "2. Blade          | 50 XP  | doubles next attack" << endl;
    cout << "3. Mirror         | 80 XP  | blocks next enemy special" << endl;
    cout << "4. Ray            | 90 XP  | removes Mirror immediately" << endl;
    cout << "5. Shield         | 100 XP | blocks attack damage" << endl;
}

void Game::printCharacters(const User& user) const
{
    const vector<PlayerCharacter>& characters = user.getCharacters();
    if (characters.size() == 0)
    {
        cout << "No characters." << endl;
        return;
    }

    for (int i = 0; i < (int)characters.size(); i++)
    {
        cout << i + 1 << ". " << characters[i].getName()
             << " | " << PlayerCharacter::getTypeName(characters[i].getType())
             << " | Level " << characters[i].getLevel()
             << " | HP " << characters[i].getCurrentHp() << "/" << characters[i].getMaxHp()
             << " | Damage " << characters[i].getMinDamage() << "-" << characters[i].getMaxDamage() << endl;
    }
}

void Game::printItems(const User& user) const
{
    const vector<ItemType>& items = user.getItems();
    if (items.size() == 0)
    {
        cout << "No items." << endl;
        return;
    }

    for (int i = 0; i < (int)items.size(); i++)
    {
        cout << i + 1 << ". " << Item::getName(items[i]) << endl;
    }
}

int Game::chooseCharacterIndex(User& user) const
{
    printCharacters(user);
    if (user.getCharacters().size() == 0)
    {
        return -1;
    }
    return readInt(1, (int)user.getCharacters().size()) - 1;
}

int Game::chooseItemIndex(User& user) const
{
    printItems(user);
    if (user.getItems().size() == 0)
    {
        return -1;
    }
    return readInt(1, (int)user.getItems().size()) - 1;
}

void Game::registerUser()
{
    string username;
    string password;
    string characterName;
    int typeChoice;
    int itemChoice;

    printTitle("Register");
    cout << "Username without spaces:" << endl;
    cin >> username;
    if (!isValidName(username) || findUserIndex(username) != -1)
    {
        cout << "Invalid or already used username." << endl;
        return;
    }

    cout << "Password without spaces:" << endl;
    cin >> password;
    if (!isValidName(password))
    {
        cout << "Invalid password." << endl;
        return;
    }

    cout << "Choose first character type:" << endl;
    printCharacterTypes();
    typeChoice = readInt(1, 3);

    cout << "Character name without spaces:" << endl;
    cin >> characterName;
    if (!isValidName(characterName))
    {
        cout << "Invalid character name." << endl;
        return;
    }

    cout << "Choose first item:" << endl;
    printItemTypes();
    itemChoice = readInt(1, 5);

    User user(username, password);
    user.addCharacter(PlayerCharacter(characterName, (CharacterType)typeChoice));
    user.addItem((ItemType)itemChoice);
    users.push_back(user);
    save();

    cout << "Profile created." << endl;
}

void Game::login()
{
    string username;
    string password;

    printTitle("Login");
    cout << "Username:" << endl;
    cin >> username;
    cout << "Password:" << endl;
    cin >> password;

    int index = findUserIndex(username);
    if (index == -1 || !users[index].checkPassword(password))
    {
        cout << "Wrong username or password." << endl;
        return;
    }

    loggedUserIndex = index;
    cout << "Login successful." << endl;
}

void Game::logout()
{
    loggedUserIndex = -1;
    cout << "Logged out." << endl;
}

void Game::profileMenu()
{
    User& user = users[loggedUserIndex];
    printTitle("Profile");
    cout << "Username: " << user.getUsername() << endl;
    cout << "Available XP: " << user.getAvailableXp() << endl;
    cout << "Total XP earned: " << user.getTotalXp() << endl;
    cout << "Battles: " << user.getBattlesPlayed() << endl;
    cout << "Wins: " << user.getBattlesWon() << endl;
    cout << fixed << setprecision(2) << "Win rate: " << user.getWinRate() << "%" << endl;
    cout << "Characters:" << endl;
    printCharacters(user);
    cout << "Items:" << endl;
    printItems(user);
}

void Game::buyMenu()
{
    int choice;
    do
    {
        printTitle("Shop");
        cout << "Available XP: " << users[loggedUserIndex].getAvailableXp() << endl;
        cout << "1. Buy character - 50 XP" << endl;
        cout << "2. Buy item" << endl;
        cout << "3. Level up character - 100 XP" << endl;
        cout << "0. Back" << endl;
        choice = readInt(0, 3);

        if (choice == 1)
        {
            buyCharacter();
        }
        else if (choice == 2)
        {
            buyItem();
        }
        else if (choice == 3)
        {
            levelUpCharacter();
        }
    }
    while (choice != 0);
}

void Game::buyCharacter()
{
    User& user = users[loggedUserIndex];
    string name;
    int typeChoice;
    printCharacterTypes();
    typeChoice = readInt(1, 3);
    cout << "Character name without spaces:" << endl;
    cin >> name;

    if (!isValidName(name))
    {
        cout << "Invalid character name." << endl;
        return;
    }

    if (!user.spendXp(50))
    {
        cout << "Not enough XP." << endl;
        return;
    }

    user.addCharacter(PlayerCharacter(name, (CharacterType)typeChoice));
    save();
    cout << "Character bought." << endl;
}

void Game::buyItem()
{
    User& user = users[loggedUserIndex];
    int itemChoice;
    printItemTypes();
    itemChoice = readInt(1, 5);
    ItemType type = (ItemType)itemChoice;

    if (!user.spendXp(Item::getPrice(type)))
    {
        cout << "Not enough XP." << endl;
        return;
    }

    user.addItem(type);
    save();
    cout << "Item bought." << endl;
}

void Game::levelUpCharacter()
{
    User& user = users[loggedUserIndex];
    if (user.getCharacters().size() == 0)
    {
        cout << "No characters." << endl;
        return;
    }

    if (!user.spendXp(100))
    {
        cout << "Not enough XP." << endl;
        return;
    }

    int index = chooseCharacterIndex(user);
    cout << "Choose upgrade:" << endl;
    cout << "1. Max HP +2" << endl;
    cout << "2. Max damage +1" << endl;
    int choice = readInt(1, 2);

    if (choice == 1)
    {
        user.getCharacters()[index].levelUpHp();
    }
    else
    {
        user.getCharacters()[index].levelUpDamage();
    }

    save();
    cout << "Character leveled up." << endl;
}

void Game::showRanking()
{
    vector<User> sorted = users;
    sort(sorted.begin(), sorted.end(), betterUser);

    printTitle("Ranking");
    if (sorted.size() == 0)
    {
        cout << "No users." << endl;
        return;
    }

    for (int i = 0; i < (int)sorted.size(); i++)
    {
        cout << i + 1 << ". " << sorted[i].getUsername()
             << " | Wins: " << sorted[i].getBattlesWon()
             << " | Total XP: " << sorted[i].getTotalXp()
             << fixed << setprecision(2)
             << " | Win rate: " << sorted[i].getWinRate() << "%" << endl;
    }
}

bool Game::askYesNo(string text) const
{
    int choice;
    cout << text << endl;
    cout << "1. Yes" << endl;
    cout << "2. No" << endl;
    choice = readInt(1, 2);
    return choice == 1;
}

void Game::startBattle()
{
    if (users.size() < 2)
    {
        cout << "At least two users are needed." << endl;
        return;
    }

    User& user1 = users[loggedUserIndex];
    string opponentName;
    cout << "Opponent username:" << endl;
    cin >> opponentName;

    int opponentIndex = findUserIndex(opponentName);
    if (opponentIndex == -1 || opponentIndex == loggedUserIndex)
    {
        cout << "Invalid opponent." << endl;
        return;
    }

    User& user2 = users[opponentIndex];
    cout << user1.getUsername() << ", choose character:" << endl;
    int char1Index = chooseCharacterIndex(user1);
    cout << user2.getUsername() << ", choose character:" << endl;
    int char2Index = chooseCharacterIndex(user2);

    PlayerCharacter& char1 = user1.getCharacters()[char1Index];
    PlayerCharacter& char2 = user2.getCharacters()[char2Index];

    bool blade1 = false;
    bool blade2 = false;
    bool mirror1 = false;
    bool mirror2 = false;
    int turn = rand() % 2;

    printTitle("Battle starts");
    if (turn == 0)
    {
        cout << user1.getUsername() << " starts first." << endl;
    }
    else
    {
        cout << user2.getUsername() << " starts first." << endl;
    }

    while (char1.getCurrentHp() > 0 && char2.getCurrentHp() > 0)
    {
        cout << endl;
        printLine();
        cout << char1.getName() << " HP: " << char1.getCurrentHp() << "/" << char1.getMaxHp() << endl;
        cout << char2.getName() << " HP: " << char2.getCurrentHp() << "/" << char2.getMaxHp() << endl;
        printLine();

        if (turn == 0)
        {
            cout << user1.getUsername() << " turn." << endl;
            cout << "1. Attack" << endl;
            cout << "2. Use item" << endl;
            int choice = readInt(1, 2);
            if (choice == 1)
            {
                performAttack(user1, char1, blade1, mirror1, user2, char2, blade2, mirror2);
                turn = 1;
            }
            else
            {
                if (useBattleItem(user1, char1, blade1, mirror1, user2, mirror2))
                {
                    turn = 1;
                }
            }
        }
        else
        {
            cout << user2.getUsername() << " turn." << endl;
            cout << "1. Attack" << endl;
            cout << "2. Use item" << endl;
            int choice = readInt(1, 2);
            if (choice == 1)
            {
                performAttack(user2, char2, blade2, mirror2, user1, char1, blade1, mirror1);
                turn = 0;
            }
            else
            {
                if (useBattleItem(user2, char2, blade2, mirror2, user1, mirror1))
                {
                    turn = 0;
                }
            }
        }
    }

    bool firstWon = char1.getCurrentHp() > 0;
    if (firstWon)
    {
        cout << user1.getUsername() << " wins." << endl;
        user1.addXp(10);
        user2.addXp(5);
        user1.addBattle(true);
        user2.addBattle(false);
    }
    else
    {
        cout << user2.getUsername() << " wins." << endl;
        user2.addXp(10);
        user1.addXp(5);
        user2.addBattle(true);
        user1.addBattle(false);
    }

    char1.resetHp();
    char2.resetHp();
    save();
}

void Game::performAttack(User& attackerUser, PlayerCharacter& attacker, bool& attackerBlade, bool& attackerMirror, User& defenderUser, PlayerCharacter& defender, bool& defenderBlade, bool& defenderMirror)
{
    int damage = attacker.rollDamage();
    cout << attacker.getName() << " rolls " << damage << " damage." << endl;

    if (attacker.getType() == MAGE)
    {
        if (attackerMirror)
        {
            cout << "Mirror blocks mage special ability." << endl;
            attackerMirror = false;
        }
        else if (askYesNo("Use mage special ability? New damage will be 12 - old damage."))
        {
            damage = 12 - damage;
            if (damage < 0)
            {
                damage = 0;
            }
            cout << "New damage: " << damage << endl;
        }
    }
    else if (attacker.getType() == ARCHER && damage >= 1 && damage <= 4)
    {
        if (attackerMirror)
        {
            cout << "Mirror blocks archer special ability." << endl;
            attackerMirror = false;
        }
        else if (askYesNo("Use archer special ability and double damage?"))
        {
            damage *= 2;
            cout << "New damage: " << damage << endl;
        }
    }

    if (attackerBlade)
    {
        damage *= 2;
        attackerBlade = false;
        cout << "Blade doubles damage to " << damage << "." << endl;
    }

    if (defender.getType() == WARRIOR)
    {
        if (defenderMirror)
        {
            cout << "Mirror blocks warrior automatic block." << endl;
            defenderMirror = false;
        }
        else
        {
            int block = 1 + rand() % 4;
            damage -= block;
            if (damage < 0)
            {
                damage = 0;
            }
            cout << defender.getName() << " blocks " << block << " damage." << endl;
        }
    }

    if (damage > 0 && defenderUser.hasItem(SHIELD))
    {
        if (askYesNo(defenderUser.getUsername() + ", use Shield to block the damage?"))
        {
            defenderUser.removeFirstItem(SHIELD);
            damage = 0;
            cout << "Shield blocks the attack." << endl;
        }
    }

    defender.takeDamage(damage);
    cout << defender.getName() << " takes " << damage << " damage." << endl;
}

bool Game::useBattleItem(User& user, PlayerCharacter& character, bool& bladeActive, bool& ownMirror, User& opponentUser, bool& opponentMirror)
{
    int itemIndex = chooseItemIndex(user);
    if (itemIndex == -1)
    {
        return false;
    }

    ItemType item = user.getItems()[itemIndex];

    if (item == RAY && !ownMirror)
    {
        cout << "Ray can be used only when Mirror is active against you." << endl;
        return false;
    }

    if (item == SHIELD)
    {
        cout << "Shield can only be used directly after an enemy attack." << endl;
        return false;
    }

    user.removeItemByIndex(itemIndex);

    if (item == POTION)
    {
        int heal = 5 + rand() % 6;
        character.heal(heal);
        cout << character.getName() << " heals " << heal << " HP." << endl;
    }
    else if (item == BLADE)
    {
        bladeActive = true;
        cout << "Next attack will be doubled." << endl;
    }
    else if (item == MIRROR)
    {
        opponentMirror = true;
        cout << "Opponent's next special ability will be blocked." << endl;
        if (opponentUser.hasItem(RAY))
        {
            if (askYesNo(opponentUser.getUsername() + ", use Ray immediately to remove Mirror?"))
            {
                opponentUser.removeFirstItem(RAY);
                opponentMirror = false;
                cout << "Ray removes Mirror." << endl;
            }
        }
    }
    else if (item == RAY)
    {
        ownMirror = false;
        cout << "Ray removes Mirror." << endl;
    }

    return true;
}
