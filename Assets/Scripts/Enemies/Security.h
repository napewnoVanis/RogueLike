//
// Created by vanya on 2/3/26.
//

#ifndef ROGUELIKE_SECURITY_H
#define ROGUELIKE_SECURITY_H

#include "Entity.h"
#include <memory>

class Player;
class Weapon;

class Security : public Entity
{
    int id;
    Player* player = nullptr;
    float scale;

    std::unique_ptr<Weapon> weapon;

    Vector2 moveDir{1,0};
    float moveTimer = 0.0f;
    int rnd = 0;

    float animationTimer = 0.0f;
    float animationSpeed = 0.15f;

    enum Direction {
        DOWN = 0,
        RIGHT = 2,
        LEFT = 4,
        UP = 6,
        IDLE = 8
    };
    Direction direction = IDLE;

    int frame = 8;

    void FindPlayer();
    bool SolidHit();
    bool CanMoveTo(Vector2 pos);
    void SetDir(Vector2 d);
    void Animate(float dt, bool moving);
    void Move(float dt, bool &moving);

public:
    Security(float x, float y, int id);
    ~Security();
    void Draw() override;
    void Update() override;
};

#endif
