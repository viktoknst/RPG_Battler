#ifndef ITEM_H
#define ITEM_H

#include <string>

using namespace std;

enum ItemType
{
    POTION = 1,
    BLADE = 2,
    MIRROR = 3,
    RAY = 4,
    SHIELD = 5
};

class Item
{
public:
    static string getName(ItemType type);
    static int getPrice(ItemType type);
    static bool isValidType(int value);
};

#endif
