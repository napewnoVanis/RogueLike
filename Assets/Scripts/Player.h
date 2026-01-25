//
// Created by user on 10.11.2025.
//

#ifndef ROGUELIKE_PLAYER_H
#define ROGUELIKE_PLAYER_H

#include <algorithm>

#include "Entity.h"
#include <raylib.h>
#include <string>
#include <vector>

#include "MainCamera.h"
#include "Weapon.h"

class Player : public Entity
{
    private:
    MainCamera camera;
    unique_ptr<Weapon> weapons[3];
    Weapon* currentweapon;
    bool invincible =false;
    float invincibleTimer = 0.0f;
    MODE mode = MODE::HandPistol;
    enum Direction {
        DOWN = 0,
        RIGHT = 2,
        LEFT = 4,
        UP = 6,
        IDLE = 8
    };
    Direction direction = IDLE;
    void Move(float &dt, bool &moving);
    void Animate(float &dt, bool &moving);
    void CollisionCheck(Vector2 &oldpos, bool &moving);
    void InvincibleTimer(float &dt);
    float scale;
    public:
    Player(const std::string &folderpath, float speed, float size, float hp, Vector2 position);
    ~Player();
    void Draw() override;
    void Update() override;
    Camera2D& GetCamera(){return camera.GetCamera();}
    void Damage(float damage) override;
    void ApplyGhost(bool apply);
    void ApplyRicochet(bool apply);
    void SetWeapon(MODE m);
};


#endif //ROGUELIKE_PLAYER_H