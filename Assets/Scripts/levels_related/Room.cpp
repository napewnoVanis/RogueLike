//
// Created by vanya on 12/8/25.
//

#include "Room.h"
#include "Door.h"
#include "Enemy.h"
#include "Block.h"
#include "Enemies/Mouse.h"
#include "Enemies/Spider.h"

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
    int EnemyAmount    = Run::GenerateinRange(2+lvl, 5+lvl, tag, lvl);;
    enemiescount = EnemyAmount;
    int ObstacleAmount = Run::GenerateinRange(1, 5, tag, lvl);

    int minI = 2;
    int maxI = GRID_W - 2;
    int minJ = 2;
    int maxJ = GRID_H - 2;

    int amountofcells = 0;
    for (int i = minI; i < maxI; ++i)
        for (int j = minJ; j < maxJ; ++j)
            if (!grid[i][j])
                ++amountofcells;
    nextEnemyId=0;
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
                    {
                        int res = Run::GenerateinRange(0,100,tag,id);
                        switch (lvl)
                        {
                            case 0:
                            if (res<=50) grid[i][j] = make_unique<Mouse>(x,y,nextEnemyId++);
                            else grid[i][j] = make_unique<Spider>(x,y,nextEnemyId++, *this);
                            break;
                        }
                    }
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

void Room::PlaceBoss(Tag tag, int lvl)
{
    enemiescount=1;
    float x = (getX()-10)*1920 + GRID_W/2 * CELL + gridOrigin.x;
    float y = (getY()-10)*1080 + GRID_H/2 * CELL + gridOrigin.y;
    grid[GRID_W/2][GRID_H/2] = make_unique<Mouse>(x,y,nextEnemyId++,true);
}

Vector2 Room::GetCellPosition(int i, int j)
{
    float x = (getX()-10)*1920 + i * CELL + gridOrigin.x;
    float y = (getY()-10)*1080 + j * CELL + gridOrigin.y;
    return {x,y};
}

Vector2 Room::GetCellCenter(int i, int j)
{
    Vector2 p = GetCellPosition(i,j);
    p.x += CELL/2.0f;
    p.y += CELL/2.0f;
    return p;
}

bool Room::IsCellFree(int i, int j)
{
    if (i < 0 || i >= GRID_W) return false;
    if (j < 0 || j >= GRID_H) return false;
    if (!grid[i][j]) return true;
    if (grid[i][j]->GetTag()==Tag::Solid) return false;
    return true;
}

void Room::Update()
{
    if (!activeroom) return;
    for (int i = 0; i < GRID_W; i++)
    {
        for (int j = 0; j < GRID_H; j++)
        {
            if (!grid[i][j]) continue;
            if (grid[i][j]->GetTag()==Tag::Enemy)
            {
                Entity* e = dynamic_cast<Entity*>(grid[i][j].get());
                if (e && e->IsDead())
                {
                    grid[i][j].reset();
                    enemiescount--;
                    continue;
                }
                else grid[i][j]->Update();
            }
        }
    }
    for (auto& door : doors)
        door->Update();
}

