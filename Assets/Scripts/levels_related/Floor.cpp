//
// Created by vanya on 12/8/25.
//

#include "Floor.h"
#include <numeric>
#include <Run.h>
#include <algorithm>

#include <iostream>

#include "Player.h"

bool InBounds(int x, int y)
{
    return x >= 0 && x < 20 && y >= 0 && y < 20;
}
Floor::Floor(int roomscount, int level) : map(rooms)
{
    lvl=level;
    if (lvl == 0) roomTex = LoadTexture("Assets/Sprites/Rooms/basement.png");
    else if (lvl == 5) roomTex = LoadTexture("Assets/Sprites/Rooms/roof.png");
    else roomTex = LoadTexture("Assets/Sprites/Rooms/room.png");
    for (int x = 0; x < 20; x++)
        for (int y = 0; y < 20; y++)
            grid[x][y] = room_type::null;
    rooms.push_back(make_unique<Room>(room_type::start, 0, 10, 10,0));
    grid[10][10] = room_type::start;
    int dx[4] = { 1, -1,  0,  0 };
    int dy[4] = { 0,  0,  1, -1 };
    while ((int)rooms.size() < roomscount)
    {
        int currentsize = rooms.size();
        vector<int> weights(currentsize,0);
        for (int i=0;i<currentsize;i++)
        {
            if (rooms[i]->getDegree() == 4)continue;
            double wDegree = 1.0/(1.0+rooms[i]->getDegree());
            double wDepth = 0.15/(1.0+rooms[i]->getDepth());
            double weightD= wDegree+wDepth;
            weights[i] = (int)(weightD*10000);
            if (weights[i] < 1) weights[i] = 1;
        }
        int total = accumulate(weights.begin(),weights.end(),0);
        if (total <= 0) break;
        int result = Run::GenerateinRange(1, total, tag, lvl);
        int parent=-1;
        int sum=0;
        for (int i=0;i<currentsize;i++)
        {
            sum += weights[i];
            if (result <= sum)
            {
                parent=i;
                break;
            }
        }
        int px = rooms[parent]->getX();
        int py = rooms[parent]->getY();
        int order[4] = {0,1,2,3};
        for (int k = 3; k > 0; k--) {
            int j = Run::GenerateinRange(0, k, tag, lvl);
            std::swap(order[k], order[j]);
        }
        bool placed = false;
        int nx=0, ny=0;
        for (int t = 0; t < 4; t++) {
            int dir = order[t];
            nx = px + dx[dir];
            ny = py + dy[dir];
            if (!InBounds(nx, ny)) continue;
            if (grid[nx][ny] != room_type::null) continue;
            placed = true;
            break;
        }
        if (!placed) continue;
        int newId = (int)rooms.size();
        int newDepth = rooms[parent]->getDepth() + 1;
        rooms.push_back(make_unique<Room>(room_type::common, newDepth, nx, ny,newId));
        grid[nx][ny] = room_type::common;
        rooms[parent]->addNeighbor(newId);
        rooms[newId]->addNeighbor(parent);
    }
    PlaceSpecial();
    AutoConnect();
    for (auto& r : rooms)
    {
        r->SetDoors(rooms);
        if (r->getType()==room_type::common) r->FillRoom(tag, level);
        else if (r->getType()==room_type::boss) r->PlaceBoss(tag, level);
    }
    auto& colliders = Collider::GetAllColliders();
    for (auto& othercollider : colliders)
    {
        if (othercollider->GetParent()->GetTag()==Tag::Player)
        {
            auto player = dynamic_cast<Player*>(othercollider->GetParent());
            map.SetCamera(&player->GetCamera());
            break;
        }
    }
}
void Floor::PlaceSpecial()
{
    std::vector<int> leaves;
    leaves.reserve(rooms.size());

    for (int i = 0; i < (int)rooms.size(); i++)
    {
        if (rooms[i]->getType() == room_type::start) continue;
        if (rooms[i]->getType() == room_type::boss) continue;
        if (rooms[i]->getType() == room_type::treasure) continue;
        if (rooms[i]->getType() == room_type::shop) continue;

        if (rooms[i]->getDegree() == 1) leaves.push_back(i);
    }

    std::sort(leaves.begin(), leaves.end(), [&](int a, int b) {
        return rooms[a]->getDepth() > rooms[b]->getDepth();
    });
    int size = leaves.size();
    if (size < 3) return;

    int bossId = leaves[0];
    int mid = size / 2;
    if (mid < 1) mid = 1;

    int treasureid = Run::GenerateinRange(1, mid, tag, lvl);
    int shopid = Run::GenerateinRange(mid, size - 1, tag, lvl);

    if (shopid == treasureid) {
        if (shopid < size - 1) shopid++;
        else shopid = mid;
        if (shopid == treasureid) shopid = size - 1;
    }

    int shopId = leaves[treasureid];
    int treasureId = leaves[shopid];


    rooms[bossId]->setType(room_type::boss);
    rooms[treasureId]->setType(room_type::treasure);
    rooms[shopId]->setType(room_type::shop);

    grid[rooms[bossId]->getX()][rooms[bossId]->getY()] = room_type::boss;
    grid[rooms[treasureId]->getX()][rooms[treasureId]->getY()] = room_type::treasure;
    grid[rooms[shopId]->getX()][rooms[shopId]->getY()] = room_type::shop;
}
void Floor::AutoConnect()
{
    int dx[4] = { 1, -1,  0,  0 };
    int dy[4] = { 0,  0,  1, -1 };

    int idAt[20][20];
    for (int x = 0; x < 20; x++)
        for (int y = 0; y < 20; y++)
            idAt[x][y] = -1;

    for (int rid = 0; rid < (int)rooms.size(); rid++)
        idAt[rooms[rid]->getX()][rooms[rid]->getY()] = rid;

    for (int a = 0; a < (int)rooms.size(); a++)
    {
        if (rooms[a]->getType() != room_type::common && rooms[a]->getType() != room_type::start) continue;

        int x = rooms[a]->getX();
        int y = rooms[a]->getY();

        for (int d = 0; d < 4; d++)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];
            if (!InBounds(nx, ny)) continue;

            int b = idAt[nx][ny];
            if (b < 0) continue;
            if (rooms[b]->getType() != room_type::common && rooms[b]->getType() != room_type::start) continue;

            if (b > a) {
                rooms[a]->addNeighbor(b);
                rooms[b]->addNeighbor(a);
            }
        }
    }
}
void Floor::Draw()
{
    for (auto& room: rooms)
    {
        room->Draw(roomTex);
    }
    map.Draw();
}

Floor::~Floor()
{
    UnloadTexture(roomTex);
}

void Floor::UpdateRooms()
{
    for (auto& room: rooms)
    {
        room->Update();
    }
    map.Update();
}
