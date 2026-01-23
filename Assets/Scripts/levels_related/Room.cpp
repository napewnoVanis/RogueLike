//
// Created by vanya on 12/8/25.
//

#include "Room.h"
#include "Door.h"
#include "Enemy.h"
#include "Block.h"

void Room::Draw(Texture2D roomTex)
{
    DrawTexture(roomTex, (getX()-10)*1920, (getY()-10)*1080, WHITE);
    for (auto& door : doors)
    {
        door->Draw();
    }
    for (int i = 0; i < GRID_W; i++)
    {
        for (int j = 0; j < GRID_H; j++)
        {
            if (!grid[i][j]) continue;
            else grid[i][j]->Draw();
        }
    }
}
void Room::SetDoors(vector<unique_ptr<Room>>& allRooms)
{
    doors.clear();
    doors.reserve(neighbors.size());

    float ox = (getX() - 10) * 1920.0f;
    float oy = (getY() - 10) * 1080.0f;
    for (int id : neighbors)
    {
        Room* other = allRooms[id].get();
        int dx = other->getX() - getX();
        int dy = other->getY() - getY();
        Vector2 pos;
        if (dx == 1 && dy == 0) pos = Vector2(ox+1690+75, 75+450+oy-50);
        else if (dx == -1 && dy == 0) pos = Vector2(ox+160+75, 75+450+oy-50);
        else if (dx == 0 && dy == 1) pos = Vector2(ox+225+730-50, oy+910);
        else if (dx == 0 && dy == -1) pos = Vector2(ox+225+730-50, oy+75-25);
        bool rotate = false;
        if (dx!=0) rotate = true;
        doors.push_back(make_unique<Door>(pos, this, other, nullptr, rotate));
        Door* myDoor = doors.back().get();
        Door* backDoor = nullptr;
        for (auto& d : other->GetDoors())
        {
            if (d->GetOtherRoom() == this) { backDoor = d.get(); break; }
        }
        if (backDoor) myDoor->ConnectDoors(backDoor);
    }
}
void Room::FillRoom(Tag tag, int lvl)
{
    int EnemyAmount    = 0;
    int ObstacleAmount = Run::GenerateinRange(0, 10, tag, lvl);

    int minI = 2;
    int maxI = GRID_W - 2;
    int minJ = 2;
    int maxJ = GRID_H - 2;

    int amountofcells = 0;
    for (int i = minI; i < maxI; ++i)
        for (int j = minJ; j < maxJ; ++j)
            if (!grid[i][j])
                ++amountofcells;

    for (int k = 0; k < EnemyAmount + ObstacleAmount; ++k)
    {
        if (amountofcells <= 0) break;

        int cell = 0;
        int cellD = Run::GenerateinRange(1, amountofcells, tag, lvl);
        bool placed = false;

        for (int i = minI; i < maxI && !placed; ++i)
        {
            for (int j = minJ; j < maxJ && !placed; ++j)
            {
                if (grid[i][j]) continue;

                if (++cell == cellD)
                {
                    float x = (getX()-10)*1920 + i * CELL + gridOrigin.x;
                    float y = (getY()-10)*1080 + j * CELL + gridOrigin.y;

                    if (k < EnemyAmount)
                        grid[i][j] = make_unique<Enemy>("Assets/Sprites/Player", 500, 2.23f, 10, Vector2{ x, y });
                    else
                    {
                        int tp = Run::GenerateinRange(1, 3, tag, lvl);
                        float rot = (float)Run::GenerateinRange(0, 360, tag, lvl);
                        auto block = make_unique<Block>(x, y, (ObstacleType)tp);
                        block->SetRotation(rot);
                        grid[i][j] = move(block);
                    }
                    --amountofcells;
                    placed = true;
                }
            }
        }
    }
}

