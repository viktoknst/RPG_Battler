#include "../include/DataStore.h"
#include <fstream>

bool DataStore::loadUsers(vector<User>& users, string fileName)
{
    ifstream in(fileName.c_str());
    if (!in)
    {
        return false;
    }

    users.clear();
    string marker;

    while (in >> marker)
    {
        if (marker != "USER")
        {
            break;
        }

        string username;
        string password;
        int totalXp;
        int availableXp;
        int battlesPlayed;
        int battlesWon;
        in >> username >> password >> totalXp >> availableXp >> battlesPlayed >> battlesWon;

        User user(username, password, totalXp, availableXp, battlesPlayed, battlesWon);

        int count;
        in >> marker >> count;
        for (int i = 0; i < count; i++)
        {
            string name;
            int type;
            int maxHp;
            int currentHp;
            int level;
            int minDamage;
            int maxDamage;
            in >> name >> type >> maxHp >> currentHp >> level >> minDamage >> maxDamage;
            user.addCharacter(PlayerCharacter(name, (CharacterType)type, maxHp, currentHp, level, minDamage, maxDamage));
        }

        in >> marker >> count;
        for (int i = 0; i < count; i++)
        {
            int item;
            in >> item;
            if (Item::isValidType(item))
            {
                user.addItem((ItemType)item);
            }
        }

        in >> marker;
        users.push_back(user);
    }

    in.close();
    return true;
}

bool DataStore::saveUsers(const vector<User>& users, string fileName)
{
    ofstream out(fileName.c_str());
    if (!out)
    {
        return false;
    }

    for (int i = 0; i < (int)users.size(); i++)
    {
        out << "USER " << users[i].getUsername() << " " << users[i].getPassword() << " "
            << users[i].getTotalXp() << " " << users[i].getAvailableXp() << " "
            << users[i].getBattlesPlayed() << " " << users[i].getBattlesWon() << endl;

        const vector<PlayerCharacter>& characters = users[i].getCharacters();
        out << "CHARS " << characters.size() << endl;
        for (int j = 0; j < (int)characters.size(); j++)
        {
            out << characters[j].getName() << " " << characters[j].getType() << " "
                << characters[j].getMaxHp() << " " << characters[j].getCurrentHp() << " "
                << characters[j].getLevel() << " " << characters[j].getMinDamage() << " "
                << characters[j].getMaxDamage() << endl;
        }

        const vector<ItemType>& items = users[i].getItems();
        out << "ITEMS " << items.size() << endl;
        for (int j = 0; j < (int)items.size(); j++)
        {
            out << items[j] << " ";
        }
        out << endl << "END" << endl;
    }

    out.close();
    return true;
}
