//
// Created by user on 17.11.2025.
//

#ifndef ROGUELIKE_ENEMY_H
#define ROGUELIKE_ENEMY_H
#include "Entity.h"


class Enemy : public Entity{
private:

    public:
    Enemy(const std::string &folderpath, float speed, float size, float hp, Vector2 position);
    ~Enemy();
    void Draw() override;
    void Update() override;
};


#endif //ROGUELIKE_ENEMY_H