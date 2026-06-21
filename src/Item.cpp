#include "../include/Item.h"

string Item::getName(ItemType type)
{
    switch (type)
    {
    case POTION:
        return "Healing Potion";
    case BLADE:
        return "Blade";
    case MIRROR:
        return "Mirror";
    case RAY:
        return "Ray";
    case SHIELD:
        return "Shield";
    default:
        return "Unknown";
    }
}

int Item::getPrice(ItemType type)
{
    switch (type)
    {
    case POTION:
        return 30;
    case BLADE:
        return 50;
    case MIRROR:
        return 80;
    case RAY:
        return 90;
    case SHIELD:
        return 100;
    default:
        return 0;
    }
}

bool Item::isValidType(int value)
{
    return value >= 1 && value <= 5;
}
