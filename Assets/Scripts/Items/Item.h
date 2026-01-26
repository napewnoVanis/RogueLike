//
// Created by vanya on 1/26/26.
//

#ifndef ROGUELIKE_ITEM_H
#define ROGUELIKE_ITEM_H
#include <memory>

#include "Asset.h"

enum class ItemType
{
    Permanent,
    Weapon,
    OneUse,
    OnCooldown
};

class Item : public Asset
{
    unique_ptr<Texture2D> texture;
    string name;
    string description;
    ItemType type;
public:
    Item();
    virtual void PickUp()=0;
    virtual void Throwaway()=0;
    void Spawn();

};


#endif //ROGUELIKE_ITEM_H