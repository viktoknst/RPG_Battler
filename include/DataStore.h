#ifndef DATA_STORE_H
#define DATA_STORE_H

#include "User.h"
#include <vector>
#include <string>

using namespace std;

class DataStore
{
public:
    static bool loadUsers(vector<User>& users, string fileName);
    static bool saveUsers(const vector<User>& users, string fileName);
};

#endif
