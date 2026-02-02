//
// Created by vanya on 2/1/26.
//

#include "GadgetItem.h"
#include "GadgetItem.h"
#include "Player.h"

GadgetItem::GadgetItem(int id) : Item(id)
{
    itemtype = ItemType::Gadget;

    auto data = GetJson(id);
    if (!data) return;

    baseCooldown = data->value("cooldown", 0);
}

void GadgetItem::UpdateCooldown(float dt, int clearedRooms, bool clock)
{
    if (baseCooldown > 0)
    {
        if (cdTimer > 0)
        {
            cdTimer -= dt;
            if (cdTimer < 0) cdTimer = 0;
        }
    }
}

int GadgetItem::GetRoomLeft(int clearedRooms) const
{
    if (baseCooldown >= 0) return 0;
    return std::max(0, readyAtCleared - clearedRooms);
}

bool GadgetItem::TryUse(Player* p, int roomId, int clearedRooms, bool clock)
{
    if (!p) return false;

    if (baseCooldown > 0 && cdTimer > 0) return false;

    if (baseCooldown < 0 && !clock)
    {
        if (readyAtCleared > 0 && clearedRooms < readyAtCleared)
            return false;
    }

    if (baseCooldown < 0 && clock && cdTimer > 0)
        return false;

    if (id == 42 || id == 43 || id == 46)
        p->SetRoomGadget(id, roomId);
    else if (id == 44)
        p->Rewind3s();
    else if (id == 45)
        p->Blink();
    else if (id == 47)
        p->GiveInvincible(10.0f);
    else if (id == 48)
        p->ChemExplosion();

    if (baseCooldown > 0)
    {
        cdTimer = (float)baseCooldown;
    }
    else if (baseCooldown < 0)
    {
        if (clock) cdTimer = 90.0f;
        else readyAtCleared = clearedRooms + (-baseCooldown);
    }

    return true;
}
void GadgetItem::ResetCooldown()
{
    cdTimer = 0.0f;
    readyAtCleared = 0;
}

