//
// Created by vanya on 12/8/25.
//

#ifndef ROGUELIKE_FLOOR_H
#define ROGUELIKE_FLOOR_H
#include <vector>

#include "Room.h"
#include "Asset.h"
#include <memory>

class Floor
{
    private:
    int lvl;
    room_type grid[20][20];
    vector<unique_ptr<Room>> rooms;
    Tag tag = Tag::Floor;
    Texture2D roomTex;
    void AutoConnect();
    void PlaceSpecial();
    public:
    Floor(int roomscount, int level);
    void Draw();
    ~Floor();
};


#endif //ROGUELIKE_FLOOR_H